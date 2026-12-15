// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 Caio Venâncio <caio.venancio784@gmail.com>          *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

#include <BRepAdaptor_Curve.hxx>
#include <BRepTools.hxx>
#include <BRepBndLib.hxx>
#include <Geom_Plane.hxx>
#include <GeomAPI_IntCS.hxx>
#include <TopoDS.hxx>
#include <BRepBuilderAPI_MakeWire.hxx>
#include <BRepBuilderAPI_MakeEdge.hxx>
#include <BRepBuilderAPI_MakeFace.hxx>
#include <BRepBuilderAPI_MakeVertex.hxx>
#include <BRepBuilderAPI_Transform.hxx>
#include <BRepTools_WireExplorer.hxx>
#include <GC_MakeArcOfCircle.hxx>
#include <BRepBuilderAPI_MakeSolid.hxx>
#include <BRepClass3d_SolidClassifier.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepPrimAPI_MakeCone.hxx>
#include <IntCurvesFace_ShapeIntersector.hxx>
#include <GeomAPI_ExtremaCurveCurve.hxx>

#include <App/Datums.h>
#include <Mod/Part/App/FCBRepAlgoAPI_Common.h>
#include <Mod/Part/App/FCBRepAlgoAPI_Cut.h>
#include <Mod/Part/App/TopoShapeOpCode.h>
#include <Mod/Part/App/FaceMakerCheese.h>
#include <Mod/Part/App/Tools.h>
#include <Base/Tools.h>

#include "ThreadUtils.h"
#include "DatumLine.h"
#include "DatumPlane.h"
#include "DatumPoint.h"
#include "Feature.h"

using namespace PartDesign;

const char* ThreadUtils::ThreadClass_None_Enums[] = {"None", nullptr};

const char* ThreadUtils::ThreadDirectionEnums[] = {"Right", "Left", nullptr};

const char* ThreadUtils::DepthTypeEnums[]
    = {"Dimension", "ThroughAll", "UpToGeometry", "UpToFirst", nullptr};

Part::TopoShape ThreadUtils::prepareThreadProfile(
    const ThreadParameters& params,
    double majorRadius,
    const gp_Ax2& axis
) const
{
    const ThreadDefinition& definition = *params.threadInfo.definition;
    const double pitch = params.threadInfo.pitch;
    if (pitch <= Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread pitch must be greater than zero")
        );
    }

    const ThreadDefinition::Profile* profile
        = ThreadManager::selectThreadProfile(definition, params.isInternal, params.isTruncated);

    if (!profile) {
        const gp_Vec xDir(axis.XDirection());
        const gp_Vec zDir(axis.Direction());
        if (useExtendedWhitworthRoot && ThreadManager::isWhitworthThread(definition.id)) {
            return makeWhitworthProfile(majorRadius, pitch, xDir, zDir);
        }
        return makeLegacyProfile(definition.id, majorRadius, pitch, xDir, zDir);
    }

    gp_Dir radialDirection(axis.XDirection());
    gp_Dir axialDirection(axis.Direction());
    gp_Dir normalDirection(radialDirection.Crossed(axialDirection));

    gp_Trsf transform;
    transform.SetValues(
        pitch * radialDirection.X(),
        pitch * axialDirection.X(),
        pitch * normalDirection.X(),
        majorRadius * radialDirection.X(),
        pitch * radialDirection.Y(),
        pitch * axialDirection.Y(),
        pitch * normalDirection.Y(),
        majorRadius * radialDirection.Y(),
        pitch * radialDirection.Z(),
        pitch * axialDirection.Z(),
        pitch * normalDirection.Z(),
        majorRadius * radialDirection.Z()
    );

    Part::TopoShape transformed;
    transformed.makeElementTransform(profile->wire, transform, nullptr, Part::CopyType::copy);
    if (transformed.isNull() || transformed.shapeType() != TopAbs_WIRE || !transformed.isValid()
        || !transformed.isClosed()) {
        throw Base::CADKernelError(
            QT_TRANSLATE_NOOP("Exception", "Thread profile transformation failed")
        );
    }

    return transformed;
}

static gp_Pnt toPnt(const gp_Vec& dir)
{
    return {dir.X(), dir.Y(), dir.Z()};
}

void ThreadUtils::rotateToNormal(
    const gp_Dir& helixAxis,
    const gp_Dir& normalAxis,
    TopoDS_Shape& helixShape
) const
{
    if (helixAxis.IsEqual(normalAxis, Precision::Angular())) {
        return;
    }

    double angle = std::acos(helixAxis * normalAxis);
    gp_Dir rotAxis;
    if (helixAxis.IsOpposite(normalAxis, Precision::Angular())) {
        gp_XYZ xyz(helixAxis.XYZ());
        if (std::fabs(xyz.X()) <= std::fabs(xyz.Y()) && std::fabs(xyz.X()) <= std::fabs(xyz.Z())) {
            xyz.SetX(1.0);
        }
        else if (std::fabs(xyz.Y()) <= std::fabs(xyz.X()) && std::fabs(xyz.Y()) <= std::fabs(xyz.Z())) {
            xyz.SetY(1.0);
        }
        else {
            xyz.SetZ(1.0);
        }
        rotAxis = helixAxis.Crossed(gp_Dir(xyz));
    }
    else {
        rotAxis = helixAxis.Crossed(normalAxis);
    }

    gp_Pnt origin(0.0, 0.0, 0.0);
    gp_Trsf mov = helixShape.Location().Transformation();
    mov.SetRotation(gp_Ax1(origin, rotAxis), angle);
    TopLoc_Location loc2(mov);
    helixShape.Move(loc2);
}

Part::TopoShape ThreadUtils::makeLegacyProfile(
    const std::string& threadType,
    double majorRadius,
    double pitch,
    const gp_Vec& xDir,
    const gp_Vec& zDir
) const
{
    constexpr double marginZ = 0.001;
    BRepBuilderAPI_MakeWire wireBuilder;

    if (ThreadManager::isWhitworthThread(threadType)) {
        double height = ThreadManager::whitworthTriangleHeightFactor * pitch;
        double radius = ThreadManager::whitworthArcRadiusFactor * pitch;
        double marginX = std::tan(Base::toRadians(62.5)) * marginZ;
        double crestArcX = majorRadius - radius * ThreadManager::whitworthTangentOffsetFactor;

        gp_Pnt p1 = toPnt((majorRadius - 5.0 * height / 6.0 + marginX) * xDir + marginZ * zDir);
        gp_Pnt p2 = toPnt(crestArcX * xDir + 3.0 * pitch / 8.0 * zDir);
        gp_Pnt crest = toPnt(majorRadius * xDir + pitch / 2.0 * zDir);
        gp_Pnt p3 = toPnt(crestArcX * xDir + 5.0 * pitch / 8.0 * zDir);
        gp_Pnt p4 = toPnt(
            (majorRadius - 5.0 * height / 6.0 + marginX) * xDir + (pitch - marginZ) * zDir
        );

        wireBuilder.Add(BRepBuilderAPI_MakeEdge(p1, p2).Edge());
        Handle(Geom_TrimmedCurve) crestArc = GC_MakeArcOfCircle(p2, crest, p3).Value();
        wireBuilder.Add(BRepBuilderAPI_MakeEdge(crestArc).Edge());
        wireBuilder.Add(BRepBuilderAPI_MakeEdge(p3, p4).Edge());
        wireBuilder.Add(BRepBuilderAPI_MakeEdge(p4, p1).Edge());
    }
    else {
        double height = std::sqrt(3.0) / 2.0 * pitch;
        double profileDepth = 7.0 * height / 8.0;
        double marginX = std::tan(Base::toRadians(60.0)) * marginZ;

        gp_Pnt p1 = toPnt((majorRadius - profileDepth + marginX) * xDir + marginZ * zDir);
        gp_Pnt p2 = toPnt(majorRadius * xDir + 7.0 * pitch / 16.0 * zDir);
        gp_Pnt p3 = toPnt(majorRadius * xDir + 9.0 * pitch / 16.0 * zDir);
        gp_Pnt p4 = toPnt((majorRadius - profileDepth + marginX) * xDir + (pitch - marginZ) * zDir);

        wireBuilder.Add(BRepBuilderAPI_MakeEdge(p1, p2).Edge());
        if (threadType == "ISOTyre") {
            gp_Pnt crest = toPnt((majorRadius + pitch / 32.0) * xDir + pitch / 2.0 * zDir);
            Handle(Geom_TrimmedCurve) crestArc = GC_MakeArcOfCircle(p2, crest, p3).Value();
            wireBuilder.Add(BRepBuilderAPI_MakeEdge(crestArc).Edge());
        }
        else {
            wireBuilder.Add(BRepBuilderAPI_MakeEdge(p2, p3).Edge());
        }
        wireBuilder.Add(BRepBuilderAPI_MakeEdge(p3, p4).Edge());
        wireBuilder.Add(BRepBuilderAPI_MakeEdge(p4, p1).Edge());
    }

    wireBuilder.Build();
    if (!wireBuilder.IsDone()) {
        throw Base::CADKernelError(
            QT_TRANSLATE_NOOP("Exception", "Legacy thread profile could not be built")
        );
    }

    Part::TopoShape profile(wireBuilder.Wire());
    if (!profile.isValid() || !profile.isClosed()) {
        throw Base::CADKernelError(QT_TRANSLATE_NOOP("Exception", "Legacy thread profile is invalid"));
    }
    return profile;
}

Part::TopoShape ThreadUtils::makeWhitworthProfile(
    double majorRadius,
    double pitch,
    const gp_Vec& xDir,
    const gp_Vec& zDir
) const
{
    // marginZ overlap fuses adjacent turns.
    constexpr double marginZ = 0.001;

    const double height = ThreadManager::whitworthTriangleHeightFactor * pitch;
    const double arcRadius = ThreadManager::whitworthArcRadiusFactor * pitch;

    double sharpRootRadius = majorRadius - 5.0 * height / 6.0;
    const double finishedRootRadius = majorRadius - 2.0 * height / 3.0;
    double crestTangentRadius = majorRadius - arcRadius * ThreadManager::whitworthTangentOffsetFactor;
    double rootTangentRadius = finishedRootRadius
        + arcRadius * ThreadManager::whitworthTangentOffsetFactor;
    const double rootCircleCenterRadius = finishedRootRadius + arcRadius;
    double hiddenTailRadius = sharpRootRadius + std::tan(Base::toRadians(62.5)) * marginZ;

    if (hiddenTailRadius >= finishedRootRadius - Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Whitworth thread profile has no room for root overlap")
        );
    }

    const auto profilePoint = [&xDir, &zDir](double radius, double axial) {
        return toPnt(radius * xDir + axial * zDir);
    };

    double rootTangentAngle = std::atan2(pitch / 8.0, rootTangentRadius - rootCircleCenterRadius);
    double lowerRootMidAngle = (std::numbers::pi + rootTangentAngle) / 2.0;
    double upperRootMidAngle = -lowerRootMidAngle;

    gp_Pnt rootStart = profilePoint(finishedRootRadius, 0.0);
    gp_Pnt lowerRootMid = profilePoint(
        rootCircleCenterRadius + arcRadius * std::cos(lowerRootMidAngle),
        arcRadius * std::sin(lowerRootMidAngle)
    );
    gp_Pnt lowerRootTangent = profilePoint(rootTangentRadius, pitch / 8.0);
    gp_Pnt lowerCrestTangent = profilePoint(crestTangentRadius, 3.0 * pitch / 8.0);
    gp_Pnt crest = profilePoint(majorRadius, pitch / 2.0);
    gp_Pnt upperCrestTangent = profilePoint(crestTangentRadius, 5.0 * pitch / 8.0);
    gp_Pnt upperRootTangent = profilePoint(rootTangentRadius, 7.0 * pitch / 8.0);
    gp_Pnt upperRootMid = profilePoint(
        rootCircleCenterRadius + arcRadius * std::cos(upperRootMidAngle),
        pitch + arcRadius * std::sin(upperRootMidAngle)
    );
    gp_Pnt rootEnd = profilePoint(finishedRootRadius, pitch);
    gp_Pnt hiddenTailEnd = profilePoint(hiddenTailRadius, pitch);
    gp_Pnt hiddenTailStart = profilePoint(hiddenTailRadius, 0.0);

    BRepBuilderAPI_MakeWire wireBuilder;
    Handle(Geom_TrimmedCurve)
        lowerRootArc = GC_MakeArcOfCircle(rootStart, lowerRootMid, lowerRootTangent).Value();
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(lowerRootArc).Edge());
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(lowerRootTangent, lowerCrestTangent).Edge());

    Handle(Geom_TrimmedCurve)
        crestArc = GC_MakeArcOfCircle(lowerCrestTangent, crest, upperCrestTangent).Value();
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(crestArc).Edge());
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(upperCrestTangent, upperRootTangent).Edge());

    Handle(Geom_TrimmedCurve)
        upperRootArc = GC_MakeArcOfCircle(upperRootTangent, upperRootMid, rootEnd).Value();
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(upperRootArc).Edge());

    wireBuilder.Add(BRepBuilderAPI_MakeEdge(rootEnd, hiddenTailEnd).Edge());
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(hiddenTailEnd, hiddenTailStart).Edge());
    wireBuilder.Add(BRepBuilderAPI_MakeEdge(hiddenTailStart, rootStart).Edge());
    wireBuilder.Build();

    if (!wireBuilder.IsDone()) {
        throw Base::CADKernelError(
            QT_TRANSLATE_NOOP("Exception", "Extended Whitworth thread profile could not be built")
        );
    }

    Part::TopoShape profile(wireBuilder.Wire());
    if (!profile.isValid() || !profile.isClosed()) {
        throw Base::CADKernelError(
            QT_TRANSLATE_NOOP("Exception", "Extended Whitworth thread profile is invalid")
        );
    }

    return profile;
}

static std::vector<double> findProfileIntersections(
    const TopoDS_Wire& normalizedProfile,
    double xAtYZero,
    double slope,
    double normalizedTolerance
)
{
    if (!std::isfinite(xAtYZero) || !std::isfinite(slope)) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread support line contains invalid values")
        );
    }

    gp_Pln supportPlane(gp_Pnt(xAtYZero, 0.0, 0.0), gp_Dir(1.0, -slope, 0.0));
    Handle(Geom_Plane) supportSurface = new Geom_Plane(supportPlane);
    std::vector<double> phases;

    for (BRepTools_WireExplorer explorer(normalizedProfile); explorer.More(); explorer.Next()) {
        Standard_Real firstParameter;
        Standard_Real lastParameter;
        Handle(Geom_Curve)
            curve = BRep_Tool::Curve(explorer.Current(), firstParameter, lastParameter);
        if (curve.IsNull()) {
            continue;
        }

        Handle(Geom_TrimmedCurve)
            trimmedCurve = new Geom_TrimmedCurve(curve, firstParameter, lastParameter);
        GeomAPI_IntCS intersections(trimmedCurve, supportSurface);
        if (!intersections.IsDone()) {
            throw Base::CADKernelError(
                QT_TRANSLATE_NOOP("Exception", "Thread profile/support intersection failed")
            );
        }
        if (intersections.NbSegments() > 0) {
            throw Base::ValueError(
                QT_TRANSLATE_NOOP("Exception", "Thread profile is coincident with the support surface")
            );
        }

        for (Standard_Integer pointIndex = 1; pointIndex <= intersections.NbPoints(); ++pointIndex) {
            gp_Pnt point = intersections.Point(pointIndex);
            if (std::abs(point.Z()) <= normalizedTolerance && point.Y() >= -normalizedTolerance
                && point.Y() <= 1.0 + normalizedTolerance) {
                phases.push_back(std::clamp(point.Y(), 0.0, 1.0));
            }
        }
    }

    std::sort(phases.begin(), phases.end());
    phases.erase(
        std::unique(
            phases.begin(),
            phases.end(),
            [normalizedTolerance](double lhs, double rhs) {
                return std::abs(lhs - rhs) <= normalizedTolerance;
            }
        ),
        phases.end()
    );
    return phases;
}

void ThreadUtils::calculateThreadEndTrims(
    const TopoDS_Wire& normalizedProfile,
    double pitch,
    double nearXAtYZero,
    double nearSlope,
    double farXAtYZero,
    double farSlope,
    double& nearEnd,
    double& farEnd
)
{
    constexpr double halfPeriod = 0.5;

    if (pitch <= Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread pitch must be greater than zero")
        );
    }
    if (normalizedProfile.IsNull()) {
        throw Base::ValueError(QT_TRANSLATE_NOOP("Exception", "Thread profile must not be null"));
    }

    Part::TopoShape profile(normalizedProfile);
    if (!profile.isValid() || !profile.isClosed()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread profile must be a valid closed wire")
        );
    }

    Base::BoundBox3d bounds = profile.getBoundBox();
    const double normalizedTolerance
        = std::max(ThreadManager::threadDefinitionTolerance, Precision::Confusion() / pitch);
    if (std::abs(bounds.MinZ) > normalizedTolerance || std::abs(bounds.MaxZ) > normalizedTolerance
        || bounds.MinY < -normalizedTolerance || bounds.MaxY > 1.0 + normalizedTolerance) {
        throw Base::ValueError(QT_TRANSLATE_NOOP(
            "Exception",
            "Thread profile must be normalized in the XY plane with Y in the range 0..1"
        ));
    }

    std::vector<double> nearIntersections
        = findProfileIntersections(normalizedProfile, nearXAtYZero, nearSlope, normalizedTolerance);
    std::vector<double> farIntersections
        = findProfileIntersections(normalizedProfile, farXAtYZero, farSlope, normalizedTolerance);

    auto nearIt = std::find_if(
        nearIntersections.begin(),
        nearIntersections.end(),
        [normalizedTolerance](double phase) {
            return phase > normalizedTolerance && phase < halfPeriod;
        }
    );
    auto farIt = std::find_if(
        farIntersections.rbegin(),
        farIntersections.rend(),
        [normalizedTolerance](double phase) {
            return phase < 1.0 - normalizedTolerance && phase > halfPeriod;
        }
    );
    if (nearIt == nearIntersections.end() || farIt == farIntersections.rend()) {
        throw Base::ValueError(QT_TRANSLATE_NOOP(
            "Exception",
            "Thread profile does not cross the support surface at both ends"
        ));
    }

    nearEnd = *nearIt * pitch;
    farEnd = (1.0 - *farIt) * pitch;
}

static void validateThreadRadii(double firstRadius, double lastRadius)
{
    if (!std::isfinite(firstRadius) || !std::isfinite(lastRadius)
        || std::min(firstRadius, lastRadius) <= Precision::Confusion()) {
        throw Base::ValueError(QT_TRANSLATE_NOOP(
            "Exception",
            "Thread error: Thread geometry reaches the cone apex or contains an invalid radius"
        ));
    }
}

void ThreadUtils::getThreadEndTrims(
    ThreadParameters& params,
    double supportDiameter,
    bool isReferenceAtStart
) const
{
    const auto& threadInfo = params.threadInfo;
    if (!threadInfo.definition) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: No thread definition selected")
        );
    }
    const ThreadDefinition& definition = *threadInfo.definition;

    const ThreadDefinition::Profile* selectedProfile
        = ThreadManager::selectThreadProfile(definition, params.isInternal, params.isTruncated);

    if (!std::isfinite(supportDiameter) || !std::isfinite(params.usefulLength)
        || !std::isfinite(params.faceSlope) || supportDiameter <= Precision::Confusion()
        || params.usefulLength <= Precision::Confusion()) {
        throw Base::ValueError(QT_TRANSLATE_NOOP(
            "Exception",
            "Thread support diameter and useful length must be greater than zero"
        ));
    }

    Part::TopoShape normalizedProfile;
    if (selectedProfile) {
        normalizedProfile = selectedProfile->wire;
    }
    else {
        constexpr double referenceMajorRadius = 0.0;
        gp_Ax2 referenceAxis(gp_Pnt(0.0, 0.0, 0.0), gp_Dir(0.0, 1.0, 0.0), gp_Dir(1.0, 0.0, 0.0));
        Part::TopoShape unscaledProfile
            = prepareThreadProfile(params, referenceMajorRadius, referenceAxis);

        gp_Trsf normalization;
        normalization.SetScale(gp_Pnt(0.0, 0.0, 0.0), 1.0 / threadInfo.pitch);
        normalizedProfile
            .makeElementTransform(unscaledProfile, normalization, nullptr, Part::CopyType::copy);
    }

    const double majorRadius = threadInfo.majorDiameter / 2.0
        + (params.isInternal ? params.clearance : -params.clearance);
    const double supportRadius = supportDiameter / 2.0;
    const double taperSlope = -params.faceSlope;
    double farMajorRadius = majorRadius
        - (isReferenceAtStart ? params.usefulLength * taperSlope : 0.0);
    double nearMajorRadius = farMajorRadius + params.usefulLength * taperSlope;
    double farSupportRadius = supportRadius + params.usefulLength * params.faceSlope;
    validateThreadRadii(nearMajorRadius, farMajorRadius);
    validateThreadRadii(supportRadius, farSupportRadius);
    double farSupportOffset = (farSupportRadius - farMajorRadius) / threadInfo.pitch;
    double nearSupportOffset = (supportRadius - nearMajorRadius) / threadInfo.pitch;

    calculateThreadEndTrims(
        TopoDS::Wire(normalizedProfile.getShape()),
        threadInfo.pitch,
        nearSupportOffset,
        -taperSlope,
        farSupportOffset,
        -taperSlope,
        params.nearTrim,
        params.farTrim
    );
}

TopoDS_Shape ThreadUtils::makeThread(
    const gp_Ax2& axis,
    double length,
    int leftHanded,
    const ThreadParameters& params
)
{
    const auto& threadInfo = params.threadInfo;
    if (!threadInfo.definition) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: No thread definition selected")
        );
    }

    // https://en.wikipedia.org/wiki/File:ISO_and_UTS_Thread_Dimensions.svg
    double majorRadius = threadInfo.majorDiameter / 2.0;
    const double pitch = threadInfo.pitch;
    if (pitch <= Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread pitch must be greater than zero")
        );
    }

    const gp_Vec xDir(axis.XDirection());
    const gp_Vec zDir(axis.Direction());
    const double taperSlope = -params.faceSlope;
    double profileRadius = params.isInternal ? (majorRadius + params.clearance)
                                             : (majorRadius - params.clearance);

    if (!std::isfinite(params.farTrim) || params.farTrim < 0.0) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread far-end trim must not be negative")
        );
    }
    if (!std::isfinite(length) || length <= Precision::Confusion()
        || !std::isfinite(params.usefulLength) || params.usefulLength < 0.0
        || params.usefulLength + params.farTrim > length + Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: Invalid generated or useful thread length")
        );
    }
    if (params.usefulLength > 0.0) {
        double nominalDepth = params.usefulLength + pitch;
        validateThreadRadii(majorRadius, majorRadius - nominalDepth * taperSlope);
        validateThreadRadii(profileRadius, profileRadius - nominalDepth * taperSlope);
    }
    double radialExtension = (params.usefulLength + params.farTrim) * taperSlope;
    majorRadius -= radialExtension;
    profileRadius -= radialExtension;
    validateThreadRadii(majorRadius, majorRadius + length * taperSlope);
    validateThreadRadii(profileRadius, profileRadius + length * taperSlope);

    Part::TopoShape threadProfile = prepareThreadProfile(params, profileRadius, axis);
    TopoDS_Wire threadWire = TopoDS::Wire(threadProfile.getShape());

    gp_Trsf profileToLocal;
    profileToLocal.SetTransformation(gp_Ax3(gp_Pnt(0.0, 0.0, 0.0), gp_Dir(zDir), gp_Dir(xDir)));
    TopoDS_Shape localProfile = BRepBuilderAPI_Transform(threadWire, profileToLocal, true).Shape();
    Bnd_Box profileBounds;
    BRepBndLib::Add(localProfile, profileBounds);
    double minX = profileBounds.CornerMin().X();
    validateThreadRadii(minX, minX + length * taperSlope);

    double threadDepth = length;
    double helixLength = threadDepth;
    double helixAngle = Base::toDegrees(std::atan(taperSlope));

    TopoDS_Shape helix
        = TopoShape().makeLongHelix(pitch, helixLength, majorRadius, helixAngle, leftHanded);

    gp_Pnt origin(0.0, 0.0, 0.0);
    gp_Dir helixAxis(0.0, 0.0, 1.0);
    gp_Dir rotationAxis(1.0, 0.0, 0.0);

    gp_Trsf mov;
    mov.SetRotation(gp_Ax1(origin, rotationAxis), std::numbers::pi);
    TopLoc_Location loc1(mov);
    helix.Move(loc1);

    rotateToNormal(helixAxis, zDir, helix);

    BRepOffsetAPI_MakePipeShell pipeShellBuilder(TopoDS::Wire(helix));
    pipeShellBuilder.SetTolerance(Precision::Confusion());
    pipeShellBuilder.SetTransitionMode(BRepBuilderAPI_Transformed);
    pipeShellBuilder.SetMode(true);
    pipeShellBuilder.Add(threadWire);
    if (!pipeShellBuilder.IsReady()) {
        throw Base::CADKernelError(QT_TRANSLATE_NOOP("Exception", "Error: Thread could not be built"));
    }
    TopoDS_Shape shell = pipeShellBuilder.Shape();

    TopTools_ListOfShape simulatedSections;
    pipeShellBuilder.Simulate(2, simulatedSections);
    std::vector<TopoDS_Wire> frontWires, backWires;
    frontWires.push_back(TopoDS::Wire(simulatedSections.First()));
    backWires.push_back(TopoDS::Wire(simulatedSections.Last()));
    const TopoDS_Shape front = Part::FaceMakerCheese::makeFace(frontWires);
    const TopoDS_Shape back = Part::FaceMakerCheese::makeFace(backWires);

    BRepBuilderAPI_Sewing sewer;
    sewer.SetTolerance(Precision::Confusion());
    sewer.Add(front);
    sewer.Add(back);
    sewer.Add(shell);
    sewer.Perform();

    BRepBuilderAPI_MakeSolid solidBuilder;
    solidBuilder.Add(TopoDS::Shell(sewer.SewedShape()));
    if (!solidBuilder.IsDone()) {
        throw Base::CADKernelError(QT_TRANSLATE_NOOP("Exception", "Error: Result is not a solid"));
    }
    TopoDS_Shape solid = solidBuilder.Shape();

    BRepClass3d_SolidClassifier solidClassifier(solid);
    solidClassifier.PerformInfinitePoint(Precision::Confusion());
    if (solidClassifier.State() == TopAbs_IN) {
        solid.Reverse();
    }

    return solid;
}

static gp_Ax1 getLateralFaceAxis(const TopoDS_Face& face)
{
    if (face.IsNull()) {
        throw Base::ValueError("Lateral Face does not reference a valid shape/face");
    }

    BRepAdaptor_Surface surface(face);

    switch (surface.GetType()) {
        case GeomAbs_Cylinder:
            return surface.Cylinder().Axis();
        case GeomAbs_Cone:
            return surface.Cone().Axis();
        default:
            throw Base::ValueError("The selected face must be cylindrical or conical");
    }
}

TopoDS_Face ThreadUtils::getSelectedFace(const App::PropertyLinkSub& faceProp)
{
    const std::vector<std::string>& subs = faceProp.getSubValues();
    if (subs.size() != 1 || subs.front().empty()) {
        return TopoDS_Face();
    }

    TopoDS_Shape subShape = getSelectedSubShape(faceProp);
    if (subShape.IsNull() || subShape.ShapeType() != TopAbs_FACE) {
        return TopoDS_Face();
    }

    return TopoDS::Face(subShape);
}

double ThreadUtils::getConicalAngle(const App::PropertyLinkSub& lateralFace)
{
    TopoDS_Face face = getSelectedFace(lateralFace);
    if (!face.IsNull()) {
        BRepAdaptor_Surface surface(face);
        if (surface.GetType() == GeomAbs_Cone) {
            return surface.Cone().SemiAngle();
        }
    }

    return 0.0;
}

double ThreadUtils::getLateralFaceDiameter(
    const App::PropertyLinkSub& lateralFace,
    const App::PropertyLinkSub& startPlane
)
{
    TopoDS_Face face = getSelectedFace(lateralFace);
    gp_Pnt point = getThreadStartPoint(lateralFace, startPlane);
    gp_Ax1 axis = getLateralFaceAxis(face);
    BRepAdaptor_Surface surface(face);
    if (surface.GetType() == GeomAbs_Cylinder) {
        return 2.0 * surface.Cylinder().Radius();
    }

    gp_Cone cone = surface.Cone();
    double axialDistance = gp_Vec(axis.Location(), point).Dot(gp_Vec(axis.Direction()));
    double radius = cone.RefRadius() + axialDistance * std::tan(cone.SemiAngle());
    if (!std::isfinite(radius) || radius <= Precision::Confusion()) {
        throw Base::ValueError("Thread error: Invalid cone radius at the thread start");
    }
    return 2.0 * radius;
}

bool ThreadUtils::isConicalFace(const App::PropertyLinkSub& lateralFace) const
{
    TopoDS_Face face = getSelectedFace(lateralFace);
    return !face.IsNull() && BRepAdaptor_Surface(face).GetType() == GeomAbs_Cone;
}

bool ThreadUtils::isInternalFace(const App::PropertyLinkSub& faceProp, const TopoDS_Shape& solid)
{
    if (solid.IsNull()) {
        return false;
    }

    TopoDS_Face face = getSelectedFace(faceProp);
    if (face.IsNull()) {
        return false;
    }

    BRepAdaptor_Surface surface(face);
    GeomAbs_SurfaceType surfaceType = surface.GetType();
    if (surfaceType != GeomAbs_Cylinder && surfaceType != GeomAbs_Cone) {
        return false;
    }

    gp_Ax1 axis;
    if (surfaceType == GeomAbs_Cylinder) {
        gp_Cylinder cylinder = surface.Cylinder();
        axis = cylinder.Axis();
    }
    else if (surfaceType == GeomAbs_Cone) {
        gp_Cone cone = surface.Cone();
        axis = cone.Axis();
    }

    Standard_Real u1, u2, v1, v2;
    BRepTools::UVBounds(face, u1, u2, v1, v2);
    Standard_Real u = (u1 + u2) * 0.5;
    Standard_Real v = (v1 + v2) * 0.5;
    gp_Pnt point;
    gp_Vec du;
    gp_Vec dv;
    surface.D1(u, v, point, du, dv);

    gp_Vec normal = du.Crossed(dv);
    if (normal.Magnitude() < Precision::Confusion()) {
        return false;
    }
    normal.Normalize();
    if (face.Orientation() == TopAbs_REVERSED) {
        normal.Reverse();
    }

    gp_Vec axisDirection = axis.Direction();
    axisDirection.Normalize();
    gp_Vec axisToPoint(axis.Location(), point);
    Standard_Real axialDistance = axisToPoint.Dot(axisDirection);
    gp_Pnt axisPoint = axis.Location().Translated(axisDirection * axialDistance);
    gp_Vec radial(axisPoint, point);
    if (radial.Magnitude() < Precision::Confusion()) {
        return false;
    }
    radial.Normalize();

    double dot = normal.Dot(radial);
    constexpr double tolerance = 1e-9;
    if (dot < -tolerance) {
        return true;
    }
    if (dot > tolerance) {
        return false;
    }
    return false;
}

App::DocumentObjectExecReturn* ThreadUtils::validateParameters(const App::PropertyLinkSub& lateralFace)
{
    TopoDS_Face threadedFace = getSelectedFace(lateralFace);

    if (threadedFace.IsNull()) {
        return new App::DocumentObjectExecReturn(
            QT_TRANSLATE_NOOP("Exception", "Please select a cylindrical or conical face")
        );
    }

    GeomAbs_SurfaceType surfaceType = BRepAdaptor_Surface(threadedFace).GetType();
    if (surfaceType != GeomAbs_Cylinder && surfaceType != GeomAbs_Cone) {
        return new App::DocumentObjectExecReturn(
            QT_TRANSLATE_NOOP("Exception", "The selected face must be cylindrical or conical")
        );
    }

    return App::DocumentObject::StdReturn;
}

gp_Vec ThreadUtils::computePerpendicular(const gp_Vec& zDir) const
{
    gp_Vec xDir;

    if (std::abs(zDir.Z() - zDir.X()) > Precision::Confusion()) {
        xDir = gp_Vec(zDir.Z(), 0, -zDir.X());
    }
    else if (std::abs(zDir.Z() - zDir.Y()) > Precision::Confusion()) {
        xDir = gp_Vec(zDir.Y(), -zDir.X(), 0);
    }
    else {
        xDir = gp_Vec(0, -zDir.Z(), zDir.Y());
    }

    xDir.Normalize();
    return xDir;
}

gp_Vec ThreadUtils::getThreadZAxis(const App::PropertyLinkSub& lateralFace, bool throwOnInvalid) const
{
    if (!lateralFace.getValue()) {
        if (throwOnInvalid) {
            throw Base::ValueError(
                QT_TRANSLATE_NOOP("Exception", "Lateral Face property is null or not assigned")
            );
        }
        return gp_Vec(0.0, 0.0, 1.0);
    }

    TopoDS_Face face = getSelectedFace(lateralFace);
    if (throwOnInvalid) {
        return gp_Vec(getLateralFaceAxis(face).Direction());
    }
    if (face.IsNull()) {
        return gp_Vec(0.0, 0.0, 1.0);
    }

    BRepAdaptor_Surface surface(face);
    if (surface.GetType() == GeomAbs_Cylinder) {
        return gp_Vec(surface.Cylinder().Axis().Direction());
    }
    if (surface.GetType() == GeomAbs_Cone) {
        return gp_Vec(surface.Cone().Axis().Direction());
    }
    return gp_Vec(0.0, 0.0, 1.0);
}

static std::optional<double> findProjectionLength(
    const TopoDS_Shape& shape,
    const gp_Pnt& origin,
    const gp_Dir& zDir,
    bool findMax,
    bool isPositiveOnly
)
{
    TopTools_IndexedMapOfShape vertices;
    TopExp::MapShapes(shape, TopAbs_VERTEX, vertices);
    if (vertices.IsEmpty()) {
        return std::nullopt;
    }

    double bestProjection = findMax ? std::numeric_limits<double>::lowest()
                                    : std::numeric_limits<double>::max();
    bool found = false;
    gp_Vec axisDir(zDir);

    for (int i = 1; i <= vertices.Extent(); ++i) {
        gp_Pnt point = BRep_Tool::Pnt(TopoDS::Vertex(vertices(i)));
        double projection = gp_Vec(origin, point).Dot(axisDir);
        if (isPositiveOnly && projection <= Precision::Confusion()) {
            continue;
        }
        if (!found || (findMax ? projection > bestProjection : projection < bestProjection)) {
            bestProjection = projection;
            found = true;
        }
    }

    if (!found) {
        return std::nullopt;
    }
    return bestProjection;
}

gp_Pnt ThreadUtils::getPointFromFace(
    const App::PropertyLinkSub& lateralFace,
    const gp_Dir& zDir,
    bool atEnd
) const
{
    TopoDS_Face face = getSelectedFace(lateralFace);

    if (face.IsNull()) {
        throw Base::RuntimeError("Thread error: Selected face is null");
    }

    gp_Pnt axisOrigin = getLateralFaceAxis(face).Location();
    std::optional<double> projection = findProjectionLength(face, axisOrigin, zDir, atEnd, false);
    if (!projection) {
        throw Base::RuntimeError(
            atEnd
                ? QT_TRANSLATE_NOOP("Exception", "Thread error: Could not determine thread end point")
                : QT_TRANSLATE_NOOP("Exception", "Thread error: Could not determine thread start point")
        );
    }

    return axisOrigin.Translated(*projection * gp_Vec(zDir));
}

static TopoDS_Shape makeSupportVolume(const gp_Ax2& axis, double firstRadius, double lastRadius, double length)
{
    if (std::abs(lastRadius - firstRadius) <= Precision::Confusion()) {
        return BRepPrimAPI_MakeCylinder(axis, firstRadius, length).Shape();
    }
    return BRepPrimAPI_MakeCone(axis, firstRadius, lastRadius, length).Shape();
}

Part::TopoShape ThreadUtils::cutExternalBase(
    Part::TopoShape base,
    const App::PropertyLinkSub& lateralFace,
    double majorDiameter,
    double minorDiameter,
    double length,
    const gp_Pnt& startPoint
)
{
    if (!std::isfinite(majorDiameter) || !std::isfinite(minorDiameter) || !std::isfinite(length)
        || length <= Precision::Confusion() || majorDiameter <= Precision::Confusion()
        || minorDiameter <= Precision::Confusion() || minorDiameter >= majorDiameter) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Invalid major or minor thread diameter")
        );
    }

    gp_Vec zDir = getThreadZAxis(lateralFace);
    zDir.Normalize();

    gp_Ax2 axis(startPoint, gp_Dir(zDir));

    const double majorRadius = majorDiameter / 2.0;
    const double minorRadius = minorDiameter / 2.0;

    double outerSlope = std::tan(getConicalAngle(lateralFace));
    double innerSlope = outerSlope;
    double outerEndRadius = majorRadius + length * outerSlope;
    double innerEndRadius = minorRadius + length * innerSlope;
    validateThreadRadii(majorRadius, outerEndRadius);
    validateThreadRadii(minorRadius, innerEndRadius);
    if (innerEndRadius >= outerEndRadius - Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: Reduced thread base exceeds the support radius")
        );
    }

    TopoDS_Shape outer = makeSupportVolume(axis, majorRadius, outerEndRadius, length);
    TopoDS_Shape inner = makeSupportVolume(axis, minorRadius, innerEndRadius, length);

    FCBRepAlgoAPI_Cut ring(outer, inner);
    ring.Build();

    if (!ring.IsDone() || ring.Shape().IsNull()) {
        throw Base::RuntimeError("Thread error: Failed to create thread reduction volume");
    }

    Part::TopoShape result;
    result.makeElementBoolean(Part::OpCodes::Cut, {base, Part::TopoShape(ring.Shape())}, nullptr, 0.0);

    if (result.isNull()) {
        throw Base::RuntimeError("Thread error: Failed to reduce external thread base");
    }

    return result;
}

TopoDS_Shape ThreadUtils::getSelectedSubShape(const App::PropertyLinkSub& prop)
{
    App::DocumentObject* obj = prop.getValue();
    if (!obj || !obj->getNameInDocument()) {
        return TopoDS_Shape();
    }

    const std::vector<std::string>& subs = prop.getSubValues();
    bool isPoint = obj->isDerivedFrom<App::Point>() || obj->isDerivedFrom<PartDesign::Point>();
    bool isLine = obj->isDerivedFrom<App::Line>() || obj->isDerivedFrom<PartDesign::Line>();
    bool isPlane = obj->isDerivedFrom<App::Plane>() || obj->isDerivedFrom<PartDesign::Plane>();

    if (isPoint || isLine || isPlane) {
        const auto* geo = freecad_cast<const App::GeoFeature*>(obj);
        if (!geo) {
            return TopoDS_Shape();
        }

        Base::Placement trsf = geo->Placement.getValue();
        gp_Pnt pnt = Base::convertTo<gp_Pnt>(trsf.getPosition());

        if (isPoint) {
            BRepBuilderAPI_MakeVertex mkVertex(pnt);
            return mkVertex.Vertex();
        }

        Base::Vector3d dir(0, 0, 1);
        trsf.getRotation().multVec(dir, dir);
        gp_Dir axisDir = Base::convertTo<gp_Dir>(dir);

        if (isLine) {
            BRepBuilderAPI_MakeEdge mkEdge(gp_Lin(pnt, axisDir), -1000.0, 1000.0);
            return mkEdge.Edge();
        }

        BRepBuilderAPI_MakeFace mkFace(gp_Pln(pnt, axisDir), -1000.0, 1000.0, -1000.0, 1000.0);
        return mkFace.Face();
    }

    auto* feature = freecad_cast<Part::Feature*>(obj);
    if (!feature) {
        return TopoDS_Shape();
    }

    const Part::TopoShape& topoShape = feature->Shape.getShape();
    if (topoShape.isNull()) {
        return TopoDS_Shape();
    }

    if (subs.empty() || subs.front().empty()) {
        return topoShape.getShape();
    }

    return topoShape.getSubShape(subs.front().c_str(), true);
}

std::vector<gp_Pnt> ThreadUtils::findLineCurveIntersections(
    const gp_Lin& line,
    const BRepAdaptor_Curve& curve
)
{
    std::vector<gp_Pnt> intersections;

    Handle(Geom_Curve) geomCurve = curve.Curve().Curve();
    if (geomCurve.IsNull()) {
        return intersections;
    }

    Handle(Geom_Line) geomLine = new Geom_Line(line);
    GeomAPI_ExtremaCurveCurve extrema(geomLine, geomCurve);

    Standard_Integer nbExtrema = extrema.NbExtrema();
    const double tolerance = Precision::Confusion() * 10.0;
    for (Standard_Integer i = 1; i <= nbExtrema; ++i) {
        gp_Pnt linePoint;
        gp_Pnt curvePoint;
        extrema.Points(i, linePoint, curvePoint);

        double distance = linePoint.Distance(curvePoint);
        if (distance <= tolerance) {
            bool isDuplicate = false;
            for (const gp_Pnt& existing : intersections) {
                if (existing.Distance(curvePoint) <= tolerance) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate) {
                intersections.push_back(curvePoint);
            }
        }
    }

    return intersections;
}

gp_Pnt ThreadUtils::getPlaneLineIntersection(const gp_Pln& plane, const gp_Lin& line)
{
    const gp_Pnt& lineOrigin = line.Location();
    const gp_Dir& lineDir = line.Direction();
    const gp_Pnt& planeOrigin = plane.Location();
    const gp_Dir& planeNormal = plane.Axis().Direction();

    double dx = planeOrigin.X() - lineOrigin.X();
    double dy = planeOrigin.Y() - lineOrigin.Y();
    double dz = planeOrigin.Z() - lineOrigin.Z();

    double denominator = planeNormal.X() * lineDir.X() + planeNormal.Y() * lineDir.Y()
        + planeNormal.Z() * lineDir.Z();
    if (Abs(denominator) <= Precision::Angular()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread axis is parallel to the selected plane")
        );
    }

    double numerator = planeNormal.X() * dx + planeNormal.Y() * dy + planeNormal.Z() * dz;
    double t = numerator / denominator;
    gp_Pnt intersection = lineOrigin.Translated(gp_Vec(lineDir) * t);
    return intersection;
}

gp_Pnt ThreadUtils::findAxisIntersection(
    const TopoDS_Shape& shape,
    const gp_Ax1& axis,
    bool isForwardFromOrigin
)
{
    gp_Lin axisLine(axis);

    switch (shape.ShapeType()) {
        case TopAbs_VERTEX: {
            gp_Pnt pt = BRep_Tool::Pnt(TopoDS::Vertex(shape));
            if (axisLine.Distance(pt) > Precision::Confusion() * 10) {
                throw Base::ValueError(
                    QT_TRANSLATE_NOOP("Exception", "Selected point does not lie on the thread axis")
                );
            }
            return pt;
        }

        case TopAbs_EDGE: {
            BRepAdaptor_Curve curveAdaptor(TopoDS::Edge(shape));
            std::vector<gp_Pnt> intersections = findLineCurveIntersections(axisLine, curveAdaptor);

            if (intersections.empty()) {
                throw Base::ValueError(
                    QT_TRANSLATE_NOOP("Exception", "Selected edge does not intersect the thread axis")
                );
            }
            if (!isForwardFromOrigin) {
                return intersections.front();
            }

            gp_Pnt bestPoint;
            double minDistance = std::numeric_limits<double>::max();
            bool found = false;
            for (const gp_Pnt& pnt : intersections) {
                double dist = gp_Vec(axis.Location(), pnt).Dot(gp_Vec(axis.Direction()));
                if (dist > Precision::Confusion() && dist < minDistance) {
                    minDistance = dist;
                    bestPoint = pnt;
                    found = true;
                }
            }
            if (!found) {
                throw Base::ValueError(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Selected end edge does not intersect the thread axis ahead of the start"
                ));
            }
            return bestPoint;
        }

        case TopAbs_FACE: {
            TopoDS_Face face = TopoDS::Face(shape);
            BRepAdaptor_Surface surfAdaptor(face);

            if (surfAdaptor.GetType() == GeomAbs_Plane) {
                return getPlaneLineIntersection(surfAdaptor.Plane(), axisLine);
            }

            IntCurvesFace_ShapeIntersector intersector;
            intersector.Load(face, Precision::Confusion());
            intersector.Perform(axisLine, -1e5, 1e5);

            if (!intersector.IsDone() || intersector.NbPnt() == 0) {
                throw Base::ValueError(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Selected face/surface does not intersect the thread axis"
                ));
            }

            gp_Pnt bestPoint;
            double minDistance = std::numeric_limits<double>::max();
            for (int i = 1; i <= intersector.NbPnt(); ++i) {
                gp_Pnt pnt = intersector.Pnt(i);
                double dist = isForwardFromOrigin
                    ? gp_Vec(axis.Location(), pnt).Dot(gp_Vec(axis.Direction()))
                    : pnt.Distance(axis.Location());

                if ((!isForwardFromOrigin || dist > Precision::Confusion()) && dist < minDistance) {
                    minDistance = dist;
                    bestPoint = pnt;
                }
            }
            if (isForwardFromOrigin && minDistance == std::numeric_limits<double>::max()) {
                throw Base::ValueError(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Selected end surface does not intersect the thread axis ahead of the start"
                ));
            }
            return bestPoint;
        }
    }

    throw Base::ValueError(
        isForwardFromOrigin
            ? QT_TRANSLATE_NOOP("Exception", "Invalid end object selected for thread calculation")
            : QT_TRANSLATE_NOOP("Exception", "Invalid start object selected for thread calculation")
    );
}

gp_Pnt ThreadUtils::getThreadStartPoint(
    const App::PropertyLinkSub& lateralFace,
    const App::PropertyLinkSub& startPlane
)
{
    gp_Dir axisDir(getThreadZAxis(lateralFace));
    gp_Pnt axisOrigin = getPointFromFace(lateralFace, axisDir, false);
    if (!startPlane.getValue()) {
        return axisOrigin;
    }

    TopoDS_Shape shape = getSelectedSubShape(startPlane);
    if (shape.IsNull()) {
        return axisOrigin;
    }

    return findAxisIntersection(shape, gp_Ax1(axisOrigin, axisDir), false);
}

double ThreadUtils::getUpToGeometryLength(
    const App::PropertyLinkSub& upToGeometry,
    const App::PropertyLinkSub& lateralFace,
    const App::PropertyLinkSub& startPlane
)
{
    gp_Dir axisDir(getThreadZAxis(lateralFace));
    gp_Pnt startPoint = getThreadStartPoint(lateralFace, startPlane);
    TopoDS_Shape shape = upToGeometry.getValue() ? getSelectedSubShape(upToGeometry) : TopoDS_Shape();
    gp_Pnt endPoint = shape.IsNull()
        ? getPointFromFace(lateralFace, axisDir, true)
        : findAxisIntersection(shape, gp_Ax1(startPoint, axisDir), true);

    return gp_Vec(startPoint, endPoint).Dot(gp_Vec(axisDir));
}

double ThreadUtils::getUpToFirstLength(
    const App::PropertyLinkSub& lateralFace,
    const App::PropertyLinkSub& startFace,
    Part::TopoShape base,
    double majorRadius
)
{
    gp_Vec zDirVec = getThreadZAxis(lateralFace);
    zDirVec.Normalize();
    gp_Dir zDir(zDirVec);

    gp_Pnt startPoint = getThreadStartPoint(lateralFace, startFace);

    double guideLength = 1.0e6;
    if (!base.isNull()) {
        Bnd_Box box;
        BRepBndLib::Add(base.getShape(), box);
        box.SetGap(0.0);
        guideLength = 2.02 * sqrt(box.SquareExtent());
    }
    if (guideLength <= Precision::Confusion()) {
        guideLength = 1.0e6;
    }

    gp_Ax2 axis(startPoint, zDir);

    validateThreadRadii(majorRadius, majorRadius);
    double radialSlope = std::tan(getConicalAngle(lateralFace));
    if (radialSlope < 0.0) {
        guideLength = std::min(guideLength, majorRadius / -radialSlope);
    }

    double endRadius = std::max(0.0, majorRadius + guideLength * radialSlope);
    TopoDS_Shape guideShape = makeSupportVolume(axis, majorRadius, endRadius, guideLength);

    if (guideShape.IsNull()) {
        throw Base::RuntimeError("Thread error: Failed to build guide shape for UpToFirst calculation");
    }

    if (base.isNull() || base.getShape().IsNull()) {
        return guideLength;
    }

    FCBRepAlgoAPI_Common common(guideShape, base.getShape());
    common.Build();

    std::optional<double> length;
    if (common.IsDone() && !common.Shape().IsNull()) {
        length = findProjectionLength(common.Shape(), startPoint, zDir, false, true);
    }
    if (!length) {
        Base::Console().warning(
            "Could not compute the UpToFirst length. Using the full guide length instead.\n"
        );
        return guideLength;
    }
    return *length;
}

TopoDS_Shape ThreadUtils::trimThreadEnds(
    const TopoDS_Shape& thread,
    const gp_Ax1& axis,
    double trimmingStart,
    double trimmingEnd,
    double pitch
) const
{
    Bnd_Box threadBounds;
    BRepBndLib::Add(thread, threadBounds);
    if (threadBounds.IsVoid()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: Could not determine thread bounds")
        );
    }

    gp_Pnt minCorner = threadBounds.CornerMin();
    gp_Pnt maxCorner = threadBounds.CornerMax();

    gp_Pnt trimmingOrigin = axis.Location().Translated(gp_Vec(axis.Direction()) * trimmingEnd);
    gp_Dir trimmingDirection = axis.Direction().Reversed();
    gp_Lin trimmingAxis(trimmingOrigin, trimmingDirection);

    double trimmingRadius = 0.0;
    for (int xIndex = 0; xIndex < 2; ++xIndex) {
        for (int yIndex = 0; yIndex < 2; ++yIndex) {
            for (int zIndex = 0; zIndex < 2; ++zIndex) {
                gp_Pnt corner(
                    xIndex == 0 ? minCorner.X() : maxCorner.X(),
                    yIndex == 0 ? minCorner.Y() : maxCorner.Y(),
                    zIndex == 0 ? minCorner.Z() : maxCorner.Z()
                );
                trimmingRadius = std::max(trimmingRadius, trimmingAxis.Distance(corner));
            }
        }
    }
    trimmingRadius += pitch;

    BRepPrimAPI_MakeCylinder trimmingCylinder(
        gp_Ax2(trimmingOrigin, trimmingDirection),
        trimmingRadius,
        trimmingEnd - trimmingStart
    );
    TopTools_ListOfShape trimArguments;
    trimArguments.Append(thread);
    TopTools_ListOfShape trimTools;
    trimTools.Append(trimmingCylinder.Shape());
    FCBRepAlgoAPI_Common trimOperation;
    trimOperation.SetArguments(trimArguments);
    trimOperation.SetTools(trimTools);
    trimOperation.SetFuzzyValue(threadTrimFuzzyValue);
    trimOperation.Build();
    if (!trimOperation.IsDone() || trimOperation.Shape().IsNull()
        || !TopExp_Explorer(trimOperation.Shape(), TopAbs_SOLID).More()) {
        throw Base::CADKernelError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: Failed to trim thread ends")
        );
    }
    return trimOperation.Shape();
}
