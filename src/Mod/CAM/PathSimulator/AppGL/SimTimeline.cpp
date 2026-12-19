// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 Billy Huddleston <billy@ivdc.com>
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include "SimTimeline.h"

#include "SimRotary.h"
#include <algorithm>
#include <cmath>
#include <optional>

namespace CAMSimulator
{

namespace
{

// Rotary axis moves smaller than this, in degrees, are ignored.
constexpr float MinAxisTurn = 1e-4f;
// Steps per second for a move with no known feed rate (the old fixed playback pace).
constexpr float StepsPerSecondNoFeed = 60.f;
// most segments Advance walks in one call, a guard against endless loops
constexpr int MaxAdvanceSegments = 100000;
// Fastest shown table turn at x1, in degrees per real second, scaled by the playback speed; real
// turns are often too fast to see.
constexpr float MaxShownTurnRate = 90.f;
// How long playback pauses at a mark after a back skip, so a second press can go further back.
constexpr std::chrono::milliseconds BackSkipHold(1500);
// A time this share of a step short of the step's start, as TimeOfStep rounds it, is that step.
constexpr double StepRoundOff = 1e-6;

}  // namespace

SimTimeline::SimTimeline(
    const std::vector<MillPathSegment*>& segments,
    const SimRotary& rotary,
    const std::vector<MillFrame>& frames
)
    : mSegments(segments)
    , mRotary(rotary)
    , mFrames(frames)
{}

void SimTimeline::Clear()
{
    mTotalTime = 0;
    mOpStarts.clear();
    mRotaryTurns.clear();
    mMarks.clear();
    mHoldUntil = {};
}

double SimTimeline::ComputeTimes()
{
    // The machine time of each segment: its length at its feed rate, as the cycle time estimate
    // counts it. A move with no known feed rate keeps the old fixed pace of steps per second. An
    // index takes at least as long as the rotary axes need to turn.
    const std::vector<SimRotaryAxis>& axes = mRotary.Axes();
    mTotalTime = 0;
    for (MillPathSegment* p : mSegments) {
        // A continuous rotary move is timed as the control does: by its X, Y, Z travel, or by
        // the turn in degrees when only the rotary axes move. An index uses the linear axes'
        // travel.
        const float length = p->indexTravel >= 0 ? p->indexTravel
            : !p->continuous                     ? p->Length()
            : p->machineLength > 1e-6f           ? p->machineLength
                                                 : p->rotaryTravel;
        // With no known feed rate, the old fixed pace of a line's steps, by length: an arc's steps
        // are longer than a line's, so counting them would play arcs faster.
        const bool paced = p->indexTravel < 0 && !p->continuous;
        const float steps = paced ? std::max(length / MillPathSegment::Resolution(), 1.f)
                                  : (float)p->numSimSteps;
        float duration = p->feed > 0 ? length / p->feed : steps / StepsPerSecondNoFeed;
        if (p->continuous) {
            // and no faster than the rotary axes can turn
            for (size_t k = 0; k < p->angFrom.size() && k < axes.size(); k++) {
                if (axes[k].rate > 0) {
                    const float turn = std::fabs(p->angTo[k] - p->angFrom[k]);
                    duration = std::max(duration, turn / axes[k].rate);
                }
            }
        }
        p->rotaryTime = 0;
        if (mRotary.HasAxisAngles(p)) {
            p->rotaryTime = mRotary.IndexAngles(p, 0, nullptr);
        }
        else if (p->turn > 0 && mFrames[p->frameTo].indexRate > 0) {
            p->rotaryTime = p->turn / mFrames[p->frameTo].indexRate;
        }
        p->duration = std::max(duration, p->rotaryTime);
        if ((p->index || p->indexTravel >= 0) && p->duration <= 0) {
            // an index with no linear travel and no rotary rates: the old fixed pace of its steps
            p->duration = (float)p->numSimSteps / StepsPerSecondNoFeed;
        }
        p->startTime = mTotalTime;
        mTotalTime += p->duration;
    }

    // record operation starts and rotary turns; operation starts, tool changes, program stops and
    // rotary turns are the skip marks
    mOpStarts.clear();
    mRotaryTurns.clear();
    mMarks.clear();
    mOpTurns.clear();
    const double total = mTotalTime > 0 ? mTotalTime : 1.0;
    int op = -1;
    size_t opMark = 0;  // the current operation's start in mMarks
    bool cut = false;   // a feed move of the current operation has played
    for (const MillPathSegment* p : mSegments) {
        if (p->op != op) {
            op = p->op;
            mOpStarts.push_back(p->startTime / total);
            opMark = mMarks.size();
            mMarks.push_back(p->startTime);
            cut = false;
        }
        // an operation starting with a tool change starts where the change does, as it is marked
        if (p->newTool) {
            if (cut) {
                mMarks.push_back(p->startTime);
            }
            else {
                mMarks[opMark] = p->startTime;
            }
        }
        cut = cut || (!p->isRapid && !p->index);
        if (p->programStop) {
            mMarks.push_back(p->startTime);
        }
        // which operations turn the rotary axes while they cut
        if (op >= 0 && p->continuous && p->isCutting) {
            mOpTurns.resize(std::max(mOpTurns.size(), (size_t)op + 1), 0);
            mOpTurns[op] = 1;
        }
        if (p->rotaryTime <= 0) {
            continue;
        }
        if (mRotary.HasAxisAngles(p)) {
            const std::vector<float>& a = p->angFrom;
            const std::vector<float>& b = p->angTo;
            std::vector<float> begin, span;
            mRotary.IndexSchedule(p, begin, span);
            for (size_t k = 0; k < a.size(); k++) {
                if (std::fabs(b[k] - a[k]) > MinAxisTurn && span[k] > 0) {
                    const double t0 = p->startTime + begin[k];
                    const double t1 = t0 + span[k];
                    mRotaryTurns.push_back({(float)(t0 / total), (float)(t1 / total), (int)k});
                    mMarks.push_back(t0);
                    mMarks.push_back(t1);
                }
            }
        }
        else {
            const double t1 = p->startTime + p->rotaryTime;
            mRotaryTurns.push_back({(float)(p->startTime / total), (float)(t1 / total), -1});
            mMarks.push_back(p->startTime);
            mMarks.push_back(t1);
        }
    }
    // the axes that turn while cutting, each turn as one span over the moves it runs through
    const size_t axisCount = mRotary.Axes().size();
    std::vector<std::optional<SimTimeSpan>> runs(axisCount);
    for (const MillPathSegment* p : mSegments) {
        const bool sized = p->angFrom.size() == axisCount && p->angTo.size() == axisCount;
        for (size_t k = 0; k < axisCount; k++) {
            const bool turns = p->continuous && sized
                && std::fabs(p->angTo[k] - p->angFrom[k]) > MinAxisTurn;
            const auto from = (float)(p->startTime / total);
            const auto to = (float)((p->startTime + p->duration) / total);
            if (turns && runs[k] && runs[k]->end >= from - 1e-6f) {
                runs[k]->end = to;
                continue;
            }
            if (runs[k]) {
                mRotaryTurns.push_back(*runs[k]);
                runs[k].reset();
            }
            if (turns) {
                runs[k] = SimTimeSpan {from, to, (int)k, true};
            }
        }
    }
    for (const std::optional<SimTimeSpan>& run : runs) {
        if (run) {
            mRotaryTurns.push_back(*run);
        }
    }
    std::sort(mMarks.begin(), mMarks.end());
    return mTotalTime;
}

const MillPathSegment* SimTimeline::SegmentAtTime(double t) const
{
    // the last segment starting at or before t
    auto it = std::upper_bound(
        mSegments.begin(),
        mSegments.end(),
        t,
        [](double time, const MillPathSegment* p) { return time < p->startTime; }
    );
    return *(it == mSegments.begin() ? it : it - 1);
}

double SimTimeline::Advance(double simTime, double seconds, float speed) const
{
    if (mSegments.empty()) {
        return simTime;
    }
    for (int guard = 0; seconds > 0 && simTime < mTotalTime && guard < MaxAdvanceSegments; guard++) {
        const MillPathSegment* p = SegmentAtTime(simTime);
        double rate = speed;
        const float shown = mRotary.HasAxisAngles(p) ? p->axisTurn : p->turn;
        if (shown > 0 && p->duration > 0) {
            rate = std::min(rate, speed * p->duration * MaxShownTurnRate / shown);
        }
        const double end = p->startTime + p->duration;
        const double needed = (end - simTime) / rate;  // real seconds to finish the segment
        if (needed > seconds) {
            return simTime + seconds * rate;
        }
        simTime = end;
        seconds -= needed;
        if (p == mSegments.back()) {
            break;
        }
        if (p->duration <= 0) {
            // step past a zero-length segment, or the lookup finds it again
            simTime = std::nextafter(simTime, mTotalTime);
        }
    }
    return std::min(simTime, mTotalTime);
}

int SimTimeline::StepAtTime(double t, int nTotalSteps) const
{
    // the running segment, and how far along it is
    if (mSegments.empty() || t >= mTotalTime) {
        return nTotalSteps;
    }
    const MillPathSegment* p = SegmentAtTime(t);
    const double frac = p->duration > 0 ? (t - p->startTime) / p->duration : 1.0;
    const int sub
        = std::clamp((int)std::floor(frac * p->numSimSteps + StepRoundOff), 0, p->numSimSteps - 1);
    return p->firstStep + sub;
}

double SimTimeline::TimeOfStep(int step, int nTotalSteps) const
{
    if (mSegments.empty() || step >= nTotalSteps) {
        return mTotalTime;
    }
    auto it = std::upper_bound(
        mSegments.begin(),
        mSegments.end(),
        step,
        [](int s, const MillPathSegment* p) { return s < p->firstStep; }
    );
    const MillPathSegment* p = *(it == mSegments.begin() ? it : it - 1);
    return p->startTime + p->duration * (step - p->firstStep) / p->numSimSteps;
}

bool SimTimeline::TurnsWhileCutting(int op) const
{
    return op >= 0 && op < (int)mOpTurns.size() && mOpTurns[op];
}

void SimTimeline::HoldPlayback()
{
    mHoldUntil = clock::now() + BackSkipHold;
}

bool SimTimeline::IsHolding() const
{
    return clock::now() < mHoldUntil;
}

}  // namespace CAMSimulator
