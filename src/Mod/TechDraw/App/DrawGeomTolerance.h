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

#include <QPointF>
#include <QRectF>

#include <App/DocumentObject.h>
#include <App/FeaturePython.h>
#include <App/PropertyLinks.h>
#include <App/PropertyStandard.h>
#include <App/PropertyUnits.h>
#include <Base/Vector3D.h>
#include <Mod/TechDraw/TechDrawGlobal.h>
#include "DrawView.h"


namespace TechDraw
{

enum class ToleranceSymbol : int
{
    Straightness = 0,
    Flatness,
    Circularity,
    Cylindricity,
    ProfileOfALine,
    ProfileOfASurface,
    Parallelism,
    Perpendicularity,
    Angularity,
    CircularRunout,
    TotalRunout,
    Position,
    Concentricity,
    Symmetry
};

enum class LeaderShape : int
{
    Straight = 0,
    Bent,
    Perpendicular
};

enum class LeaderSide : int
{
    Left = 0,
    Right,
    Nearest
};

class TechDrawExport DrawGeomTolerance: public TechDraw::DrawView
{
    PROPERTY_HEADER_WITH_OVERRIDE(TechDraw::DrawGeomTolerance);

public:
    DrawGeomTolerance();
    ~DrawGeomTolerance() override = default;



    App::PropertyLink SourceView;
    App::PropertyDistance OriginX;
    App::PropertyDistance OriginY;
    App::PropertyEnumeration EndType;
    App::PropertyEnumeration LeaderShape;
    App::PropertyEnumeration LeaderSide;
    App::PropertyAngle FrameAngle;
    App::PropertyEnumeration ToleranceType;
    App::PropertyString ToleranceValue;
    App::PropertyString DatumA;
    App::PropertyString DatumB;
    App::PropertyString DatumC;

    short mustExecute() const override;
    App::DocumentObjectExecReturn* execute() override;
    const char* getViewProviderName() const override { return "TechDrawGui::ViewProviderGeomTolerance"; }
    PyObject* getPyObject() override;
    QRectF getRect() const override { return {0.0, 0.0, 1.0, 1.0}; }
    App::PropertyLink* getOwnerProperty() override { return &SourceView; }
    bool snapsToPosition() const override { return false; }
    void handleXYLock() override;
    DrawView* getParentView() const;
    QPointF getOrigin() const;
    void setOrigin(const QPointF& pt);
    void setOrigin(const Base::Vector3d& pt);

    static const char* ToleranceTypeEnums[];
    static const char* LeaderShapeEnums[];
    static const char* LeaderSideEnums[];

protected:
    void onChanged(const App::Property* prop) override;
};

using DrawGeomTolerancePython = App::FeaturePythonT<DrawGeomTolerance>;

}  // namespace TechDraw
