// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 Mo-1Kh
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

#include <string>
#include <vector>

#include <App/PropertyStandard.h>
#include <App/PropertyUnits.h>
#include <Mod/TechDraw/App/DrawGeomTolerance.h>
#include <Mod/TechDraw/TechDrawGlobal.h>

#include "ViewProviderDrawingView.h"

class QMenu;
class QObject;

namespace TechDrawGui
{

class TechDrawGuiExport ViewProviderGeomTolerance: public ViewProviderDrawingView
{
    PROPERTY_HEADER_WITH_OVERRIDE(TechDrawGui::ViewProviderGeomTolerance);

public:
    enum EditMode : int
    {
        CreateEditMode = 1
    };

    ViewProviderGeomTolerance();
    ~ViewProviderGeomTolerance() override = default;

    App::PropertyFont Font;
    App::PropertyLength FontSize;
    App::PropertyColor Color;
    App::PropertyEnumeration FrameLineStyle;
    App::PropertyLength FrameLineWidth;
    App::PropertyEnumeration LeaderLineStyle;
    App::PropertyLength LeaderLineWidth;

    bool useNewSelectionModel() const override { return false; }
    bool doubleClicked() override;
    void setupContextMenu(QMenu* menu, QObject* receiver, const char* member) override;
    bool setEdit(int ModNum) override;
    bool canDelete(App::DocumentObject* obj) const override;
    bool onDelete(const std::vector<std::string>& parms) override;
    void onChanged(const App::Property* prop) override;
    TechDraw::DrawGeomTolerance* getViewObject() const override;
};

} // namespace TechDrawGui
