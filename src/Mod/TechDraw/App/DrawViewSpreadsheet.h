// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2016 WandererFan <wandererfan@gmail.com>                *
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

#include <App/DocumentObject.h>
#include <App/FeaturePython.h>
#include <App/PropertyLinks.h>
#include <Mod/TechDraw/TechDrawGlobal.h>

#include "DrawViewSymbol.h"


namespace TechDraw
{

class TechDrawExport DrawViewSpreadsheet : public TechDraw::DrawViewSymbol
{
    PROPERTY_HEADER_WITH_OVERRIDE(TechDraw::DrawViewSpreadsheet);

public:
    // SVG positions text by its baseline. Keep this ratio shared with the in-view editor so its
    // text does not move when edit mode is toggled.
    static constexpr double TextBaselineHeightRatio = 0.75;
    // Cell sizes come from the Spreadsheet in pixels, and the view draws one pixel as 1/96 inch
    // on the page. TextSize and LineWidth are in mm and are converted with this factor.
    static constexpr double PixelsPerMM = 96.0 / 25.4;

    DrawViewSpreadsheet();
    ~DrawViewSpreadsheet() override;
    App::PropertyLink         Source;
    App::PropertyString       CellStart;
    App::PropertyString       CellEnd;
    App::PropertyFont         Font;
    App::PropertyColor        TextColor;
    App::PropertyLength       LineWidth;
    App::PropertyLength       TextSize;

    App::PropertyLink         Owner;

    App::DocumentObjectExecReturn *execute() override;
    short mustExecute() const override;

    App::PropertyLink *getOwnerProperty() override { return &Owner; }

    std::string getSheetImage();
    double getTextSizePx() const;
    double getLineWidthPx() const;

    const char* getViewProviderName() const override {
        return "TechDrawGui::ViewProviderSpreadsheet";
    }

protected:
    void onChanged(const App::Property* prop) override;
    void handleChangedPropertyType(Base::XMLReader& reader,
                                   const char* TypeName,
                                   App::Property* prop) override;
    std::vector<std::string> getAvailColumns();
    std::string getSVGHead();
    std::string getSVGTail();
    int colInList(const std::vector<std::string>& list,
                   const std::string& toFind);

private:
};

using DrawViewSpreadsheetPython = App::FeaturePythonT<DrawViewSpreadsheet>;


} //namespace TechDraw
