// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2025 Werner Mayer <wmayer[at]users.sourceforge.net>     *
 *                                                                         *
 *   This file is part of FreeCAD.                                         *
 *                                                                         *
 *   FreeCAD is free software: you can redistribute it and/or modify it    *
 *   under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1 of the  *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful, but        *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
 *   Lesser General Public License for more details.                       *
 *                                                                         *
 *   You should have received a copy of the GNU Lesser General Public      *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#pragma once

#include <functional>

#include <Mod/Part/PartGlobal.h>

namespace Part
{

/**
 * @brief Converts signals raised inside an OCCT call (e.g. SIGSEGV) into a Standard_Failure.
 *
 * Use run() to guard a call. Constructing the object alone only installs the handlers, without
 * the Standard_ErrorHandler they jump to, so a fault would terminate the process.
 * On Windows run() just calls the function; the SEH translator covers that platform.
 */
class PartExport OcctFaultGuard
{
public:
    OcctFaultGuard();
    ~OcctFaultGuard();

    OcctFaultGuard(const OcctFaultGuard&) = default;
    OcctFaultGuard(OcctFaultGuard&&) = default;
    OcctFaultGuard& operator=(const OcctFaultGuard&) = default;
    OcctFaultGuard& operator=(OcctFaultGuard&&) = default;

    /**
     * @brief Calls @p operation and turns a fault inside it into a Standard_Failure.
     *
     * Wrap only the OCCT call: the jump skips destructors in the frames inside @p operation.
     * Previous signal actions are restored on every exit.
     * @param[in] operation The OCCT call to guard.
     * @throws Standard_Failure A subclass such as OSD_SIGSEGV when @p operation faults.
     */
    static void run(const std::function<void()>& operation);

private:
    [[maybe_unused]] bool enabled {false};
};

}  // namespace Part
