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

#include "PreCompiled.h"

#include "CAMSettings.h"

#include "DlgCAMSimulator.h"
#include <App/Application.h>
#include <Base/Color.h>
#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

using namespace std::literals;

namespace CAMSimulator
{

ParameterGrp::handle SimulatorParams()
{
    return App::GetApplication().GetParameterGroupByPath(
        "User parameter:BaseApp/Preferences/Mod/CAM/Simulator"
    );
}

CAMSettings::CAMSettings(ParameterGrp::handle hGrp, DlgCAMSimulator& dlg)
    : hGrp(hGrp)
    , mDlg(dlg)
{
    hGrp->Attach(this);
}

CAMSettings::~CAMSettings()
{
    hGrp->Detach(this);
}

void CAMSettings::applySettings()
{
    OnChange(*hGrp, "DefaultNormalPathColor");
    OnChange(*hGrp, "DefaultRapidPathColor");
    OnChange(*hGrp, "SimulatorStockColor");
}

// The simulator's colors, by preference name, with their defaults.
static const std::array<std::pair<const char*, unsigned long>, 3> SimColors = {{
    {"SimulatorStockColor", 2156717823UL},  // (0.5, 0.55, 0.9)
    {"SimulatorCutColor", 2161556223UL},    // (0.5, 0.84, 0.73)
    {"SimulatorModelColor", 2996404479UL},  // (0.7, 0.6, 0.5)
}};

// a packed 0xRRGGBBAA preference as an opaque color
static QColor colorOf(const ParameterGrp::handle& grp, const char* name, unsigned long fallback)
{
    const Base::Color c(static_cast<uint32_t>(grp->GetUnsigned(name, fallback)));
    return QColor::fromRgbF(c.r, c.g, c.b);
}

void CAMSettings::OnChange(ParameterGrp::SubjectType& rCaller, ParameterGrp::MessageType Reason)
{
    (void)rCaller;

    if (Reason == "DefaultNormalPathColor"sv || Reason == "DefaultRapidPathColor"sv) {
        mDlg.setPathColor(
            colorOf(hGrp, "DefaultNormalPathColor", 11141375UL),  // dark green (0,170,0)
            colorOf(hGrp, "DefaultRapidPathColor", 2852126975UL)  // dark red (170,0,0)
        );
    }

    for (const auto& [name, fallback] : SimColors) {
        if (Reason == std::string_view(name)) {
            std::vector<QColor> colors;
            for (const auto& [each, eachFallback] : SimColors) {
                colors.push_back(colorOf(hGrp, each, eachFallback));
            }
            mDlg.setSimColors(colors);
            break;
        }
    }
}

}  // namespace CAMSimulator
