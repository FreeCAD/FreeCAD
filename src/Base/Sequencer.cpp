// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2004 Werner Mayer <wmayer[at]users.sourceforge.net>     *
 *   Copyright (c) 2026 Pieter Hijma <info@pieterhijma.net>                *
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

#include <mutex>
#include <vector>
#include <algorithm>
#include <cstdio>

#include "Sequencer.h"
#include "Console.h"

using namespace Base;

namespace Base
{
/* # Locking scheme
 *
 * ## Background
 *
 * One progress indicator (the active SequencerBase) is shared by the whole
 * process.  A SequencerLauncher reports progress to it and only the outermost
 * ("top") launcher drives the indicator.  Launchers created while another one
 * is running are "nested" and mostly no-ops.  The GUI sequencers call
 * processEvents() or show a modal dialog from startStep(), nextStep(),
 * setProgress(), and refresh(), so these calls may take long and may re-enter
 * arbitrary code, for example a recompute that runs OCC algorithms on worker
 * threads.  These worker threads use nested launchers and poll wasCanceled().
 * The setText() and stop() of a nested launcher are ignored and its
 * setProgress() only calls refresh(), so that it does not change the progress
 * of the enclosing operation.
 *
 * ## Data protection and granularity
 *
 * SequencerP::_topLauncher (std::atomic, lock-free)
 *   The top launcher or nullptr.  A launcher becomes top with a
 *   compare-exchange from nullptr in its constructor and resets itself in the
 *   destructor, or in the constructor if start() throws.  As such an atomic
 *   pointer is sufficient protection.
 *
 * SequencerBase::_bCanceled, SequencerBase::_bLocked (std::atomic, lock-free)
 *   These flags can be set and read independently.  Because of this, atomics
 *   form sufficient protection.  Skipping an update is only a cosmetic delay
 *   and updated in the next poll.  Because these flags are polled often,
 *   atomics are the right level of granularity.
 *
 * SequencerP::mutex (std::recursive_mutex)
 *   Serializes the calls into the virtual "driver" methods of the active
 *   sequencer: startStep(), setText(), nextStep(), setProgress(), refresh(),
 *   resetData(), and stopStep().  As a result it protects the private (GUI)
 *   state of the subclasses that those methods use.  It is taken
 *   - blocking: by the top launcher, around start() in its constructor and
 *     around stop() in its destructor and in stop();
 *   - with try_lock: around nextStep() in SequencerBase::next() and in
 *     SequencerLauncher::setText() and setProgress() (also around refresh()
 *     for nested launchers).  If the mutex is busy, the update is skipped.
 *   Because there is only one active progress indicator, finer-grained locking
 *   would not allow more concurrency.  Additionally, the mutex covers complete
 *   virtual calls as the subclasses don't lock their own state.  With try_lock
 *   for mid- operation updates, skipping is cheaper and safer than waiting and
 *   leads only to cosmetic delays.
 *   The mutex is recursive because the holder re-enters the sequencer from the
 *   event loop on the same thread.
 */
struct SequencerP
{
    // members
    static std::vector<SequencerBase*> _instances;        // A vector of all created instances
    static std::atomic<SequencerLauncher*> _topLauncher;  // The outermost launcher
    static std::recursive_mutex mutex;                    // A mutex-locker for the launcher
    /** Sets a global sequencer object.
     * Access to the last registered object is performed by @see Sequencer().
     */
    static void appendInstance(SequencerBase* sb)
    {
        _instances.push_back(sb);
    }
    static void removeInstance(SequencerBase* sb)
    {
        const auto it = std::ranges::find(_instances, sb);
        _instances.erase(it);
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
std::atomic<SequencerLauncher*> SequencerP::_topLauncher {nullptr};
std::recursive_mutex SequencerP::mutex;
}  // namespace Base

SequencerBase& SequencerBase::Instance()
{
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
    this->_bCanceled = false;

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
    if (!canAbort) {
        // Nobody asks the user about a cancel request of an operation that cannot be
        // aborted, so drop it instead of failing every nested operation that honors it.
        this->_bCanceled = false;
    }

    this->nProgress++;
    float fDiv = this->nTotalSteps > 0 ? static_cast<float>(this->nTotalSteps) : 1000.0F;
    int perc = int((float(this->nProgress) * (100.0F / fDiv)));

    // do only an update if we have increased by one percent
    if (perc > this->_nLastPercentage) {
        this->_nLastPercentage = perc;

        // if not locked
        if (!this->_bLocked) {
            // try_lock: skip the visual update rather than block, see the locking scheme.
            std::unique_lock<std::recursive_mutex> locker(SequencerP::mutex, std::try_to_lock);
            if (locker.owns_lock()) {
                nextStep(canAbort);
            }
        }
    }

    return this->nProgress < this->nTotalSteps;
}

void SequencerBase::nextStep(bool /*next*/)
{}

void SequencerBase::setProgress(size_t /*value*/)
{}

void SequencerBase::refresh()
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
    return this->_bLocked.exchange(bLocked);
}

bool SequencerBase::isLocked() const
{
    return this->_bLocked;
}

bool SequencerBase::isRunning() const
{
    return (SequencerP::_topLauncher != nullptr);
}

bool SequencerBase::wasCanceled() const
{
    return this->_bCanceled;
}

void SequencerBase::tryToCancel()
{
    this->_bCanceled = true;
}

void SequencerBase::rejectCancel()
{
    this->_bCanceled = false;
}

int SequencerBase::progressInPercent() const
{
    return this->_nLastPercentage;
}

void SequencerBase::resetData()
{
    this->_bCanceled = false;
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
    // Only the outermost launcher drives the sequencer.  Claim this role
    // without locking so that nested launchers never block.
    SequencerLauncher* expected = nullptr;
    if (!SequencerP::_topLauncher.compare_exchange_strong(expected, this)) {
        return;
    }
    try {
        std::scoped_lock locker(SequencerP::mutex);
        SequencerBase::Instance().start(pszStr, steps);
    }
    catch (...) {
        // The destructor is not called, so release the top launcher role here.
        SequencerP::_topLauncher = nullptr;
        throw;
    }
}

SequencerLauncher::~SequencerLauncher()
{
    if (SequencerP::_topLauncher == this) {
        std::scoped_lock locker(SequencerP::mutex);
        SequencerBase::Instance().stop();
        SequencerP::_topLauncher = nullptr;
    }
}

void SequencerLauncher::setText(const char* pszTxt)
{
    if (SequencerP::_topLauncher != this) {
        return;  // the text belongs to the enclosing operation
    }
    std::unique_lock<std::recursive_mutex> locker(SequencerP::mutex, std::try_to_lock);
    if (locker.owns_lock()) {
        SequencerBase::Instance().setText(pszTxt);
    }
}

bool SequencerLauncher::next(bool canAbort)
{
    if (SequencerP::_topLauncher != this) {
        return true;  // ignore
    }
    return SequencerBase::Instance().next(canAbort);
}

void SequencerLauncher::setProgress(size_t pos)
{
    std::unique_lock<std::recursive_mutex> locker(SequencerP::mutex, std::try_to_lock);
    if (!locker.owns_lock()) {
        return;
    }
    if (SequencerP::_topLauncher != this) {
        // the position belongs to the range of the enclosing operation
        SequencerBase::Instance().refresh();
        return;
    }
    SequencerBase::Instance().setProgress(pos);
}

size_t SequencerLauncher::numberOfSteps() const
{
    return SequencerBase::Instance().numberOfSteps();
}

bool SequencerLauncher::wasCanceled() const
{
    return SequencerBase::Instance().wasCanceled();
}

void SequencerLauncher::stop()
{
    if (SequencerP::_topLauncher != this) {
        return;  // the enclosing operation is still running
    }
    std::scoped_lock locker(SequencerP::mutex);
    SequencerBase::Instance().stop();
}
