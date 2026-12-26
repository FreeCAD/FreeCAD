// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2024 Shai Seger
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

#include "EndMill.h"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace CAMSimulator
{

namespace
{

// sides of the tool as drawn on screen
constexpr int DrawSlices = 48;

// The most slices a mesh turned from an outline of this many points can have, its indices 16-bit:
// two rings of slices + 1 vertices per point.
int slicesThatFit(int points)
{
    return MaxShortVertices / (2 * std::max(points, 1)) - 1;
}

// radius changes along the outline smaller than this, mm, are no change, so no tooth
constexpr float FlatRadiusChange = 1e-4f;

// The outline turns the wrong way for a convex band where its turn, as the cross product of two
// following edges, is more than this share of their lengths' product.
constexpr float BandTurnTolerance = 1e-4f;

// Points of the outline above the tip lie on the tip's round while their circle's center height
// is within this share of the first point's.
constexpr float TipRoundTolerance = 0.02f;

// sides of the meshes that cut, however coarse or fine their tolerance: enough for a 4 in. tool
// to stay within about the grown outline (see the EndMill constructor)
constexpr int MinCutSlices = 8;
constexpr int MaxCutSlices = 128;


}  // namespace

EndMill::EndMill(int toolid, float diameter)
{
    radius = diameter / 2;
    toolId = toolid;
    detail = diameter;
}

EndMill::EndMill(const std::vector<float>& toolProfile, int toolid, float diameter, bool teeth)
    : EndMill(toolid, diameter)
{
    profilePoints.clear();
    FindTip(toolProfile);

    int srcBuffSize = toolProfile.size();
    nPoints = srcBuffSize / 2;
    if (nPoints < 2) {
        return;
    }

    // make sure last point is at 0,0 else, add it
    bool missingCenterPoint = fabs(toolProfile[nPoints * 2 - 2]) > 0.0001f;
    if (missingCenterPoint) {
        nPoints++;
    }

    int buffSize = PROFILE_BUFFER_SIZE(nPoints);
    profilePoints.resize(buffSize);

    // copy profile points
    // Grow the profile slightly outward to reduce simulation artifacts, capped at 0.001 in. so
    // the tool cuts no wider than that past its path (the cutting meshes get the sides to stay
    // within it, see SlicesFor). Points on the axis stay on it, or the mesh opens at the tip.
    // Heights stay as they are, so the tool cuts no deeper than it does; the top grows up, so
    // the cutting edges reach as high as they do.
    constexpr float maxGrow = 0.0254f;  // mm
    const float grow = std::min(diameter * 0.01f, maxGrow);
    outlineGrow = grow;
    for (int i = 0; i < srcBuffSize; i += 2) {
        const bool onAxis = fabs(toolProfile[i]) <= 0.0001f;
        const bool atTop = fabs(toolProfile[i + 1] - toolProfile[1]) <= 0.0001f
            && toolProfile[1] - toolProfile[srcBuffSize - 1] > 2 * grow;
        profilePoints[i] = onAxis ? 0.0f : toolProfile[i] + grow;
        profilePoints[i + 1] = toolProfile[i + 1] + (atTop ? grow : 0.0f);
    }
    if (missingCenterPoint) {
        profilePoints[srcBuffSize] = 0.0F;
        profilePoints[srcBuffSize + 1] = profilePoints[srcBuffSize - 1];
    }

    profilePoints = Mirrored(
        std::vector<float>(profilePoints.begin(), profilePoints.begin() + 2 * nPoints)
    );
    FindDetail(teeth);
    SplitBands();
}

void EndMill::FindDetail(bool teeth)
{
    // A tooth is where the radius grows then shrinks going down, from where growing starts to
    // where shrinking stops; a plateau between two teeth belongs to neither.
    detail = 2 * radius;
    if (!teeth) {
        return;
    }
    float growFrom = 0;   // height where the radius last started to grow
    float shrinkTo = 0;   // height the radius last shrank to
    int direction = 0;    // 1 growing, -1 shrinking, 0 not yet known
    bool peaked = false;  // a tooth's top was passed since growFrom
    auto closeTooth = [&] {
        if (peaked) {
            detail = std::min(detail, growFrom - shrinkTo);
            toothed = true;
            peaked = false;
        }
    };
    for (int i = 1; i < nPoints; i++) {
        const float r0 = std::fabs(profilePoints[2 * i - 2]);
        const float r1 = std::fabs(profilePoints[2 * i]);
        const float z1 = profilePoints[2 * i + 1];
        if (r1 - r0 > FlatRadiusChange) {
            if (direction <= 0) {
                closeTooth();
                growFrom = profilePoints[2 * i - 1];
            }
            direction = 1;
        }
        else if (r0 - r1 > FlatRadiusChange) {
            peaked = peaked || direction > 0;
            direction = -1;
            shrinkTo = z1;
        }
    }
    closeTooth();
}

void EndMill::FindTip(const std::vector<float>& profile)
{
    // Above a flat bottom, the tip's round lies on one circle centered on the flat's edge, as high
    // above the tip as its radius. A V-bit's straight side has a single point, which is no round.
    tipHeight = 0;
    const int n = (int)profile.size() / 2;
    if (n < 2) {
        return;
    }
    const float zTip = profile[2 * n - 1];
    int i = n - 1;
    float flat = 0;
    for (; i >= 0 && std::fabs(profile[2 * i + 1] - zTip) <= FlatRadiusChange; i--) {
        flat = std::max(flat, std::fabs(profile[2 * i]));
    }
    float center = 0;
    int onRound = 0;
    for (; i >= 0; i--) {
        const float across = std::fabs(profile[2 * i]) - flat;
        const float up = profile[2 * i + 1] - zTip;
        if (up <= 0) {
            break;
        }
        const float c = (across * across + up * up) / (2 * up);
        if (onRound > 0 && std::fabs(c - center) > TipRoundTolerance * center) {
            break;
        }
        center = onRound > 0 ? center : c;
        onRound++;
        if (onRound >= 2) {
            tipHeight = up;
        }
    }
}

float EndMill::WidthAt(float height) const
{
    if (nPoints < 2) {
        return 2 * radius;
    }
    float zTip = profilePoints[1];
    for (int i = 1; i < nPoints; i++) {
        zTip = std::min(zTip, profilePoints[2 * i + 1]);
    }
    const float top = zTip + height;
    float widest = 0;
    for (int i = 0; i < nPoints; i++) {
        const float r0 = std::fabs(profilePoints[2 * i]);
        const float z0 = profilePoints[2 * i + 1];
        if (z0 <= top) {
            widest = std::max(widest, r0);
        }
        // where an edge of the outline crosses that height
        if (i + 1 < nPoints) {
            const float r1 = std::fabs(profilePoints[2 * i + 2]);
            const float z1 = profilePoints[2 * i + 3];
            if ((z0 - top) * (z1 - top) < 0) {
                widest = std::max(widest, r0 + (r1 - r0) * (top - z0) / (z1 - z0));
            }
        }
    }
    return 2 * widest;
}

EndMill::~EndMill()
{
    toolShape.FreeResources();
    halfToolShape.FreeResources();
    toolDrawShape.FreeResources();
    pathShape.FreeResources();
    closedPathShape.FreeResources();
}

int EndMill::MeshPoints() const
{
    int points = bandOutlines.empty() ? nPoints : 0;
    for (const std::vector<float>& band : bandOutlines) {
        points += (int)band.size() / 2;
    }
    return points;
}

int EndMill::SlicesFor(float outerRadius, int points) const
{
    // a polygon of n sides on a circle of radius r strays r (1 - cos(pi / n)) from it
    const float ratio = std::clamp(cutTolerance / std::max(outerRadius, 1e-3f), 1e-6f, 1.f);
    const int slices = (int)std::ceil(std::numbers::pi_v<float> / std::acos(1.f - ratio));
    return std::clamp(std::min(slices, slicesThatFit(points)), MinCutSlices, MaxCutSlices);
}

void EndMill::GenerateDisplayLists()
{
    // the meshes that cut and look for collisions, their sides within cutTolerance of round
    const int nslices = SlicesFor(radius, MeshPoints());
    sliceCos = cosf(std::numbers::pi_v<float> / (float)nslices);

    // full tool, in convex bands when its outline has more than one
    BuildBands(toolShape, [nslices](Shape& shape, const std::vector<float>& half) {
        shape.RotateProfile(half.data(), (int)half.size() / 2, 0, 0, nslices, false);
    });

    toolDrawShape.RotateProfile(
        profilePoints.data(),
        nPoints,
        0,
        0,
        std::min(DrawSlices, slicesThatFit(nPoints)),
        false
    );

    // half tool
    BuildBands(halfToolShape, [nslices](Shape& shape, const std::vector<float>& half) {
        shape.RotateProfile(half.data(), (int)half.size() / 2, 0, 0, nslices / 2, true);
    });

    // unit path, as wide as the tool mesh's narrowest: at full width the cap at its start pokes
    // out of the polygon left at the end of the move before where the path turns, and the stock
    // there takes the cap's normal, along the move
    for (auto [shape, width] : {std::pair {&pathShape, sliceCos}, {&closedPathShape, 1.F}}) {
        BuildBands(*shape, [width](Shape& band, const std::vector<float>& half) {
            const std::vector<float> full = Mirrored(half, width);
            band.ExtrudeProfileLinear(full.data(), (int)full.size() / 2, 0, 1, 0, 0, true, false);
        });
    }
}

void EndMill::SplitBands()
{
    // The outline bounds a convex cross-section wherever it only turns clockwise going down;
    // where it turns the other way (a neck above a wider tooth) a band ends and the next starts.
    bandOutlines.clear();
    if (nPoints < 2) {
        return;
    }
    auto radiusAt = [this](int i) {
        return std::fabs(profilePoints[2 * i]);
    };
    auto heightAt = [this](int i) {
        return profilePoints[2 * i + 1];
    };
    std::vector<float> band = {radiusAt(0), heightAt(0)};
    for (int i = 1; i < nPoints; i++) {
        band.insert(band.end(), {radiusAt(i), heightAt(i)});
        if (i + 1 >= nPoints || radiusAt(i) <= 0) {
            continue;
        }
        const float e1r = radiusAt(i) - radiusAt(i - 1);
        const float e1z = heightAt(i) - heightAt(i - 1);
        const float e2r = radiusAt(i + 1) - radiusAt(i);
        const float e2z = heightAt(i + 1) - heightAt(i);
        const float turn = e1r * e2z - e1z * e2r;
        const float scale = std::sqrt((e1r * e1r + e1z * e1z) * (e2r * e2r + e2z * e2z));
        if (turn > BandTurnTolerance * scale) {
            band.insert(band.end(), {0.f, heightAt(i)});
            bandOutlines.push_back(band);
            band = {radiusAt(i), heightAt(i)};
        }
    }
    bandOutlines.push_back(band);
    if (bandOutlines.size() == 1) {
        bandOutlines.clear();
    }
}

std::vector<float> EndMill::Mirrored(const std::vector<float>& half, float scale)
{
    // the outline from the top on one side, down to the axis, and back up the other side
    const int n = (int)half.size() / 2;
    std::vector<float> full(PROFILE_BUFFER_SIZE(n));
    std::copy(half.begin(), half.end(), full.begin());
    for (int i = 0; i < n * 2; i += 2) {
        full[i] *= scale;
    }
    for (int i = 0, j = (2 * n - 2) * 2; i < (n - 1) * 2; i += 2, j -= 2) {
        full[j] = -full[i];
        full[j + 1] = half[i + 1];
    }
    return full;
}

void EndMill::BuildBands(
    Shape& shape,
    const std::function<void(Shape&, const std::vector<float>&)>& build
) const
{
    // the whole outline as one mesh, or each band's as one band of the shape
    if (bandOutlines.empty()) {
        build(shape, std::vector<float>(profilePoints.begin(), profilePoints.begin() + 2 * nPoints));
        return;
    }
    std::vector<Shape> parts(bandOutlines.size());
    for (size_t k = 0; k < bandOutlines.size(); k++) {
        build(parts[k], bandOutlines[k]);
    }
    shape.SetBands(parts);
}

unsigned int EndMill::GenerateArcSegmentDL(float radius, float angleRad, float zShift, Shape* retShape) const
{
    // as wide as the tool mesh's narrowest, as the unit path is; worked out here, as the moves are
    // made before GenerateDisplayLists sets sliceCos
    const float scale = cosf(std::numbers::pi_v<float> / (float)SlicesFor(this->radius, MeshPoints()));
    // The piece is a chord, which falls inside the arc midway; the outer side reaches out so the
    // middle of its chord is on the arc, or rays beside the wall it cuts are left standing. The
    // inner side's chord only cuts a little more.
    const float reachOut = 1.f / cosf(0.5f * fabsf(angleRad));
    BuildBands(
        *retShape,
        [radius, angleRad, zShift, scale, reachOut](Shape& shape, const std::vector<float>& half) {
            std::vector<float> full = Mirrored(half, scale);
            for (size_t i = 0; i < full.size(); i += 2) {
                if (full[i] > 0) {
                    full[i] = (radius + full[i]) * reachOut - radius;
                }
            }
            shape.ExtrudeProfileRadial(
                full.data(),
                (int)full.size() / 2,
                radius,
                angleRad,
                zShift,
                true,
                true
            );
        }
    );
    return 0;
}

}  // namespace CAMSimulator
