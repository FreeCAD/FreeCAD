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

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include <BRepAlgoAPI_Common.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <gp_Lin.hxx>
#include <Bnd_Box.hxx>
#include <BRepBndLib.hxx>
#include <TopExp_Explorer.hxx>
#include <TopTools_ListOfShape.hxx>

#include <Base/Tools.h>
#include <Mod/Part/App/TopoShapeOpCode.h>

#include "FeatureThread.h"
#include "FeatureDressUp.h"
#include "ThreadUtils.h"

namespace PartDesign
{

namespace
{
constexpr double supportDiameterTolerance = 0.001;
constexpr double threadTrimFuzzyValue = 1e-3;
}

PROPERTY_SOURCE(PartDesign::Thread, PartDesign::DressUp)

Thread::Thread()
{
    addSubType = FeatureAddSub::Additive;

    threadUtils.executeReadThreadDefinitions();

    ADD_PROPERTY_TYPE(
        ThreadType,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread type")
    );
    ThreadType.setEnums(threadUtils.getThreadTypeEnums());

    ADD_PROPERTY_TYPE(
        ThreadTypeName,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread type name")
    );
    ThreadTypeName.setEnums(threadUtils.getThreadTypeNameEnums());

    ADD_PROPERTY_TYPE(
        ThreadDiameter,
        (0.0),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread major diameter")
    );

    ADD_PROPERTY_TYPE(
        ThreadSize,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread size")
    );
    ThreadSize.setEnums(threadUtils.getThreadDiameterLabels(ThreadType.getValue()));

    ADD_PROPERTY_TYPE(
        ThreadSeries,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Pitch series")
    );
    ThreadSeries.setEnums(threadUtils.getThreadSeries(ThreadType.getValue()));

    ADD_PROPERTY_TYPE(
        ThreadSizePitch,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread size")
    );
    ThreadSizePitch.setEnums(threadUtils.getThreadPitches(
        ThreadType.getValue(),
        ThreadSize.getValue(),
        getThreadSeriesName()
    ));

    ADD_PROPERTY_TYPE(
        ThreadDirection,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread direction")
    );
    ThreadDirection.setEnums(ThreadUtils::ThreadDirectionEnums);

    ADD_PROPERTY_TYPE(
        DepthType,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Type")
    );
    DepthType.setEnums(ThreadUtils::DepthTypeEnums);

    ADD_PROPERTY_TYPE(
        Depth,
        (25.0),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Length")
    );

    ADD_PROPERTY_TYPE(
        ThreadClass,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread class")
    );
    ThreadClass.setEnums(ThreadUtils::ThreadClass_None_Enums);

    ADD_PROPERTY_TYPE(
        UseCustomThreadClearance,
        (false),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Use custom thread clearance")
    );

    ADD_PROPERTY_TYPE(
        CustomThreadClearance,
        (0.0),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Custom thread clearance (overrides ThreadClass)")
    );

    ADD_PROPERTY_TYPE(
        UseCustomThreadPitch,
        (false),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Use custom thread pitch")
    );

    ADD_PROPERTY_TYPE(
        CustomThreadPitch,
        (0.0),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Custom thread pitch (overrides ThreadSizePitch)")
    );

    ADD_PROPERTY_TYPE(
        UseCustomThreadSize,
        (false),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Use custom thread size (also uses the custom pitch)")
    );

    ADD_PROPERTY_TYPE(
        CustomThreadSize,
        (0.0),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Custom thread major diameter (overrides ThreadSize)")
    );

    ADD_PROPERTY_TYPE(
        ThreadTruncated,
        (false),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP(
            "App::Property",
            "Flat crests: at the major diameter of external threads and at the minor diameter of "
            "internal threads"
        )
    );

    ADD_PROPERTY_TYPE(
        ThreadDesignation,
        ("---"),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Name")
    );

    ADD_PROPERTY_TYPE(
        LateralFace,
        (nullptr),
        "Thread",
        (App::PropertyType)(App::Prop_None),
        QT_TRANSLATE_NOOP("App::Property", "LateralFace")
    );

    ADD_PROPERTY_TYPE(
        StartPlane,
        (nullptr),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Reference geometry where thread will start")
    );

    ADD_PROPERTY_TYPE(
        UpToGeometry,
        (nullptr),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Reference geometry where thread will end")
    );

    ADD_PROPERTY_TYPE(
        ModelThread,
        (false),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Model actual thread")
    );

    ADD_PROPERTY_TYPE(
        CosmeticThread,
        (true),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Texture the thread")
    );

    ADD_PROPERTY_TYPE(
        Diameter,
        (0.0),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Diameter")
    );

    ADD_PROPERTY_TYPE(
        IsInternal,
        (false),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread is internal")
    );

    try {
        updateThreadClasses();
        updateCustomPropertyStatus();
        updateTruncationStatus(true);
    }
    catch (const Base::Exception& e) {
        Base::Console().warning("Thread: %s\n", e.what());
    }
}

Thread::ThreadExtent Thread::resolveThreadExtent()
{
    Part::TopoShape base = getBaseTopoShape();
    base.setTransform(Base::Matrix4D());
    return resolveThreadExtent(base);
}

Thread::ThreadExtent Thread::resolveThreadExtent(const Part::TopoShape& base)
{
    const gp_Dir direction(threadUtils.getThreadZAxis(LateralFace));
    const gp_Pnt origin = threadUtils.getThreadStartPoint(LateralFace, StartPlane);
    const gp_Pnt nearPoint = threadUtils.getThreadStartPoint(LateralFace, direction);
    const gp_Pnt farPoint = threadUtils.getThreadFarPoint(LateralFace, direction);
    const double cylinderHeight = nearPoint.Distance(farPoint);

    const std::string method(DepthType.getValueAsString());
    double length = 0.0;

    if (method == "Dimension") {
        const double projStart = gp_Vec(nearPoint, origin).Dot(gp_Vec(direction));
        const double availableLength = cylinderHeight - projStart;
        length = std::min(Depth.getValue(), availableLength);
    }
    else if (method == "UpToFirst") {
        length = threadUtils.getUpToFirstLength(
            LateralFace,
            StartPlane,
            base,
            ThreadType.getValue(),
            ThreadSize.getValue(),
            ThreadSizePitch.getValue(),
            IsInternal.getValue(),
            UseCustomThreadClearance.getValue(),
            CustomThreadClearance.getValue(),
            ThreadClass,
            getThreadSeriesName(),
            getCustomThreadValues()
        );
    }
    else if (method == "ThroughAll") {
        length = threadUtils.isConicalFace(LateralFace)
            ? gp_Vec(origin, farPoint).Dot(gp_Vec(direction))
            : cylinderHeight;
    }
    else if (method == "UpToGeometry") {
        // TODO: limit UpToGeometry to not be upper than startplane
        length = threadUtils.getUpToGeometryLength(UpToGeometry, LateralFace, StartPlane);
    }
    else {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: Unsupported length specification")
        );
    }

    if (!std::isfinite(length) || length <= Precision::Confusion()) {
        throw Base::ValueError(QT_TRANSLATE_NOOP("Exception", "Thread error: Invalid Thread depth"));
    }

    return {origin, direction, length};
}

App::DocumentObjectExecReturn* Thread::execute()
try {
    AddSubShape.setValue(Part::TopoShape());
    reducedBasePreviewShape = Part::TopoShape();

    Part::TopoShape base;
    try {
        base = getBaseTopoShape();
    }
    catch (const Base::Exception& e) {
        return new App::DocumentObjectExecReturn(e.what());
    }
    base.setTransform(Base::Matrix4D());

    const bool isThreadEmpty = (LateralFace.getValue() == nullptr);

    if ((!ModelThread.getValue() && !CosmeticThread.getValue()) || isThreadEmpty) {
        this->positionByBaseFeature();
        this->Shape.setValue(base);
        return App::DocumentObject::StdReturn;
    }

    auto* const res = threadUtils.validateParameters(LateralFace);
    if (res != App::DocumentObject::StdReturn) {
        Base::Console().error("Failed to create thread:\n%s\n", res->Why.c_str());
        return res;
    }

    IsInternal.setValue(threadUtils.isInternalFace(LateralFace, base.getShape()));
    addSubType = IsInternal.getValue() ? FeatureAddSub::Subtractive : FeatureAddSub::Additive;

    double diameter;
    try {
        diameter = threadUtils.getLateralFaceDiameter(LateralFace, StartPlane);
    }
    catch (const Base::Exception& e) {
        return new App::DocumentObjectExecReturn(e.what());
    }
    catch (const Standard_Failure& e) {
        return new App::DocumentObjectExecReturn(e.GetMessageString());
    }
    Diameter.setValue(diameter);

    const std::string series = getThreadSeriesName();
    const ThreadUtils::CustomThreadValues custom = getCustomThreadValues();
    const bool truncated = isThreadTruncated();

    int nearestSize = -1;
    int nearestPitch = -1;
    double definedDiameter = 0.0;
    if (custom.size) {
        nearestSize = ThreadSize.getValue();
        definedDiameter = threadUtils.getSupportDiameter(
            ThreadType.getValue(),
            ThreadSize.getValue(),
            ThreadSizePitch.getValue(),
            IsInternal.getValue(),
            series,
            custom,
            truncated
        );
    }
    else if (!IsInternal.getValue()) {
        const std::vector<double> diameters = threadUtils.getThreadDiameterValues(
            ThreadType.getValue()
        );
        nearestSize = threadUtils.findNearestThreadSize(ThreadType.getValue(), diameter);
        if (nearestSize < 0 || nearestSize >= static_cast<int>(diameters.size())) {
            return new App::DocumentObjectExecReturn(
                QT_TRANSLATE_NOOP("Exception", "Thread error: Thread size index out of definition range.")
            );
        }
        definedDiameter = diameters[nearestSize];
    }
    else {
        const auto selection = threadUtils.findNearestMinorThreadSize(
            ThreadType.getValue(),
            diameter,
            series,
            custom.pitch,
            truncated
        );
        if (!selection) {
            return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                "Exception",
                "Thread error: No thread definition found for the selected type."
            ));
        }
        nearestSize = selection->sizeIndex;
        nearestPitch = selection->pitchIndex;
        definedDiameter = selection->minorDiameter;
    }

    if (nearestSize < 0) {
        return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
            "Exception",
            "Thread error: No thread definition found for the selected type."
        ));
    }

    const bool isCylindricalSupport = !threadUtils.isConicalFace(LateralFace);
    const bool sizeMismatch = nearestSize != ThreadSize.getValue();
    const bool pitchMismatch = IsInternal.getValue() && !custom.pitch
        && nearestPitch != ThreadSizePitch.getValue();
    const bool diameterMismatch = std::abs(diameter - definedDiameter) > supportDiameterTolerance;
    if (ModelThread.getValue() && isCylindricalSupport
        && (sizeMismatch || pitchMismatch || diameterMismatch)) {
        const auto formatMillimeters = [](double value) {
            std::ostringstream text;
            text << std::fixed << std::setprecision(7) << value;
            std::string formatted = text.str();
            formatted.erase(formatted.find_last_not_of('0') + 1);
            if (formatted.back() == '.') {
                formatted.pop_back();
            }
            return formatted;
        };
        const std::string threadKind = IsInternal.getValue() ? "internal" : "external";
        std::string msg = "Thread error: Selected " + threadKind
            + " thread does not match the support diameter " + formatMillimeters(diameter) + " mm.";
        try {
            const double supportDiameter = threadUtils.getSupportDiameter(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadSizePitch.getValue(),
                IsInternal.getValue(),
                series,
                custom,
                truncated
            );
            msg += " Try " + formatMillimeters(supportDiameter) + " mm.";
        }
        catch (const Base::Exception&) {
        }
        return new App::DocumentObjectExecReturn(msg.c_str());
    }

    const double conicalAngle = threadUtils.getConicalAngle(LateralFace);

    try {
        const ThreadExtent extent = resolveThreadExtent(base);
        const gp_Pnt startPoint = extent.origin;
        const double length = extent.length;
        const gp_Vec zDir(extent.direction);
        const gp_Vec xDir = threadUtils.computePerpendicular(zDir);

        const gp_Dir axisDir(zDir);
        const gp_Pnt nearPoint = threadUtils.getThreadStartPoint(LateralFace, axisDir);
        const gp_Pnt farPoint = threadUtils.getThreadFarPoint(LateralFace, axisDir);
        const double cylinderHeight = nearPoint.Distance(farPoint);

        const double projStart = gp_Vec(nearPoint, startPoint).Dot(gp_Vec(axisDir));

        if (projStart < -Precision::Confusion()) {
            return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                "Exception",
                "Thread error: Start point is above the top of the cylinder face"
            ));
        }


        if (ModelThread.getValue()) {
            const double selectedPitch = getThreadPitch();
            if (selectedPitch <= Precision::Confusion()) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Invalid thread pitch")
                );
            }

            const double usefulThreadLength = length - selectedPitch;
            if (usefulThreadLength <= Precision::Confusion()) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: Thread depth must be greater than the selected pitch"
                ));
            }

            std::optional<double> externalMinorDiameter;
            const bool conicalSupport = threadUtils.isConicalFace(LateralFace);
            const double faceSlope = conicalSupport ? std::tan(conicalAngle) : 0.0;
            const double supportEndRadius = diameter / 2.0 + length * faceSlope;
            if (!std::isfinite(supportEndRadius) || supportEndRadius <= Precision::Confusion()) {
                throw Base::ValueError(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Requested depth reaches the cone apex or has an invalid support radius")
                );
            }
            double supportDiameter = diameter;
            if (!IsInternal.getValue()) {
                externalMinorDiameter = threadUtils.getMinorDiameter(
                    ThreadType.getValue(),
                    ThreadSize.getValue(),
                    ThreadSizePitch.getValue(),
                    series,
                    custom
                );
                supportDiameter = *externalMinorDiameter;
            }
            const ThreadUtils::ThreadEndTrims endTrims = threadUtils.getThreadEndTrims(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadSizePitch.getValue(),
                IsInternal.getValue(),
                supportDiameter,
                usefulThreadLength,
                -faceSlope,
                UseCustomThreadClearance.getValue(),
                CustomThreadClearance.getValue(),
                ThreadClass,
                true,
                faceSlope,
                series,
                custom,
                truncated
            );
            const std::string depthType(DepthType.getValueAsString());
            const bool limitInternalToolToFace = IsInternal.getValue()
                && (depthType == "Dimension" || depthType == "ThroughAll");
            const bool limitToolToFace = depthType == "Dimension" || depthType == "ThroughAll";
            double trimmingStart = 0.0;
            double trimmingEnd = length;
            if (limitToolToFace) {
                trimmingStart = std::max(trimmingStart, -projStart);
                trimmingEnd = std::min(trimmingEnd, cylinderHeight - projStart);
            }
            if (trimmingEnd - trimmingStart <= Precision::Confusion()) {
                throw Base::ValueError(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: Thread depth does not overlap the selected face"
                ));
            }
            const double entranceExtension = limitInternalToolToFace && StartPlane.getValue() == nullptr
                ? selectedPitch
                : 0.0;
            const double generatedThreadLength = usefulThreadLength + endTrims.nearEnd
                + endTrims.farEnd + entranceExtension;

            if (!IsInternal.getValue()) {

                const double majorDiameter = diameter + 2.0 * trimmingStart * faceSlope;
                const double minorDiameter = *externalMinorDiameter
                    + 2.0 * trimmingStart * faceSlope;

                base = threadUtils.reduceExternalThreadBase(
                    base,
                    LateralFace,
                    majorDiameter,
                    minorDiameter,
                    trimmingEnd - trimmingStart,
                    startPoint.Translated(zDir * trimmingStart)
                );
            }


            TopoDS_Shape thread = threadUtils.makeThread(
                xDir,
                zDir,
                generatedThreadLength,
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadSizePitch.getValue(),
                ThreadDirection.getValue(),
                ThreadClass,
                IsInternal.getValue(),
                -faceSlope,
                UseCustomThreadClearance.getValue(),
                CustomThreadClearance.getValue(),
                endTrims.farEnd,
                usefulThreadLength,
                series,
                custom,
                truncated
            );

            gp_Vec zDirUnit = zDir;
            zDirUnit.Normalize();
            const gp_Pnt bottomPoint = startPoint.Translated(
                zDirUnit * (usefulThreadLength + endTrims.farEnd)
            );

            const double projBottom = gp_Vec(nearPoint, bottomPoint).Dot(gp_Vec(axisDir));

            if (projBottom
                > cylinderHeight - selectedPitch + endTrims.farEnd + Precision::Confusion()) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: Thread bottom point is below the base of the cylinder face"
                ));
            }

            gp_Trsf translation;
            translation.SetTranslation(gp_Pnt(0.0, 0.0, 0.0), bottomPoint);
            const TopLoc_Location locTrans(translation);
            thread.Move(locTrans);

            if (thread.IsNull()) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Resulting shape is empty")
                );
            }


            Bnd_Box threadBounds;
            BRepBndLib::Add(thread, threadBounds);
            if (threadBounds.IsVoid()) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Could not determine thread bounds")
                );
            }

            double xMin;
            double yMin;
            double zMin;
            double xMax;
            double yMax;
            double zMax;
            threadBounds.Get(xMin, yMin, zMin, xMax, yMax, zMax);

            const gp_Pnt trimmingOrigin = startPoint.Translated(zDirUnit * trimmingEnd);
            const gp_Dir trimmingDirection(zDirUnit.Reversed());
            const gp_Lin trimmingAxis(trimmingOrigin, trimmingDirection);

            double trimmingRadius = 0.0;
            for (int xIndex = 0; xIndex < 2; ++xIndex) {
                for (int yIndex = 0; yIndex < 2; ++yIndex) {
                    for (int zIndex = 0; zIndex < 2; ++zIndex) {
                        const gp_Pnt corner(
                            xIndex == 0 ? xMin : xMax,
                            yIndex == 0 ? yMin : yMax,
                            zIndex == 0 ? zMin : zMax
                        );
                        const double cornerRadius = trimmingAxis.Distance(corner);
                        if (cornerRadius > trimmingRadius) {
                            trimmingRadius = cornerRadius;
                        }
                    }
                }
            }
            trimmingRadius += selectedPitch;

            BRepPrimAPI_MakeCylinder trimmingCylinder(
                gp_Ax2(trimmingOrigin, trimmingDirection),
                trimmingRadius,
                trimmingEnd - trimmingStart
            );
            TopTools_ListOfShape trimArguments;
            trimArguments.Append(thread);
            TopTools_ListOfShape trimTools;
            trimTools.Append(trimmingCylinder.Shape());
            BRepAlgoAPI_Common trimOperation;
            trimOperation.SetArguments(trimArguments);
            trimOperation.SetTools(trimTools);
            trimOperation.SetFuzzyValue(threadTrimFuzzyValue);
            trimOperation.Build();
            if (!trimOperation.IsDone() || trimOperation.Shape().IsNull()
                || !TopExp_Explorer(trimOperation.Shape(), TopAbs_SOLID).More()) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Failed to trim thread ends")
                );
            }
            thread = trimOperation.Shape();

            const Part::TopoShape protoThread(thread);


            if (base.isNull()) {
                Shape.setValue(protoThread);
                AddSubShape.setValue(protoThread);
                return App::DocumentObject::StdReturn;
            }

            const char* maker;
            switch (getAddSubType()) {
                case Additive:
                    maker = Part::OpCodes::Fuse;
                    break;
                default:
                    maker = Part::OpCodes::Cut;
            }

            Part::TopoShape result;
            try {
                result.makeElementBoolean(maker, {base, protoThread}, nullptr, FuzzyTolerance.getValue());
                result = getSolid(result);
            }
            catch (const Standard_Failure&) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: boolean operation failed")
                );
            }
            catch (const Base::Exception& e) {
                return new App::DocumentObjectExecReturn(e.what());
            }

            result = refineShapeIfActive(result);

            if (!isSingleSolidRuleSatisfied(result.getShape())) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Result has multiple solids: enable 'Allow Compound' in the active body."
                ));
            }

            if (!IsInternal.getValue()) {
                reducedBasePreviewShape = base;
            }
            this->Shape.setValue(result);
            AddSubShape.setValue(protoThread);
        }
        else {
            this->positionByBaseFeature();
            this->Shape.setValue(base);
        }

        return App::DocumentObject::StdReturn;
    }
    catch (const Standard_Failure& e) {
        return new App::DocumentObjectExecReturn(e.GetMessageString());
    }
    catch (const Base::Exception& e) {
        return new App::DocumentObjectExecReturn(e.what());
    }

    return App::DocumentObject::StdReturn;
}
catch (const Base::Exception& e) {
    return new App::DocumentObjectExecReturn(e.what());
}
catch (const Standard_Failure& e) {
    return new App::DocumentObjectExecReturn(e.GetMessageString());
}
catch (const std::exception& e) {
    return new App::DocumentObjectExecReturn(e.what());
}

const Part::TopoShape& Thread::getReducedBasePreviewShape() const
{
    return reducedBasePreviewShape;
}

void Thread::updatePreviewShape()
{
    if (!ModelThread.getValue() || AddSubShape.getShape().isNull()) {
        PreviewShape.setValue(Part::TopoShape());
        return;
    }

    FeatureAddSub::updatePreviewShape();
}

void Thread::onDocumentRestored()
{
    try {
        updateThreadTypeEnums();
    }
    catch (const Base::Exception& e) {
        Base::Console().warning("Thread::onDocumentRestored: %s\n", e.what());
    }

    if (ThreadType.isValid() && ThreadSize.isValid()) {
        try {
            const auto labels = threadUtils.getThreadDiameterLabels(ThreadType.getValue());
            const auto saved = ThreadSize.getEnumVector();
            if (labels != saved && labels.size() == saved.size()) {
                const long index = ThreadSize.getValue();
                ThreadSize.setEnums(labels);
                ThreadSize.setValue(index);
            }
        }
        catch (const Base::Exception& e) {
            Base::Console().warning("Thread::onDocumentRestored: %s\n", e.what());
        }
    }

    if (ThreadType.isValid()) {
        try {
            const auto series = threadUtils.getThreadSeries(ThreadType.getValue());
            if (series != ThreadSeries.getEnumVector()) {
                const long pitchIndex = ThreadSizePitch.getValue();
                const std::string savedSeries = getThreadSeriesName();
                ThreadSeries.setEnums(series);
                if (!series.empty()) {
                    const bool keep = std::find(series.begin(), series.end(), savedSeries)
                        != series.end();
                    ThreadSeries.setValue(keep ? savedSeries.c_str() : series.front().c_str());
                }
                updateThreadSizePitches();
                if (pitchIndex >= 0
                    && static_cast<size_t>(pitchIndex) < ThreadSizePitch.getEnumVector().size()) {
                    ThreadSizePitch.setValue(pitchIndex);
                }
            }
        }
        catch (const Base::Exception& e) {
            Base::Console().warning("Thread::onDocumentRestored: %s\n", e.what());
        }
    }

    try {
        updateThreadClasses();
        updateCustomPropertyStatus();
        updateTruncationStatus(false);
    }
    catch (const Base::Exception& e) {
        Base::Console().warning("Thread::onDocumentRestored: %s\n", e.what());
    }
    updateThreadDesignation();
    DressUp::onDocumentRestored();
}

bool Thread::isPitchSelectable() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadPitchSelectable(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return true;
    }
}

bool Thread::allowsLeftHand() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadAllowsLeftHand(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return true;
    }
}

bool Thread::allowsCustomPitch() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadAllowsCustomPitch(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return false;
    }
}

bool Thread::allowsCustomSize() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadAllowsCustomSize(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return false;
    }
}

bool Thread::allowsTruncation() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadAllowsTruncation(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return false;
    }
}

bool Thread::isThreadTruncated() const
{
    return ThreadTruncated.getValue() && allowsTruncation();
}

bool Thread::isSeriesFirst() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadSeriesFirst(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return false;
    }
}

std::vector<std::string> Thread::getThreadSeriesNames(int threadType) const
{
    try {
        return threadUtils.getThreadSeries(threadType);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

bool Thread::hasThreadClasses() const
{
    if (!ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None") {
        return false;
    }
    try {
        return threadUtils.threadHasClasses(ThreadType.getValue(), IsInternal.getValue());
    }
    catch (const Base::Exception&) {
        return false;
    }
}

Thread::FaceKind Thread::getLateralFaceKind() const
{
    if (LateralFace.getValue() == nullptr) {
        return FaceKind::None;
    }
    try {
        return threadUtils.isConicalFace(LateralFace) ? FaceKind::Cone : FaceKind::Cylinder;
    }
    catch (const Base::Exception&) {
        return FaceKind::None;
    }
    catch (const Standard_Failure&) {
        return FaceKind::None;
    }
}

bool Thread::threadTypeMatchesFace(int threadType) const
{
    const FaceKind kind = getLateralFaceKind();
    if (kind == FaceKind::None) {
        return true;
    }
    try {
        if (!IsInternal.getValue() && threadUtils.threadIsInternalOnly(threadType)) {
            return false;
        }
        if (IsInternal.getValue() && threadUtils.threadIsExternalOnly(threadType)) {
            return false;
        }
        const bool conicalThread = threadUtils.threadIsConical(threadType);
        return (kind == FaceKind::Cone) ? conicalThread : !conicalThread;
    }
    catch (const Base::Exception&) {
        return true;
    }
}

std::vector<int> Thread::getThreadTypeGroupMembers(int threadType) const
{
    try {
        return threadUtils.getThreadTypeGroupMembers(threadType);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

std::vector<int> Thread::getThreadSeriesGroupMembers(int threadType) const
{
    try {
        return threadUtils.getThreadSeriesGroupMembers(threadType);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

std::string Thread::getThreadStandardName(int threadType) const
{
    try {
        return threadUtils.getThreadStandardName(threadType);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

std::vector<double> Thread::getThreadDiameterValues(int threadType) const
{
    try {
        return threadUtils.getThreadDiameterValues(threadType);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

std::vector<std::string> Thread::getThreadDiameterLabels(int threadType) const
{
    try {
        return threadUtils.getThreadDiameterLabels(threadType);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

std::vector<std::string> Thread::getThreadSeriesForSize(int threadType, int sizeIndex) const
{
    try {
        return threadUtils.getThreadSeriesForSize(threadType, sizeIndex);
    }
    catch (const Base::Exception&) {
        return {};
    }
}

std::string Thread::getPitchUnit() const
{
    try {
        return threadUtils.getPitchUnit(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return "mm";
    }
}

std::string Thread::getCustomSizeUnit() const
{
    try {
        return threadUtils.getCustomSizeUnit(ThreadType.getValue());
    }
    catch (const Base::Exception&) {
        return "mm";
    }
}

int Thread::getRTypeVariant(int threadType) const
{
    try {
        return threadUtils.getRTypeVariant(threadType);
    }
    catch (const Base::Exception&) {
        return -1;
    }
}

int Thread::getRTypeBase(int threadType) const
{
    try {
        return threadUtils.getRTypeBase(threadType);
    }
    catch (const Base::Exception&) {
        return -1;
    }
}

int Thread::getDecimalVariant(int threadType) const
{
    try {
        return threadUtils.getDecimalVariant(threadType);
    }
    catch (const Base::Exception&) {
        return -1;
    }
}

int Thread::getDecimalBase(int threadType) const
{
    try {
        return threadUtils.getDecimalBase(threadType);
    }
    catch (const Base::Exception&) {
        return -1;
    }
}

void Thread::updateThreadClasses()
{
    std::vector<std::string> classes {"None"};
    const bool isNone = !ThreadType.isValid()
        || std::string(ThreadType.getValueAsString()) == "None";
    if (!isNone) {
        classes = threadUtils.getThreadClasses(ThreadType.getValue(), IsInternal.getValue());
    }

    if (classes != ThreadClass.getEnumVector()) {
        ThreadClass.setEnums(classes);
    }
    ThreadClass.setReadOnly(isNone);
}

void Thread::updateThreadTypeEnums()
{
    const std::vector<std::string> names = threadUtils.getThreadTypeNameEnums();
    if (names != ThreadTypeName.getEnumVector()) {
        ThreadTypeName.setEnums(names);
    }

    const std::vector<std::string> ids = threadUtils.getThreadTypeEnums();
    if (ids == ThreadType.getEnumVector() || !ThreadType.isValid()) {
        syncThreadTypeName();
        return;
    }

    const std::string savedId = ThreadType.getValueAsString();
    if (std::find(ids.begin(), ids.end(), savedId) == ids.end()) {
        syncThreadTypeName();
        return;
    }

    const std::string savedPitch = ThreadSizePitch.isValid() ? ThreadSizePitch.getValueAsString()
                                                             : std::string();
    ThreadType.setEnums(ids);
    if (!savedPitch.empty() && ThreadSizePitch.isPartOf(savedPitch.c_str())) {
        ThreadSizePitch.setValue(savedPitch.c_str());
    }
    syncThreadTypeName();
}

void Thread::syncThreadTypeName()
{
    if (!ThreadType.isValid()) {
        return;
    }
    const long index = ThreadType.getValue();
    if (index >= 0 && static_cast<size_t>(index) < ThreadTypeName.getEnumVector().size()
        && (!ThreadTypeName.isValid() || ThreadTypeName.getValue() != index)) {
        ThreadTypeName.setValue(index);
    }
}

void Thread::updateThreadDesignation()
{
    std::string designation = "---";
    if (ThreadType.isValid() && ThreadSize.isValid() && ThreadSizePitch.isValid()) {
        const std::string threadClass = ThreadClass.isValid() ? ThreadClass.getValueAsString()
                                                              : "";
        designation = threadUtils.getThreadDesignations(
            ThreadType.getValue(),
            ThreadSize.getValue(),
            ThreadSizePitch.getValue(),
            ThreadDirection.getValue() == 1,
            threadClass,
            getThreadSeriesName(),
            getCustomThreadValues(),
            isThreadTruncated()
        );
    }

    if (designation != ThreadDesignation.getValue()) {
        ThreadDesignation.setValue(designation);
    }
}

std::string Thread::getThreadSeriesName() const
{
    return ThreadSeries.isValid() ? std::string(ThreadSeries.getValueAsString()) : std::string();
}

ThreadUtils::CustomThreadValues Thread::getCustomThreadValues() const
{
    ThreadUtils::CustomThreadValues custom;
    const bool customSize = UseCustomThreadSize.getValue() && allowsCustomSize();
    if ((UseCustomThreadPitch.getValue() || customSize) && allowsCustomPitch()) {
        custom.pitch = CustomThreadPitch.getValue();
    }
    if (customSize) {
        custom.size = CustomThreadSize.getValue();
    }
    return custom;
}

void Thread::updateThreadSeries()
{
    std::vector<std::string> series;
    std::vector<std::string> seriesForSize;
    if (ThreadType.isValid()) {
        series = threadUtils.getThreadSeries(ThreadType.getValue());
        if (ThreadSize.isValid()) {
            seriesForSize
                = threadUtils.getThreadSeriesForSize(ThreadType.getValue(), ThreadSize.getValue());
        }
    }

    const std::string current = getThreadSeriesName();
    if (series != ThreadSeries.getEnumVector()) {
        ThreadSeries.setEnums(series);
    }
    if (series.empty()) {
        return;
    }

    std::string wanted = current;
    if (!seriesForSize.empty()
        && std::find(seriesForSize.begin(), seriesForSize.end(), wanted) == seriesForSize.end()) {
        wanted = seriesForSize.front();
    }
    if (std::find(series.begin(), series.end(), wanted) == series.end()) {
        wanted = series.front();
    }
    if (wanted != getThreadSeriesName()) {
        ThreadSeries.setValue(wanted.c_str());
    }
}

void Thread::updateThreadSizePitches()
{
    if (!ThreadType.isValid() || !ThreadSize.isValid()) {
        ThreadSizePitch.setEnums(std::vector<std::string> {});
        return;
    }
    ThreadSizePitch.setEnums(threadUtils.getThreadPitches(
        ThreadType.getValue(),
        ThreadSize.getValue(),
        getThreadSeriesName()
    ));
    if (ThreadSizePitch.hasEnums()) {
        ThreadSizePitch.setValue(0L);
    }
}

void Thread::updateCustomPropertyStatus()
{
    const bool pitchAllowed = allowsCustomPitch();
    const bool sizeAllowed = allowsCustomSize();
    UseCustomThreadPitch.setReadOnly(!pitchAllowed);
    CustomThreadPitch.setReadOnly(!pitchAllowed);
    UseCustomThreadSize.setReadOnly(!sizeAllowed);
    CustomThreadSize.setReadOnly(!sizeAllowed);
}

void Thread::updateTruncationStatus(bool applyDefault)
{
    const bool allowed = allowsTruncation();
    ThreadTruncated.setReadOnly(!allowed);
    const std::string standard = allowed ? getThreadStandardName(ThreadType.getValue())
                                         : std::string();
    if (applyDefault && allowed && standard != truncationStandard) {
        const bool truncatedDefault = threadUtils.getThreadTruncatedDefault(ThreadType.getValue());
        if (truncatedDefault != ThreadTruncated.getValue()) {
            ThreadTruncated.setValue(truncatedDefault);
        }
    }
    truncationStandard = standard;
}

void Thread::roundCustomThreadSize()
{
    if (!UseCustomThreadSize.getValue() || !allowsCustomSize()) {
        return;
    }
    try {
        const double size = CustomThreadSize.getValue();
        const double rounded = threadUtils.roundCustomThreadSize(ThreadType.getValue(), size);
        if (std::abs(rounded - size) > Precision::Confusion()) {
            CustomThreadSize.setValue(rounded);
        }
    }
    catch (const Base::Exception& e) {
        Base::Console().warning("Thread: %s\n", e.what());
    }
}

void Thread::seedCustomThreadValues()
{
    if (!ThreadType.isValid() || !ThreadSize.isValid()) {
        return;
    }
    try {
        const bool wantsPitch = UseCustomThreadPitch.getValue() || UseCustomThreadSize.getValue();
        if (wantsPitch && CustomThreadPitch.getValue() <= 0.0) {
            const double pitch = threadUtils.getThreadPitch(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadSizePitch.getValue(),
                getThreadSeriesName()
            );
            if (pitch > 0.0) {
                CustomThreadPitch.setValue(pitch);
            }
        }
        if (UseCustomThreadSize.getValue() && CustomThreadSize.getValue() <= 0.0) {
            const auto diameters = threadUtils.getThreadDiameterValues(ThreadType.getValue());
            const long size = ThreadSize.getValue();
            if (size >= 0 && static_cast<size_t>(size) < diameters.size()) {
                CustomThreadSize.setValue(diameters[size]);
            }
        }
    }
    catch (const Base::Exception& e) {
        Base::Console().warning("Thread: %s\n", e.what());
    }
}

void Thread::onChanged(const App::Property* prop)
try {
    if (isRestoring()
        && (prop == &ThreadType || prop == &IsInternal || prop == &ThreadSize
            || prop == &ThreadSeries)) {
        DressUp::onChanged(prop);
        return;
    }

    if (prop == &ThreadType || prop == &IsInternal) {
        std::string type;

        if (ThreadType.isValid()) {
            type = ThreadType.getValueAsString();
            if (prop == &ThreadType) {
                ThreadSize.setEnums(threadUtils.getThreadDiameterLabels(ThreadType.getValue()));
                if (!ThreadSize.isValid() && ThreadSize.hasEnums()) {
                    ThreadSize.setValue(0L);
                }
                updateThreadSeries();
                updateThreadSizePitches();
                updateCustomPropertyStatus();
                updateTruncationStatus(true);
                roundCustomThreadSize();
                syncThreadTypeName();
            }
        }
        else {
            ThreadSize.setEnums(std::vector<std::string> {});
            ThreadSeries.setEnums(std::vector<std::string> {});
            ThreadSizePitch.setEnums(std::vector<std::string> {});
            ThreadClass.setEnums(ThreadUtils::ThreadClass_None_Enums);
            ThreadDesignation.setValue("---");
            DressUp::onChanged(prop);
            return;
        }

        updateThreadClasses();
        if (!allowsLeftHand() && ThreadDirection.isValid() && ThreadDirection.getValue() != 0) {
            ThreadDirection.setValue(0L);
        }
        updateThreadDesignation();
    }
    else if (prop == &ThreadSize) {
        if (!ThreadType.isValid() || !ThreadSize.isValid()) {
            ThreadSizePitch.setEnums(std::vector<std::string> {});
            ThreadDesignation.setValue("---");
            DressUp::onChanged(prop);
            return;
        }
        updateThreadSeries();
        updateThreadSizePitches();
        updateThreadDesignation();
    }
    else if (prop == &ThreadSeries) {
        updateThreadSizePitches();
        updateThreadDesignation();
    }
    else if (prop == &ThreadTypeName) {
        if (!isRestoring() && ThreadTypeName.isValid()) {
            const long index = ThreadTypeName.getValue();
            if (static_cast<size_t>(index) < ThreadType.getEnumVector().size()
                && (!ThreadType.isValid() || ThreadType.getValue() != index)) {
                ThreadType.setValue(index);
            }
        }
    }
    else if (prop == &UseCustomThreadPitch || prop == &UseCustomThreadSize) {
        if (!isRestoring()) {
            seedCustomThreadValues();
            roundCustomThreadSize();
        }
        updateThreadDesignation();
    }
    else if (prop == &CustomThreadPitch || prop == &CustomThreadSize) {
        if (prop == &CustomThreadSize && !isRestoring()) {
            roundCustomThreadSize();
        }
        updateThreadDesignation();
    }
    else if (prop == &ThreadSizePitch || prop == &ThreadDirection || prop == &ThreadClass
             || prop == &ThreadTruncated) {
        updateThreadDesignation();
    }
    else if (prop == &LateralFace || prop == &StartPlane) {
        if (this->testStatus(App::ObjectStatus::Restore)
            || this->testStatus(App::ObjectStatus::Remove) || this->isRestoring()) {
            DressUp::onChanged(prop);
            return;
        }

        App::DocumentObject* faceObj = LateralFace.getValue();

        if (!faceObj) {
            DressUp::onChanged(prop);
            return;
        }

        if (!faceObj->getNameInDocument()) {
            DressUp::onChanged(prop);
            return;
        }

        if (faceObj->isError() || !faceObj->isValid()) {
            DressUp::onChanged(prop);
            return;
        }

        double diameter = 0.0;
        try {
            auto* const res = threadUtils.validateParameters(LateralFace);
            if (res != App::DocumentObject::StdReturn) {
                return;
            }
            diameter = threadUtils.getLateralFaceDiameter(LateralFace, StartPlane);
        }
        catch (const Standard_Failure& e) {
            Base::Console().warning(
                "Thread::onChanged: OCCT exception while calculating diameter: %s\n",
                e.GetMessageString()
            );
            DressUp::onChanged(prop);
            return;
        }
        catch (const Base::Exception& e) {
            Base::Console().warning("Thread::onChanged: Failed to calculate diameter: %s\n", e.what());
            DressUp::onChanged(prop);
            return;
        }

        if (diameter <= 0.0) {
            DressUp::onChanged(prop);
            return;
        }

        Diameter.setValue(diameter);

        Part::TopoShape base;
        try {
            base = getBaseTopoShape();
        }
        catch (const Base::Exception& e) {
            Base::Console().warning("Thread::onChanged: Failed to obtain base shape: %s\n", e.what());
            DressUp::onChanged(prop);
            return;
        }

        if (base.isNull()) {
            DressUp::onChanged(prop);
            return;
        }
        const bool isInternal = threadUtils.isInternalFace(LateralFace, base.getShape());

        IsInternal.setValue(isInternal);

        const ThreadUtils::CustomThreadValues custom = getCustomThreadValues();
        const bool truncated = isThreadTruncated();
        if (custom.size) {
            const double size = IsInternal.getValue()
                ? threadUtils.getMajorDiameterForMinor(
                      ThreadType.getValue(),
                      diameter,
                      *custom.pitch,
                      truncated
                  )
                : diameter;
            if (std::abs(size - CustomThreadSize.getValue()) > Precision::Confusion()) {
                CustomThreadSize.setValue(size);
            }
            DressUp::onChanged(prop);
            return;
        }

        int nearestSize = -1;
        int nearestPitch = -1;
        if (!IsInternal.getValue()) {
            nearestSize = threadUtils.findNearestThreadSize(ThreadType.getValue(), diameter);
        }
        else {
            const auto selection = threadUtils.findNearestMinorThreadSize(
                ThreadType.getValue(),
                diameter,
                getThreadSeriesName(),
                custom.pitch,
                truncated
            );
            if (selection) {
                nearestSize = selection->sizeIndex;
                nearestPitch = selection->pitchIndex;
            }
        }

        const auto sizes = threadUtils.getThreadDiameterValues(ThreadType.getValue());
        if (nearestSize >= 0 && static_cast<size_t>(nearestSize) < sizes.size()
            && nearestSize != ThreadSize.getValue()) {
            ThreadSize.setValue(nearestSize);
        }
        if (nearestPitch >= 0 && ThreadSize.isValid()) {
            const auto pitches = threadUtils.getThreadPitches(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                getThreadSeriesName()
            );
            if (static_cast<size_t>(nearestPitch) < pitches.size()
                && nearestPitch != ThreadSizePitch.getValue()) {
                ThreadSizePitch.setValue(nearestPitch);
            }
        }
    }

    DressUp::onChanged(prop);
}
catch (const Base::Exception& e) {
    Base::Console().warning("Thread::onChanged: %s\n", e.what());
    DressUp::onChanged(prop);
}
catch (const Standard_Failure& e) {
    Base::Console().warning("Thread::onChanged: %s\n", e.GetMessageString());
    DressUp::onChanged(prop);
}
catch (const std::exception& e) {
    Base::Console().warning("Thread::onChanged: %s\n", e.what());
    DressUp::onChanged(prop);
}

Base::Vector3d Thread::guessNormalDirection() const
{
    const Base::Vector3d zDir(0.0, 0.0, 1.0);
    return zDir;
}

std::vector<gp_Pnt> Thread::getThreadLocations() const
{
    try {
        gp_Vec zDir = threadUtils.getThreadZAxis(LateralFace);
        zDir.Normalize();
        return {threadUtils.getThreadStartPoint(LateralFace, gp_Dir(zDir))};
    }
    catch (const Standard_Failure&) {
        return {};
    }
    catch (const Base::Exception&) {
        return {};
    }
}

double Thread::getThreadPitch() const
{
    return threadUtils.getThreadPitch(
        ThreadType.getValue(),
        ThreadSize.getValue(),
        ThreadSizePitch.getValue(),
        getThreadSeriesName(),
        getCustomThreadValues()
    );
}

std::optional<gp_Dir> Thread::getThreadNormal() const
{
    try {
        gp_Vec zDir = threadUtils.getThreadZAxis(LateralFace);
        if (zDir.Magnitude() < Precision::Confusion()) {
            return std::nullopt;
        }
        zDir.Normalize();
        return gp_Dir(zDir);
    }
    catch (const Standard_Failure&) {
        return std::nullopt;
    }
    catch (const Base::Exception&) {
        return std::nullopt;
    }
}

std::optional<gp_Pnt> Thread::getThreadOrigin() const
{
    try {
        gp_Vec zDir = threadUtils.getThreadZAxis(LateralFace);
        zDir.Normalize();
        return threadUtils.getThreadStartPoint(LateralFace, gp_Dir(zDir));
    }
    catch (const Standard_Failure&) {
        return std::nullopt;
    }
    catch (const Base::Exception&) {
        return std::nullopt;
    }
}

}  // namespace PartDesign
