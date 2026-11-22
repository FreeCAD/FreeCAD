// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2004 Werner Mayer <wmayer[at]users.sourceforge.net>     *
 *                                                                         *
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This library is free software; you can redistribute it and/or         *
 *   modify it under the terms of the GNU Library General Public           *
 *   License as published by the Free Software Foundation; either          *
 *   version 2 of the License, or (at your option) any later version.      *
 *                                                                         *
 *   This library  is distributed in the hope that it will be useful,      *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with this library; see the file COPYING.LIB. If not,    *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,         *
 *   Suite 330, Boston, MA  02111-1307, USA                                *
 *                                                                         *
 ***************************************************************************/

#include <atomic>
#include <mutex>
#include <vector>
#include <algorithm>
#include <cstdio>

#include "Sequencer.h"
#include "Console.h"

using namespace Base;

namespace Base
{
struct SequencerP
{
    // members
    static std::vector<SequencerBase*> _instances;       /**< A vector of all created instances */
    static std::atomic<SequencerBase*> _activeInstance;  /**< Lock-free pointer to top instance */
    static std::atomic<SequencerLauncher*> _topLauncher; /**< The outermost launcher */
    static std::recursive_mutex mutex;                   /**< A mutex-locker for the launcher */
    /** Sets a global sequencer object.
     * Access to the last registered object is performed by @see Sequencer().
     */
    static void appendInstance(SequencerBase* sb)
    {
        std::lock_guard<std::recursive_mutex> locker(mutex);
        _instances.push_back(sb);
        _activeInstance.store(sb, std::memory_order_release);
    }
    static void removeInstance(SequencerBase* sb)
    {
        std::lock_guard<std::recursive_mutex> locker(mutex);
        const auto it = std::ranges::find(_instances, sb);
        if (it != _instances.end()) {
            _instances.erase(it);
        }
        _activeInstance.store(
            _instances.empty() ? nullptr : _instances.back(),
            std::memory_order_release
        );
    }
    static SequencerBase& getInstance()
    {
        return *_instances.back();
    }
};

/**
 * The _instances member just stores the pointer of the
 * all instantiated SequencerBase objects.
 */
std::vector<SequencerBase*> SequencerP::_instances;
std::atomic<SequencerBase*> SequencerP::_activeInstance {nullptr};
std::atomic<SequencerLauncher*> SequencerP::_topLauncher {nullptr};
std::recursive_mutex SequencerP::mutex;
}  // namespace Base

SequencerBase& SequencerBase::Instance()
{
    if (auto* inst = SequencerP::_activeInstance.load(std::memory_order_acquire)) {
        return *inst;
    }

    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    // not initialized?
    if (SequencerP::_instances.empty()) {
        new ConsoleSequencer();
    }

    return SequencerP::getInstance();
}

SequencerBase::SequencerBase()
{
    SequencerP::appendInstance(this);
}

SequencerBase::~SequencerBase()
{
    SequencerP::removeInstance(this);
}

bool SequencerBase::start(const char* pszStr, size_t steps)
{
    // reset current state of progress (in percent)
    this->_nLastPercentage = -1;

    this->nTotalSteps = steps;
    this->nProgress = 0;
    this->_bCanceled.store(false, std::memory_order_relaxed);

    setText(pszStr);

    // reimplemented in sub-classes
    if (!this->_bLocked) {
        startStep();
    }

    return true;
}

size_t SequencerBase::numberOfSteps() const
{
    return this->nTotalSteps;
}

void SequencerBase::startStep()
{}

void SequencerBase::stopStep()
{}

bool SequencerBase::next(bool canAbort)
{
    this->nProgress++;
    float fDiv = this->nTotalSteps > 0 ? static_cast<float>(this->nTotalSteps) : 1000.0F;
    int perc = int((float(this->nProgress) * (100.0F / fDiv)));

    // do only an update if we have increased by one percent
    if (perc > this->_nLastPercentage) {
        this->_nLastPercentage = perc;

        // if not locked
        if (!this->_bLocked) {
            nextStep(canAbort);
        }
    }

    return this->nProgress < this->nTotalSteps;
}

void SequencerBase::nextStep(bool /*next*/)
{}

void SequencerBase::setProgress(size_t /*value*/)
{}

void SequencerBase::nestedProgress()
{}

bool SequencerBase::hasPendingActions() const
{
    return false;
}

void SequencerBase::dispatchPendingActions()
{}

bool SequencerBase::stop()
{
    resetData();
    stopStep();
    return true;
}

void SequencerBase::pause()
{}

void SequencerBase::resume()
{}

bool SequencerBase::isBlocking() const
{
    return true;
}

bool SequencerBase::setLocked(bool bLocked)
{
    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    bool old = this->_bLocked;
    this->_bLocked = bLocked;
    return old;
}

bool SequencerBase::isLocked() const
{
    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    return this->_bLocked;
}

bool SequencerBase::isRunning() const
{
    return SequencerP::_topLauncher.load(std::memory_order_acquire) != nullptr;
}

bool SequencerBase::wasCanceled() const
{
    return this->_bCanceled.load(std::memory_order_relaxed);
}

void SequencerBase::tryToCancel()
{
    this->_bCanceled.store(true, std::memory_order_relaxed);
}

void SequencerBase::rejectCancel()
{
    this->_bCanceled.store(false, std::memory_order_relaxed);
}

int SequencerBase::progressInPercent() const
{
    return this->_nLastPercentage;
}

void SequencerBase::resetData()
{
    this->_bCanceled.store(false, std::memory_order_relaxed);
}

void SequencerBase::setText(const char* /*text*/)
{}

// ---------------------------------------------------------

using Base::ConsoleSequencer;

void ConsoleSequencer::setText(const char* pszTxt)
{
    Base::Console().log("{}...\n", pszTxt);
}

void ConsoleSequencer::startStep()
{}

void ConsoleSequencer::nextStep(bool /*canAbort*/)
{
    if (this->nTotalSteps != 0) {
        Base::Console().log("\t\t\t\t\t\t({} %)\t\r", progressInPercent());
    }
}

void ConsoleSequencer::resetData()
{
    SequencerBase::resetData();
    Base::Console().log("\t\t\t\t\t\t\t\t\r");
}

// ---------------------------------------------------------

SequencerLauncher::SequencerLauncher(const char* pszStr, size_t steps)
{
    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    // Have we already an instance of SequencerLauncher created?
    if (!SequencerP::_topLauncher.load(std::memory_order_relaxed)) {
        SequencerBase::Instance().start(pszStr, steps);
        SequencerP::_topLauncher.store(this, std::memory_order_release);
    }
}

SequencerLauncher::~SequencerLauncher()
{
    stop();
}

void SequencerLauncher::setText(const char* pszTxt)
{
    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    if (!SequencerP::_topLauncher.load(std::memory_order_relaxed)) {
        return;
    }
    SequencerBase::Instance().setText(pszTxt);
}

bool SequencerLauncher::next(bool canAbort)
{
    SequencerBase* sequencer = nullptr;
    bool moreSteps = true;
    bool dispatch = false;
    {
        std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
        if (SequencerP::_topLauncher.load(std::memory_order_relaxed) != this) {
            return true;  // ignore
        }
        sequencer = &SequencerBase::Instance();
        moreSteps = sequencer->next(canAbort);
        dispatch = sequencer->hasPendingActions();
    }
    if (dispatch) {
        sequencer->dispatchPendingActions();
    }
    return moreSteps;
}

void SequencerLauncher::setProgress(size_t pos)
{
    SequencerBase* sequencer = nullptr;
    bool dispatch = false;
    {
        std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
        auto* top = SequencerP::_topLauncher.load(std::memory_order_relaxed);
        if (!top) {
            return;
        }
        sequencer = &SequencerBase::Instance();
        if (!sequencer->_bLocked) {
            if (top == this) {
                sequencer->setProgress(pos);
            }
            else {
                sequencer->nestedProgress();
            }
        }
        dispatch = sequencer->hasPendingActions();
    }
    if (dispatch) {
        sequencer->dispatchPendingActions();
    }
}

size_t SequencerLauncher::numberOfSteps() const
{
    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    return SequencerBase::Instance().numberOfSteps();
}

bool SequencerLauncher::wasCanceled() const
{
    return SequencerBase::Instance().wasCanceled();
}

void SequencerLauncher::stop()
{
    std::lock_guard<std::recursive_mutex> locker(SequencerP::mutex);
    if (SequencerP::_topLauncher.load(std::memory_order_relaxed) == this) {
        SequencerBase::Instance().stop();
        SequencerP::_topLauncher.store(nullptr, std::memory_order_release);
    }
}
