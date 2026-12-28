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

#pragma once

#include <chrono>
#include <memory>
#include <thread>

#include <Message_ProgressIndicator.hxx>
#include <Standard_Failure.hxx>
#include <Standard_Version.hxx>

#include <Base/Exception.h>
#include <Base/Sequencer.h>
#include <Mod/Part/PartGlobal.h>


namespace Part
{

class PartExport OperationAborted: public Base::CADKernelError
{
public:
    explicit OperationAborted(const std::string& message = "User aborted");
};

class PartExport ProgressIndicator: public Message_ProgressIndicator
{
public:
    ProgressIndicator();
    ~ProgressIndicator() override;

    void Show(const Message_ProgressScope& theScope, const Standard_Boolean isForce) override;
    Standard_Boolean UserBreak() override;
    void Reset() override;

private:
    std::thread::id owner;
    std::chrono::steady_clock::time_point startTime;
    std::chrono::steady_clock::time_point lastUpdate;
    // no valid percentage: the first reported value is always forwarded
    std::size_t currentStep {static_cast<std::size_t>(-1)};
    std::unique_ptr<Base::SequencerLauncher> progress;
};

template<typename Operation>
void runAbortable(Operation&& operation)
{
    ProgressIndicator progress;
    try {
        operation(progress.Start());
    }
    catch (const Standard_Failure&) {
        if (!progress.UserBreak()) {
            throw;
        }
    }
    if (progress.UserBreak()) {
        throw OperationAborted();
    }
}

}  // namespace Part
