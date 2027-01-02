// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 FreeCAD contributors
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
#pragma once

#include <functional>

#include <Mod/Part/PartGlobal.h>

namespace Part
{

/**
 * @brief Installs process-wide SIGSEGV and SIGBUS handlers; later calls do nothing.
 *
 * A fault inside an OCCT try block (OCC_CATCH_SIGNALS) jumps there and becomes a
 * Standard_Failure. Any other fault goes to the previously installed handler, for example
 * the crash reporter. Only Linux and macOS install the handlers; elsewhere this does nothing.
 */
PartExport void installOcctFaultHandlers();

/**
 * @brief Calls @p operation and turns a SIGSEGV or SIGBUS inside it into a Standard_Failure.
 *
 * The jump skips the destructors of the frames inside @p operation, so wrap only the OCCT
 * call. Part::Feature::recompute() is the one deliberate exception. Code outside Part uses
 * this, so it needs no OCC_CONVERT_SIGNALS. Off Linux and macOS it only calls @p operation.
 * @throws Standard_Failure A subclass such as OSD_SIGSEGV when @p operation faults.
 */
PartExport void catchOcctFaults(const std::function<void()>& operation);

}  // namespace Part
