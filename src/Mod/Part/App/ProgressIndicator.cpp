// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2009 Werner Mayer <wmayer[at]users.sourceforge.net>     *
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

#include "PreCompiled.h"

#include <algorithm>

#include "ProgressIndicator.h"


using namespace Part;

namespace
{
// A shorter operation neither shows progress nor handles input, which keeps the
// application from repainting in the middle of the many short operations of a
// recompute. This matches the delay after which the progress bar appears.
constexpr std::chrono::seconds minimumDuration {2};
// Input has to be handled also while the position does not change.
constexpr std::chrono::milliseconds updateInterval {100};
}  // namespace

OperationAborted::OperationAborted(const std::string& message)
    : Base::CADKernelError(message)
{}

/*!
  \code
  #include <XSControl_WorkSession.hxx>
  #include <Transfer_TransientProcess.hxx>

  STEPControl_Reader aReader;
  Handle(Message_ProgressIndicator) pi = new ProgressIndicator();

  aReader.ReadFile("myfile.stp");
  aReader.TransferRoots(pi->Start());

  \endcode
 */

ProgressIndicator::ProgressIndicator()
    : owner(std::this_thread::get_id())
    , startTime(std::chrono::steady_clock::now())
{
    progress = std::make_unique<Base::SequencerLauncher>("Processing...", 100);
}

ProgressIndicator::~ProgressIndicator() = default;

void ProgressIndicator::Show(const Message_ProgressScope& theScope, const Standard_Boolean isForce)
{
    (void)isForce;
    if (std::this_thread::get_id() != owner) {
        return;
    }
    // Checked before the position is recorded, so the first update after the
    // delay is forwarded even if the position has not changed in the meantime.
    const auto now = std::chrono::steady_clock::now();
    if (now - startTime < minimumDuration) {
        return;
    }
    // theScope is the sub-scope being advanced; its value says nothing about the whole operation
    auto current = static_cast<std::size_t>(100.0 * std::clamp(GetPosition(), 0.0, 1.0));
    if (current != currentStep || now - lastUpdate >= updateInterval) {
        currentStep = current;
        lastUpdate = now;
        const char* name = theScope.Name();
        progress->setText(name ? name : "Processing...");
        progress->setProgress(currentStep);
    }
}

Standard_Boolean ProgressIndicator::UserBreak()
{
    return progress->wasCanceled();
}

void ProgressIndicator::Reset()
{}
