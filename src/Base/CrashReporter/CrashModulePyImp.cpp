// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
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

#include <CXX/Python3/Objects.hxx>

#include <format>
#include <string>

#include "CrashReporter/CrashModulePy.h"
#include "CrashReporter/CrashModulePy.cpp"  // NOLINT

using namespace Base;

std::string CrashModulePy::representation() const
{
    const PointerType module = getParsedModulePtr();
    return std::format(
        "<CrashModule {} at 0x{:016X}: {}>",
        module->name,
        module->loadAddress,
        module->debugID.value_or("<no debug ID>")
    );
}

Py::String CrashModulePy::getname() const
{
    return getParsedModulePtr()->name;
}

Py::Long CrashModulePy::getload_address() const
{
    return Py::Long(getParsedModulePtr()->loadAddress);
}

Py::Long CrashModulePy::getsize() const
{
    return Py::Long(getParsedModulePtr()->size);
}

// These getters return "value or None", so slicing the typed PyCXX wrapper down to Py::Object
// is intentional: the discarded accepts() override is the one we do not want to enforce.
Py::Object CrashModulePy::getdebug_id() const
{
    const auto& debugID = getParsedModulePtr()->debugID;
    if (!debugID.has_value()) {
        return Py::None();
    }
    // NOLINTNEXTLINE(cppcoreguidelines-slicing)
    return Py::String(debugID.value());
}

Py::Object CrashModulePy::getcode_id() const
{
    const auto& codeID = getParsedModulePtr()->codeID;
    if (!codeID.has_value()) {
        return Py::None();
    }
    // NOLINTNEXTLINE(cppcoreguidelines-slicing)
    return Py::String(codeID.value());
}

PyObject* CrashModulePy::getCustomAttributes(const char* /*attr*/) const
{
    return nullptr;
}

int CrashModulePy::setCustomAttributes(const char* /*attr*/, PyObject* /*obj*/)
{
    return 0;
}
