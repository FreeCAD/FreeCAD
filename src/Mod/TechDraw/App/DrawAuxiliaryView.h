// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 WandererFan <wandererfan@gmail.com>                *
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

#include <gp_Pnt.hxx>
#include <TopoDS_Shape.hxx>

#include <App/DocumentObject.h>
#include <App/FeaturePython.h>
#include <App/PropertyLinks.h>
#include <Mod/TechDraw/TechDrawGlobal.h>

#include "DrawViewPart.h"

namespace TechDraw
{
class Face;
}

namespace TechDraw
{

// duplicated from DrawProjectionGroup.  should be centralized.
enum class ViewProjectionConvention {
    FirstAngle = 0,
    ThirdAngle,
    Page
};

// section also makes different section line for ANSI/ISO
enum class AuxiliaryArrowConvention {
    ANSI = 0,       // looks like section line
    ISO            // single arrow
};


class TechDrawExport DrawAuxiliaryView : public DrawViewPart
{
    PROPERTY_HEADER_WITH_OVERRIDE(TechDraw::DrawAuxiliaryView);     //NOLINT

public:
    /// Constructor
    DrawAuxiliaryView();
    ~DrawAuxiliaryView() override = default ;

    App::PropertyLinkSubList BaseReferences;
    App::PropertyString Symbol;
    App::PropertyEnumeration ProjectionType;    // first/third, iso/ansi
    App::PropertyEnumeration ArrowStandard;    // ISO single arrow, ANSI "section line"

    short mustExecute() const override;
    void onChanged(const App::Property* prop) override;
    App::DocumentObjectExecReturn *execute() override;
    PyObject *getPyObject() override;
    const char* getViewProviderName() const override {
        return "TechDrawGui::ViewProviderAuxiliaryView";
    }

    void setDirections();
    void setAlignedRotation();

    std::pair<Base::Vector3d, Base::Vector3d> getArrowGeometry() const;
    DrawViewPart* getBaseView() const;

    Base::Vector3d getAutoPosition() const;
    double getAlignedRotationDeg() const;
    void autoPositionNow();
    Base::Vector3d getSymbolPosition(const QRectF& textBox) const;
    Base::Vector3d getSymbolPositionISO(const QRectF& textBox) const;
    std::pair<Base::Vector3d, Base::Vector3d> getSymbolPositionsANSI(const QRectF& textBox) const;

    std::vector<Base::Vector3d> linePointsANSI() const;
    double centerDistanceAlongVector(Base::Vector3d inVector, const QRectF& textBox) const;

    static const char* ProjectionTypeEnums[];
    static const char* ArrowStandardEnums[];

    ViewProjectionConvention effectiveProjectionConvention() const;
    Base::Vector3d effectiveBasePositionOnPage() const;

    bool isISOProjection() const
        { return effectiveProjectionConvention() == ViewProjectionConvention::FirstAngle; }
    bool isISOArrow() const
        { return static_cast<AuxiliaryArrowConvention>(ArrowStandard.getValue()) ==
                AuxiliaryArrowConvention::ISO; }

    std::string makeCaption();
    std::string makeDisplayCaption() const;
    void formatDisplaySymbol(std::string& caption) const;
    void formatDisplayScale(std::string& caption) const;
    void formatDisplayRotation(std::string& caption) const;
    std::string makeScaleString() const;
    std::string makeRotationString(double auxCalcRotation, double auxSetRotation) const;

protected:
    gp_Ax2 makeCSFromReferences() const ;
    Base::Vector3d calculateAuxDirection() const;
    Base::Vector3d calculateAuxXDirection() const;
    Base::Vector3d alignDirection(Base::Vector3d baseAuxDirectionVec2d) const;

    double getBaseReferenceAngle() const;
    Base::Vector3d getBaseReferenceVec2d() const;
    std::pair<Base::Vector3d, Base::Vector3d> getReferencePoints() const;

    bool centerDistanceSpecialCases(Base::Vector3d inVector, const QRectF& textBox, double& distance) const;

    TopoDS_Shape getShapeFromBase() const;

    Base::Vector3d mapPoint(const Base::Vector3d& inPoint, const gp_Ax2& fromCS, const gp_Ax2& toCS) const;

    std::pair<Base::Vector3d, Base::Vector3d> getEdgeEnds(const TopoDS_Edge& edge) const;

private:


};

using DrawAuxiliaryViewPython = App::FeaturePythonT<DrawAuxiliaryView>;

} //namespace TechDraw
