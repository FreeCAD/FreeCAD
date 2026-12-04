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
#include <string_view>

using namespace std::literals;

namespace CAMSimulator
{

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

static QColor getColor(const ParameterGrp::handle& hGrp, const char* name, unsigned long def)
{
    const unsigned long col = hGrp->GetUnsigned(name, def);
    return QColor((col >> 24) & 0xff, (col >> 16) & 0xff, (col >> 8) & 0xff);
}

void CAMSettings::applySettings()
{
    OnChange(*hGrp, "DefaultNormalPathColor");
    OnChange(*hGrp, "DefaultRapidPathColor");
    OnChange(*hGrp, "SimulatorStockColor");
    OnChange(*hGrp, "SimulatorFinishedColor");
}

void CAMSettings::OnChange(ParameterGrp::SubjectType& rCaller, ParameterGrp::MessageType Reason)
{
    (void)rCaller;

    if (Reason == "DefaultNormalPathColor"sv || Reason == "DefaultRapidPathColor"sv) {

        const unsigned long lcol
            = hGrp->GetUnsigned("DefaultNormalPathColor", 11141375UL);  // dark green (0,170,0)
        float lr, lg, lb;
        lr = ((lcol >> 24) & 0xff) / 255.0;
        lg = ((lcol >> 16) & 0xff) / 255.0;
        lb = ((lcol >> 8) & 0xff) / 255.0;

        const unsigned long rcol
            = hGrp->GetUnsigned("DefaultRapidPathColor", 2852126975UL);  // dark red (170,0,0)
        float rr, rg, rb;
        rr = ((rcol >> 24) & 0xff) / 255.0;
        rg = ((rcol >> 16) & 0xff) / 255.0;
        rb = ((rcol >> 8) & 0xff) / 255.0;

        mDlg.setPathColor(QColor::fromRgbF(lr, lg, lb), QColor::fromRgbF(rr, rg, rb));
    }
    else if (
        Reason == "SimulatorStockColor"sv || Reason == "SimulatorCutColor"sv
        || Reason == "SimulatorToolColor"sv || Reason == "SimulatorModelColor"sv
    ) {
        mDlg.setSolidColors(
            getColor(hGrp, "SimulatorStockColor", 2156717823UL),  // (128,140,230)
            getColor(hGrp, "SimulatorCutColor", 2161556223UL),    // (128,214,186)
            getColor(hGrp, "SimulatorToolColor", 2154188031UL),   // (128,102,76)
            getColor(hGrp, "SimulatorModelColor", 2996404479UL)   // (178,153,128)
        );
    }
    else if (
        Reason == "SimulatorFinishedColor"sv || Reason == "SimulatorCollisionColor"sv
        || Reason == "SimulatorFinishTolerance"sv
    ) {
        mDlg.setModelCheck(
            getColor(hGrp, "SimulatorFinishedColor", 4039659775UL),   // (240,200,80)
            getColor(hGrp, "SimulatorCollisionColor", 3861391615UL),  // (230,40,40)
            hGrp->GetFloat("SimulatorFinishTolerance", 0.05)
        );
    }
}

}  // namespace CAMSimulator
