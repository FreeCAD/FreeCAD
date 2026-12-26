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


#include <BRep_Tool.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>

#include <App/FeaturePythonPyImp.h>
#include <Base/Console.h>
#include <Base/Parameter.h>
#include <Base/UnitsApi.h>
#include "Base/Tools.h"

#include "DrawAuxiliaryView.h"
#include "DrawAuxiliaryViewPy.h"

#include "Preferences.h"
#include "DrawUtil.h"
#include "DrawPage.h"

using namespace TechDraw;
using DU = DrawUtil;

//NOLINTBEGIN  c-style arrays
const char* DrawAuxiliaryView::ProjectionTypeEnums[] = {"First angle", "Third angle",
                                                    "Default",//Use Page setting
                                                    nullptr};

const char* DrawAuxiliaryView::ArrowStandardEnums[] = {"ANSI", "ISO",
                                                    nullptr};
//NOLINTEND

//===========================================================================
// DrawAuxiliaryView
//===========================================================================


PROPERTY_SOURCE(TechDraw::DrawAuxiliaryView, TechDraw::DrawViewPart)    //NOLINT

DrawAuxiliaryView::DrawAuxiliaryView()
{
    static const char* agroup = "Auxiliary";

    ADD_PROPERTY_TYPE(BaseReferences,
                      (nullptr, nullptr),
                      agroup,
                      (App::Prop_None),
                      "Base view geometry used to calculate projection direction.");
    BaseReferences.setScope(App::LinkScope::Global);
    ADD_PROPERTY_TYPE(Symbol,
                  (""),
                  agroup,
                  App::Prop_Output,
                  "An identifier for this auxiliary view.");

    ProjectionType.setEnums(ProjectionTypeEnums);       // NOLINT  array->pointer
    ADD_PROPERTY_TYPE(ProjectionType, ((long)Preferences::projectionAngle()), agroup, App::Prop_None,
                      "First or Third angle projection of this auxiliary view.");

    ArrowStandard.setEnums(ArrowStandardEnums);         // NOLINT  array->pointer
    ADD_PROPERTY_TYPE(ArrowStandard, ((long)Preferences::sectionLineConvention()), agroup, App::Prop_None,
                      "Choice of ISO arrow or ANSI line with double arrows.");
}

short DrawAuxiliaryView::mustExecute() const
{
    if (isRestoring()) {
        return TechDraw::DrawViewPart::mustExecute();
    }

    if (BaseReferences.isTouched() ||
        Symbol.isTouched()) {
        return 1;
    }

    return TechDraw::DrawViewPart::mustExecute();
}

void DrawAuxiliaryView::onChanged(const App::Property* prop)
{
    if (isRestoring()) {
        DrawViewPart::onChanged(prop);
        return;
    }

    if (prop == &Symbol ||
        prop == &Scale) {
        Caption.setValue(makeCaption());
    }

    if (prop == &ProjectionType ||
        prop == &ArrowStandard) {
        setDirections();
        setAlignedRotation();
        autoPositionNow();
        getBaseView()->touch();
    }

    DrawViewPart::onChanged(prop);
}


void DrawAuxiliaryView::autoPositionNow()
{
    if (Preferences::auxiliaryAutoPlace()) {
        Base::Vector3d newPosition = getAutoPosition();
        setPosition(newPosition.x, newPosition.y);
    }
}


// All the caption stuff is loosely based on DrawViewDetail.  Maybe an opportunity to standardize?
//! returns a modified version of Caption property with substitution tokens inserted
std::string DrawAuxiliaryView::makeCaption() {

    std::string caption = Caption.getValue();
    std::string tokenString = "<SYMBOL> <SCALE> <ROTATION>";

    if (caption.empty()) {
        return tokenString;
    }

    if (caption.find("<SYMBOL>") == std::string::npos &&        //NOLINT
        caption.find("<SCALE>") == std::string::npos  &&        //NOLINT   use method from newer C++ std
        caption.find("<ROTATION>") == std::string::npos) {         //NOLINT
        // neither token exists in the caption.
        return tokenString;
    }

    if (caption.find("<SYMBOL>") != std::string::npos) {        //NOLINT
        // caption already contains token for <SYMBOL>
        return caption;
    }

    return caption;
}


std::string DrawAuxiliaryView::makeDisplayCaption() const
{
    std::string caption = Caption.getValue();
    if (caption.empty()) {
        return {};
    }

    formatDisplaySymbol(caption);
    formatDisplayScale(caption);
    formatDisplayRotation(caption);

    return caption;
}


void DrawAuxiliaryView::formatDisplaySymbol(std::string& caption) const
{
    std::string symbolToken = "<SYMBOL>";
    std::string symbolText = Symbol.getValue();
    size_t symbolTokenPosition = caption.find(symbolToken);
    if (symbolTokenPosition != std::string::npos) {
        std::string prefix = caption.substr(0, symbolTokenPosition);
        std::string postfix = caption.substr(symbolTokenPosition + symbolToken.length(), std::string::npos);
        caption = prefix + symbolText + postfix;
    }
}


void DrawAuxiliaryView::formatDisplayScale(std::string& caption) const
{
    std::string scaleToken = "<SCALE>";
    size_t scaleTokenPosition = caption.find(scaleToken);
    if (scaleTokenPosition == std::string::npos) {
        return;
    }

    std::string prefix = caption.substr(0, scaleTokenPosition);
    size_t postfixStart = scaleTokenPosition + scaleToken.length();
    std::string postfix = caption.substr(postfixStart, std::string::npos);      //NOLINT    easily swapped parameters

    DrawViewPart* baseView = getBaseView();
    double baseScale = baseView->getScale();
    double auxScale = getScale();
    if (baseScale == auxScale) {
        caption = prefix + postfix;
        return;
    }

    std::string scaleText = makeScaleString();
    caption = prefix + scaleText + postfix;
}

void DrawAuxiliaryView::formatDisplayRotation(std::string& caption) const
{
    std::string rotationToken = "<ROTATION>";
    size_t rotationTokenPosition = caption.find(rotationToken);
    if (rotationTokenPosition == std::string::npos) {
        return;
    }

    std::string prefix = caption.substr(0, rotationTokenPosition);
    size_t postfixStart = rotationTokenPosition + rotationToken.length();
    std::string postfix = caption.substr(postfixStart, std::string::npos);      //NOLINT    easily swapped parameters

    double auxCalcRotation = getAlignedRotationDeg();
    double auxSetRotation = Rotation.getValue();
    if (auxCalcRotation == auxSetRotation) {
        caption = prefix + postfix;
        return;
    }

    std::string rotationText = makeRotationString(auxCalcRotation, auxSetRotation);
    caption = prefix + rotationText + postfix;
}


std::string DrawAuxiliaryView::makeScaleString() const
{
    double auxScale = getScale();
    std::pair<int, int> fraction = DrawUtil::nearestFraction(auxScale);
    std::stringstream builder;
    builder << std::fixed << std::setprecision(Base::UnitsApi::getDecimals());
    builder << fraction.first << ":" << fraction.second;
    return builder.str();
}

std::string DrawAuxiliaryView::makeRotationString(double auxCalcRotation, double auxSetRotation) const
{
    std::string acwArc{"↶"};    // u+21B6
    std::string cwArc{"↷"};     // u+21B7
    std::string degree{"°"};    // u+00B0

    double displayValue = auxSetRotation - auxCalcRotation;
    std::string arc = acwArc;
    if (displayValue < 0.0) {
        arc = cwArc;
    }

    std::stringstream builder;
    builder << std::fixed << std::setprecision(Base::UnitsApi::getDecimals());
    builder << arc;
    builder << std::fabs(displayValue) << degree;
    return builder.str();
}

App::DocumentObjectExecReturn* DrawAuxiliaryView::execute()
{
    if (!keepUpdated()) {
        return DrawView::execute();     //NOLINT
    }

    const std::vector<App::DocumentObject*>& objects = BaseReferences.getValues();

    App::DocumentObject* baseObj = objects.front();
    if (!baseObj) {
        return DrawView::execute();      //NOLINT       not direct ancestor
    }

    if (!baseObj->isDerivedFrom<TechDraw::DrawViewPart>()) {
        //this can only happen via scripting?
        return DrawView::execute();      //NOLINT       not direct ancestor
    }

    TopoDS_Shape shape = getShapeFromBase();

    if (shape.IsNull()) {
        return DrawView::execute();         //NOLINT       not direct ancestor
    }

    partExec(shape);

    return DrawView::execute();        //NOLINT       not direct ancestor
}


TopoDS_Shape DrawAuxiliaryView::getShapeFromBase() const
{
    const std::vector<App::DocumentObject*>& objects = BaseReferences.getValues();

    App::DocumentObject* objBase = objects.front();
    auto* dvp = freecad_cast<DrawViewPart*>(objBase);
    if (!dvp) {
        Base::Console().error("{} has no base view\n", Label.getValue());
        return {};
    }

    return dvp->getSourceShape();
}


void DrawAuxiliaryView::setDirections()
{
    gp_Ax2 cs = makeCSFromReferences();
    Direction.setValue(Base::convertTo<Base::Vector3d>(cs.Direction()));
    XDirection.setValue(Base::convertTo<Base::Vector3d>(cs.XDirection()));
}


//! make a projection coordinate system from the referenced base geometry and the projection cs of the base view.  Used
//! result is in conventional coordinates.
gp_Ax2 DrawAuxiliaryView::makeCSFromReferences() const
{
    Base::Vector3d auxDirectionVec3d = calculateAuxDirection();
    Base::Vector3d auxXDirection = calculateAuxXDirection();

    gp_Pnt origin{0, 0, 0};
    auto direction = Base::convertTo<gp_Dir>(auxDirectionVec3d);
    auto xDirection = Base::convertTo<gp_Dir>(auxXDirection);
    return {origin, direction, xDirection};
}

//! calculate projection direction (3d) from reference
Base::Vector3d DrawAuxiliaryView::calculateAuxDirection() const
{
    std::pair<Base::Vector3d, Base::Vector3d> pointsOnBase = getReferencePoints();
    // pointsOnBase are inverted (+Y down)
    // this vector might be reversed
    Base::Vector3d baseReferenceVec2d = DU::invertY(pointsOnBase.second) -
                                        DU::invertY(pointsOnBase.first);
    baseReferenceVec2d.Normalize();

    Base::Vector3d stdZ{0, 0, 1};
    Base::Vector3d baseAuxDirectionVec2d = baseReferenceVec2d.Cross(stdZ);
    baseAuxDirectionVec2d = alignDirection(baseAuxDirectionVec2d);

    auto auxDirectionVec3d = mapPoint(baseAuxDirectionVec2d, getBaseView()->getProjectionCS(), gp_Ax2());

    return auxDirectionVec3d;
}

//! Calculate the 3d XDirection for the auxiliary view from the base view projection CS.
Base::Vector3d DrawAuxiliaryView::calculateAuxXDirection() const
{
    Base::Vector3d baseReferenceVec2d = getBaseReferenceVec2d();

    auto baseReferenceVec3d = mapPoint(baseReferenceVec2d, getBaseView()->getProjectionCS(), gp_Ax2());

    Base::Vector3d auxDirection3d = calculateAuxDirection();    // start with this
    Base::Vector3d auxXDirection3d = baseReferenceVec3d.Cross(auxDirection3d) * -1;
    return auxXDirection3d;
}

//! If the input direction vector would cause the 3d auxiliary view's projection direction to be
//! reversed, returns the reverse of the input.  Otherwise returns the input.
Base::Vector3d DrawAuxiliaryView::alignDirection(Base::Vector3d baseAuxDirectionVec2d) const
{
    std::pair<Base::Vector3d, Base::Vector3d> pointsOnBase = getReferencePoints();
    Base::Vector3d midPointVec = ((pointsOnBase.first + pointsOnBase.second) / 2).Normalize();
    midPointVec = DU::invertY(midPointVec);

    Base::Vector3d result = baseAuxDirectionVec2d;
    if (midPointVec.Dot(baseAuxDirectionVec2d) < 0) {
        // baseAuxDirectionVec2d is pointing "in", so reverse it
        result = baseAuxDirectionVec2d * -1;
    }
    return result;
}

double DrawAuxiliaryView::getBaseReferenceAngle() const
{
    Base::Vector3d baseReferenceVec2d = getBaseReferenceVec2d();
    Base::Vector3d stdX{1,0,0};
    double baseReferenceAngleRadians = baseReferenceVec2d.GetAngle(stdX);   // e [0, pi]
    return baseReferenceAngleRadians;
}


Base::Vector3d DrawAuxiliaryView::getBaseReferenceVec2d() const
{
    std::pair<Base::Vector3d, Base::Vector3d> pointsOnBase = getReferencePoints();
    // pointsOnBase are inverted (+Y down)
    Base::Vector3d baseReferenceVec2d = DU::invertY(pointsOnBase.second) -
                                        DU::invertY(pointsOnBase.first);
    baseReferenceVec2d.Normalize();

    // don't use cross product on these special cases as the result will be null vector later
    Base::Vector3d stdX{1,0,0};
    if (baseReferenceVec2d.IsEqual(stdX, Precision::Confusion())) {
        return stdX;
    }
    if (baseReferenceVec2d.IsEqual(stdX * -1, Precision::Confusion())) {
        return stdX * -1;
    }

    // not at all sure about this next bit
    Base::Vector3d stdZ{0,0,1};
    Base::Vector3d calculatedZ = baseReferenceVec2d.Cross(stdX);
    double parallelCheck = stdZ.Dot(calculatedZ);
    if (parallelCheck <= 0) {
        baseReferenceVec2d = baseReferenceVec2d * -1;
    }

    return baseReferenceVec2d;
}


std::pair<Base::Vector3d, Base::Vector3d>
                            DrawAuxiliaryView::getEdgeEnds(const TopoDS_Edge& edge) const
{
    TopoDS_Vertex tvFirst;
    TopoDS_Vertex tvLast;
    TopExp::Vertices(edge, tvFirst, tvLast);
    gp_Pnt gpFirst = BRep_Tool::Pnt(tvFirst);
    gp_Pnt gpLast = BRep_Tool::Pnt(tvLast);
    std::pair<Base::Vector3d, Base::Vector3d> result;
    result.first = Base::convertTo<Base::Vector3d>(gpFirst);
    result.second = Base::convertTo<Base::Vector3d>(gpLast);
    return result;
}


std::pair<Base::Vector3d, Base::Vector3d> DrawAuxiliaryView::getReferencePoints() const
{
    const std::vector<App::DocumentObject*>& objects = BaseReferences.getValues();
    const std::vector<std::string>& subElements = BaseReferences.getSubValues();

    auto* dvp = freecad_cast<DrawViewPart*>(objects.front());

    if (subElements.size() == 1) {
        // using an edge to calculate directions
        std::string geomType = DU::getGeomTypeFromName(subElements.front());
        if (geomType != "Edge") {
            Base::Console().error("{}: bad geometry type: {}\n", Label.getValue(), geomType.c_str());
            return {Base::Vector3d(), Base::Vector3d()};
        }
        int idx = DrawUtil::getIndexFromName(subElements.front());
        TechDraw::BaseGeomPtr geom = dvp->getGeomByIndex(idx);
        if (!geom) {
            Base::Console().error("{}: geometry for index {} not found\n", Label.getValue(), idx);
            return {Base::Vector3d(), Base::Vector3d()};
        }
        std::pair<Base::Vector3d, Base::Vector3d> ends = getEdgeEnds(geom->getOCCEdge());
        return {ends.first, ends.second};
    }

    if (subElements.size() == 2) {
        // using vertices to calculate directions
        std::string geomType0 = DU::getGeomTypeFromName(subElements.front());
        std::string geomType1 = DU::getGeomTypeFromName(subElements.back());
        if (geomType0 != "Vertex" ||
            geomType1 != "Vertex") {
            Base::Console().error("{}: bad geometry types: {} or {}\n", Label.getValue(), geomType0.c_str(), geomType1.c_str());
            return {Base::Vector3d(), Base::Vector3d()};
        }
        int idx0 = DrawUtil::getIndexFromName(subElements.front());
        int idx1 = DrawUtil::getIndexFromName(subElements.back());
        TechDraw::VertexPtr vert0 = dvp->getProjVertexByIndex(idx0);
        if (!vert0) {
            Base::Console().error("{}: vertex for index {} not found\n", Label.getValue(), idx0);
            return {Base::Vector3d(), Base::Vector3d()};
        }
        TechDraw::VertexPtr vert1 = dvp->getProjVertexByIndex(idx1);
        if (!vert1) {
            Base::Console().error("{}: vertex for index {} not found\n", Label.getValue(), idx1);
            return {Base::Vector3d(), Base::Vector3d()};
        }
        return {vert0->point(), vert1->point()};
    }

    Base::Console().error("{} has wrong number of references\n", Label.getValue());
    return {Base::Vector3d(), Base::Vector3d()};
}


Base::Vector3d DrawAuxiliaryView::mapPoint(const Base::Vector3d& inPoint, const gp_Ax2& fromCS, const gp_Ax2& toCS) const
{
    auto gPoint = Base::convertTo<gp_Pnt>(inPoint);
    gp_Trsf xUnproject;
    xUnproject.SetTransformation(fromCS, toCS);
    gp_Pnt gMapped = gPoint.Transformed(xUnproject);

    auto mapped = Base::convertTo< Base::Vector3d>(gMapped);
    return mapped;
}


DrawViewPart* DrawAuxiliaryView::getBaseView() const
{
    const std::vector<App::DocumentObject*>& objects = BaseReferences.getValues();

    App::DocumentObject* baseObj = objects.front();
    if (!baseObj) {
        throw Base::RuntimeError("Auxiliary view has no base view\n");
    }

    if (!baseObj->isDerivedFrom<TechDraw::DrawViewPart>()) {
        throw Base::RuntimeError("Auxiliary view wrong base type\n");
    }

    auto* dvp = static_cast<DrawViewPart*>(baseObj);
    return dvp;
}


//! The auxiliary view should be rotated so the corresponding edges in the base view and
//! auxiliary view are parallel.  This alignment may be modified by the user after creation.
void DrawAuxiliaryView::setAlignedRotation()
{
    Rotation.setValue(getAlignedRotationDeg());
}

//! Calculates the rotation angle required to make the reference edge in the auxiliary view parallel to the reference
//! edge in the base view.
double DrawAuxiliaryView::getAlignedRotationDeg() const
{
    double referenceAngleRadians = getBaseReferenceAngle();
    constexpr double RightAngleDegrees{90.0};
    referenceAngleRadians = Base::toRadians(RightAngleDegrees) - referenceAngleRadians;
    return Base::toDegrees(referenceAngleRadians);
}

//! returns position of arrowhead and direction of tail for ISO and direction of arrows for ANSI
std::pair<Base::Vector3d, Base::Vector3d> DrawAuxiliaryView::getArrowGeometry() const
{
    std::pair<Base::Vector3d, Base::Vector3d> pointsOnBase = getReferencePoints();
    // pointsOnBase are inverted (+Y down)
    Base::Vector3d baseReferenceMidPointQt = (pointsOnBase.first + pointsOnBase.second) / 2;  // Qt points
    // baseReferenceMidPointQt is inverted

    // arrow points opposite to projection direction
    auto baseArrowDirection3d = calculateAuxDirection();
    constexpr bool InvertWhileProjecting{true};
    Base::Vector3d baseArrowDirectionQt = getBaseView()->projectPoint(baseArrowDirection3d, InvertWhileProjecting);

    constexpr double ArrowGap{1.0};     // mm
    Base::Vector3d baseArrowheadPointQt =
                baseReferenceMidPointQt + baseArrowDirectionQt * ArrowGap;  // move arrow tip away from reference

    return {baseArrowheadPointQt, baseArrowDirectionQt};
}

//! returns a position aligned with the base view along the direction of the aux view.
Base::Vector3d DrawAuxiliaryView::getAutoPosition() const
{
    Base::Vector3d basePositionOnPage = effectiveBasePositionOnPage();

    std::pair<Base::Vector3d, Base::Vector3d> arrowGeometry = getArrowGeometry();

    Base::Vector3d separationVector = DU::invertY(arrowGeometry.second);
    double standardViewDirection = isISOProjection() ? -1 : 1;
    separationVector = separationVector * standardViewDirection;

    constexpr bool DoNotUnscale{false};
    double baseSizeAlongArrowDir = getBaseView()->
                        getSizeAlongVector(separationVector, DoNotUnscale) / 2;
    baseSizeAlongArrowDir *= getBaseView()->getScale();

    // getSizeAlongVector depends on the view's geometry.  if we have not finished building
    // geometry, we won't know the size of the view and use a substitute.
    // bbox might not be available.
    double auxSizeAlongArrowDir = baseSizeAlongArrowDir;
    if (hasGeometry()) {
        auxSizeAlongArrowDir = getSizeAlongVector(separationVector, DoNotUnscale) / 2;
    }

    auxSizeAlongArrowDir *= getScale();

    double MinimumViewSpacingmm = Preferences::auxiliaryViewSeparationMM();
    double totalSeparation = baseSizeAlongArrowDir + MinimumViewSpacingmm + auxSizeAlongArrowDir;

    Base::Vector3d auxPosition = basePositionOnPage + separationVector * totalSeparation;

    // we could refine this position by aligning the projected reference points in the two views.
    return auxPosition;
}


Base::Vector3d DrawAuxiliaryView::getSymbolPositionISO(const QRectF& textBox) const
{
    std::pair<Base::Vector3d, Base::Vector3d> geometry = getArrowGeometry();
    Base::Vector3d arrowStartPoint = geometry.first;
    Base::Vector3d arrowTailDirection = geometry.second;
    double tailLength = Preferences::auxiliaryTailLengthMM() + Preferences::auxiliaryWhiteSpaceMM();
    double toCenterTextBox = centerDistanceAlongVector(arrowTailDirection, textBox);
    Base::Vector3d symbolPosition = arrowStartPoint +
                                    arrowTailDirection * (tailLength + toCenterTextBox);

    return symbolPosition;
}

std::pair<Base::Vector3d, Base::Vector3d> DrawAuxiliaryView::getSymbolPositionsANSI(const QRectF& textBox) const
{
    std::vector<Base::Vector3d> linePoints2d = linePointsANSI();

    std::pair<Base::Vector3d, Base::Vector3d> geometry = getArrowGeometry();
    Base::Vector3d arrowheadDirection = geometry.second;

    double toCenterTextBox = centerDistanceAlongVector(arrowheadDirection, textBox);
    double symbolOffsetDistance = toCenterTextBox + Preferences::auxiliaryWhiteSpaceMM();
    Base::Vector3d symbolPosition_1 = linePoints2d.front() + arrowheadDirection * symbolOffsetDistance;
    Base::Vector3d symbolPosition_2 = linePoints2d.back() + arrowheadDirection * symbolOffsetDistance;
    return {symbolPosition_1, symbolPosition_2};
}


//! returns the points for drawing an ANSI style auxiliary view line.  These points need to be
//! shifted away from the reference line to allow room for the symbol and whitespace.
std::vector<Base::Vector3d> DrawAuxiliaryView::linePointsANSI() const
{
    std::vector<Base::Vector3d> result;
    std::pair<Base::Vector3d, Base::Vector3d> referenceEnds = getReferencePoints();

    std::pair<Base::Vector3d, Base::Vector3d> arrowGeometry = getArrowGeometry();
    Base::Vector3d baseExtensionLineDirection = arrowGeometry.second;

    constexpr double whitespaceReferencemm{5.0};    // space between reference edge and line
    double tailLength = Preferences::auxiliaryTailLengthMM();

    Base::Vector3d startPoint = referenceEnds.first +
                                baseExtensionLineDirection * tailLength +
                                baseExtensionLineDirection * whitespaceReferencemm;
    result.push_back(startPoint);

    result.push_back(referenceEnds.first + baseExtensionLineDirection * whitespaceReferencemm);
    result.push_back(referenceEnds.second + baseExtensionLineDirection * whitespaceReferencemm);

    Base::Vector3d endPoint = referenceEnds.second +
                              baseExtensionLineDirection * tailLength +
                              baseExtensionLineDirection * whitespaceReferencemm;
    result.push_back(endPoint);

    return result;
}

double DrawAuxiliaryView::centerDistanceAlongVector(Base::Vector3d inVector, const QRectF& textBox) const
{
    double specialDistance{0};
    if (centerDistanceSpecialCases(inVector, textBox, specialDistance)) {
        return specialDistance;
    }

    double boxEntryAngle = atan2(inVector.y, inVector.x);
    Base::Vector3d stdX{1, 0, 0};

    double delta = (textBox.width() / 2) / sin(boxEntryAngle);
    delta = std::fabs(delta);
    return delta;
}

//! minor fiddling of distance when the regular approach breaks down.  Up and down are reversed.
bool DrawAuxiliaryView::centerDistanceSpecialCases(Base::Vector3d inVector, const QRectF& textBox, double& distance) const
{
    Base::Vector3d stdX{1, 0, 0};
    Base::Vector3d stdY{0, 1, 0};
    double dotX = inVector.Dot(stdX);
    double dotY = inVector.Dot(stdY);

    double padAmount = Preferences::auxiliaryWhiteSpaceMM();

    if (DU::fpCompare(std::fabs(dotX), 1.0, Precision::Confusion())) {
        // special case for arrow pointing left / right.
        distance = (textBox.width() / 2) + padAmount;
        return true;
    }

    if (DU::fpCompare(dotY, 1.0, Precision::Confusion())) {
        // special case for arrow up
        distance = (textBox.height() / 2) + (padAmount * 2);
        return true;
    }

    if (DU::fpCompare(dotY, -1.0, Precision::Confusion())) {
        // special case for arrow down.
        distance = textBox.height() / 2;
        return true;
    }

    return false;   // not special :(
}


//! get DrawAuxiliaryView or Page projection convention as appropriate.  Used in positioning aux view
//! vs base.
ViewProjectionConvention DrawAuxiliaryView::effectiveProjectionConvention() const
{
    auto conv = static_cast<ViewProjectionConvention>(ProjectionType.getValue());
    if (conv == ViewProjectionConvention::Page) {
        DrawPage* ourPage = findParentPage();
        if (!ourPage) {
           // we are not on a page, convention doesn't matter.
           return ViewProjectionConvention::FirstAngle;
        }
        auto pageConv = static_cast<ViewProjectionConvention>(ourPage->ProjectionType.getValue());
        return pageConv;
    }
    return conv;
}


Base::Vector3d DrawAuxiliaryView::effectiveBasePositionOnPage() const
{
    DrawViewPart* dvpBase = getBaseView();
    Base::Vector3d dvpBasePosition = dvpBase->getPosition();
    Base::Vector3d parentPosition{0, 0, 0};
     if (DrawView::isProjGroupItem(dvpBase)) {
        DrawView* baseParent = dvpBase->claimParent();
        if (!baseParent) {
            // something is broken.  we have a member of a group, but no group.
            throw Base::RuntimeError("Group member has no group");
        }
        parentPosition = baseParent->getPosition();
    }
    Base::Vector3d effectivePosition = dvpBasePosition + parentPosition;
    return effectivePosition;
}

PyObject *DrawAuxiliaryView::getPyObject()
{
    if (PythonObject.is(Py::_None())) {
        // ref counter is set to 1
        PythonObject = Py::Object(new DrawAuxiliaryViewPy(this),true);
    }
    return Py::new_reference_to(PythonObject);
}

// Python Drawing feature ---------------------------------------------------------

namespace App
{
/// @cond DOXERR
PROPERTY_SOURCE_TEMPLATE(TechDraw::DrawAuxiliaryViewPython, TechDraw::DrawAuxiliaryView)  //NOLINT
template<> const char* TechDraw::DrawAuxiliaryViewPython::getViewProviderName() const
{
    return "TechDrawGui::ViewProviderAuxiliaryView";
}

template<>
PyObject* TechDraw::DrawAuxiliaryViewPython::getPyObject()
{
    if (PythonObject.is(Py::_None())) {
        // ref counter is set to 1
        PythonObject = Py::Object(new TechDraw::DrawAuxiliaryViewPy(this),true);
    }
    return Py::new_reference_to(PythonObject);
}

/// @endcond

// explicit template instantiation
template class TechDrawExport FeaturePythonT<TechDraw::DrawAuxiliaryView>;

}// namespace App

