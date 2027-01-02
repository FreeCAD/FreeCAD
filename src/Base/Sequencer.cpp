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
    static std::vector<SequencerBase*> _instances; /**< A vector of all created instances */
    /** The outermost launcher. Its thread owns the progress, see SequencerLauncher. */
    static std::atomic<SequencerLauncher*> _topLauncher;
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
            nextStep(canAbort);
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

fastsignals::signal<void()>& SequencerBase::signalFinished()
{
    static fastsignals::signal<void()> signal;
    return signal;
}

void SequencerBase::forceStop()
{
    if (!isRunning()) {
        return;
    }
    stop();
    SequencerP::_topLauncher = nullptr;
    signalFinished()();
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
    // Have we already an instance of SequencerLauncher created?
    SequencerLauncher* none = nullptr;
    if (!SequencerP::_topLauncher.compare_exchange_strong(none, this)) {
        return;
    }

    try {
        SequencerBase::Instance().start(pszStr, steps);
    }
    catch (...) {
        SequencerP::_topLauncher = nullptr;  // the destructor is not called
        throw;
    }
}

SequencerLauncher::~SequencerLauncher()
{
    if (SequencerP::_topLauncher != this) {
        return;
    }
    SequencerBase::Instance().stop();
    SequencerP::_topLauncher = nullptr;
    SequencerBase::signalFinished()();
}

void SequencerLauncher::setText(const char* pszTxt)
{
    if (SequencerP::_topLauncher != this) {
        return;  // the text belongs to the enclosing operation
    }
    SequencerBase::Instance().setText(pszTxt);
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
    if (SequencerP::_topLauncher != this) {
        // the position belongs to the range of the enclosing operation
        SequencerBase::Instance().refresh();
        return;
    }
    SequencerBase::Instance().setProgress(pos);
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
    SequencerBase::Instance().stop();
}
