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

#pragma once

#include <Base/Quantity.h>
#include <Base/Unit.h>
#include <algorithm>
#include <cstdio>
#include <string>

namespace CAMSimulator
{

constexpr double MmPerInch = 25.4;
constexpr double SecondsPerMinute = 60.0;

// The units the simulator shows lengths and feeds in: the post's, which SetUnits gives it from
// the machine or the Job's post; the user's unit schema until it is told.
enum class SimUnits
{
    Schema,
    Metric,
    Imperial,
};

inline SimUnits& simUnits()
{
    static SimUnits units = SimUnits::Schema;
    return units;
}

// mm per shown length unit, and its name
inline void simLengthUnit(double& factor, std::string& unit)
{
    switch (simUnits()) {
        case SimUnits::Metric:
            factor = 1.0;
            unit = "mm";
            return;
        case SimUnits::Imperial:
            factor = MmPerInch;
            unit = "in";
            return;
        default:
            Base::Quantity(1, Base::Unit::Length).getUserString(factor, unit);
            factor = factor != 0 ? factor : 1.0;
    }
}

// how many decimals a length shows: a thousandth of a mm or a ten-thousandth of an inch
inline int simLengthDecimals(double factor)
{
    return factor > 1 ? 4 : 3;
}

// a length in mm as the simulator shows it, with its unit
inline std::string simLength(double mm)
{
    double factor = 1;
    std::string unit;
    simLengthUnit(factor, unit);
    char text[64];
    std::snprintf(text, sizeof(text), "%.*f %s", simLengthDecimals(factor), mm / factor, unit.c_str());
    return text;
}

// mm/s per shown feed unit (per minute), and its name; feed, in mm/s, picks the schema's unit
inline void simFeedUnit(double feed, double& factor, std::string& unit)
{
    switch (simUnits()) {
        case SimUnits::Metric:
            factor = 1.0 / SecondsPerMinute;
            unit = "mm/min";
            return;
        case SimUnits::Imperial:
            factor = MmPerInch / SecondsPerMinute;
            unit = "in/min";
            return;
        default:
            Base::Quantity(std::max(feed, 1.0), Base::Unit::Velocity).getUserString(factor, unit);
            factor = factor != 0 ? factor : 1.0;
    }
}

}  // namespace CAMSimulator
