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

#include <gp_Ax1.hxx>
#include <gp_Ax2.hxx>
#include <Mod/Part/App/TopoShapeOpCode.h>

#include "FeatureThread.h"

namespace PartDesign
{
PROPERTY_SOURCE(PartDesign::Thread, PartDesign::DressUp)

Thread::Thread()
{
    addSubType = FeatureAddSub::Additive;

    ADD_PROPERTY_TYPE(
        ThreadType,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread type")
    );
    ThreadType.setEnums(threadManager.getThreadTypeEnums());

    ADD_PROPERTY_TYPE(
        ThreadTypeName,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread type name")
    );
    ThreadTypeName.setEnums(threadManager.getThreadTypeNameEnums());

    ADD_PROPERTY_TYPE(
        ThreadSize,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread size")
    );
    ThreadSize.setEnums(threadManager.getThreadSizeLabels(ThreadType.getValue()));

    ADD_PROPERTY_TYPE(
        ThreadSeries,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Pitch series")
    );
    const auto* threadDef = threadManager.findThreadDefinition(ThreadType.getValue());
    if (threadDef) {
        ThreadSeries.setEnums(threadDef->seriesNames);
    }

    ADD_PROPERTY_TYPE(
        ThreadPitch,
        (0L),
        "Thread",
        App::Prop_None,
        QT_TRANSLATE_NOOP("App::Property", "Thread pitch")
    );
    ThreadPitch.setEnums(threadManager.getThreadPitches(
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
        QT_TRANSLATE_NOOP("App::Property", "Custom thread pitch (overrides ThreadPitch)")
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
        QT_TRANSLATE_NOOP("App::Property", "Thread Designation")
    );

    ADD_PROPERTY_TYPE(
        LateralFace,
        (nullptr),
        "Thread",
        (App::PropertyType)(App::Prop_None),
        QT_TRANSLATE_NOOP("App::Property", "Lateral Face")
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

    updateThreadClasses();
    updateProperties();
    ThreadTruncated.setValue(threadManager.getThreadDefinition(ThreadType).isTruncatedByDefault);
}

Thread::ThreadExtent Thread::resolveThreadExtent()
{
    Part::TopoShape base = getBaseTopoShape();
    base.setTransform(Base::Matrix4D());
    double faceHeight = 0.0;
    double startOffset = 0.0;
    return resolveThreadExtent(base, faceHeight, startOffset);
}

Thread::ThreadExtent Thread::resolveThreadExtent(
    const Part::TopoShape& base,
    double& faceHeight,
    double& startOffset
)
{
    gp_Dir direction(threadUtils.getThreadZAxis(LateralFace));
    gp_Pnt origin = threadUtils.getThreadStartPoint(LateralFace, StartPlane);
    gp_Pnt faceStart = threadUtils.getPointFromFace(LateralFace, direction, false);
    gp_Pnt faceEnd = threadUtils.getPointFromFace(LateralFace, direction, true);
    const double cylinderHeight = faceStart.Distance(faceEnd);
    const double projStart = gp_Vec(faceStart, origin).Dot(gp_Vec(direction));

    faceHeight = cylinderHeight;
    startOffset = projStart;

    std::string method(DepthType.getValueAsString());
    double length = 0.0;

    if (method == "Dimension") {
        double availableLength = cylinderHeight - projStart;
        length = std::min(Depth.getValue(), availableLength);
    }
    else if (method == "UpToFirst") {
        ThreadManager::ThreadInfo threadInfo = threadManager.getThreadInfo(
            ThreadType.getValue(),
            ThreadSize.getValue(),
            ThreadPitch.getValue(),
            getThreadSeriesName(),
            getCustomThreadValues()
        );
        if (threadInfo.definition) {
            double clearance = UseCustomThreadClearance.getValue() ? CustomThreadClearance.getValue()
                                                                   : getThreadClassClearance();
            double radialClearance = clearance / 2.0;
            double majorRadius = threadInfo.majorDiameter / 2.0
                + (IsInternal.getValue() ? radialClearance : -radialClearance);
            length = threadUtils.getUpToFirstLength(LateralFace, StartPlane, base, majorRadius);
        }
    }
    else if (method == "ThroughAll") {
        length = threadUtils.isConicalFace(LateralFace)
            ? gp_Vec(origin, faceEnd).Dot(gp_Vec(direction))
            : cylinderHeight;
    }
    else if (method == "UpToGeometry") {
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

short Thread::mustExecute() const
{
    if (LateralFace.isTouched() || StartPlane.isTouched() || UpToGeometry.isTouched()
        || DepthType.isTouched() || Depth.isTouched() || ThreadType.isTouched()
        || ThreadSize.isTouched() || ThreadSeries.isTouched() || ThreadPitch.isTouched()
        || ThreadClass.isTouched() || ThreadDirection.isTouched()
        || UseCustomThreadClearance.isTouched() || CustomThreadClearance.isTouched()
        || UseCustomThreadPitch.isTouched() || CustomThreadPitch.isTouched()
        || UseCustomThreadSize.isTouched() || CustomThreadSize.isTouched()
        || ThreadTruncated.isTouched() || ModelThread.isTouched() || CosmeticThread.isTouched()) {
        return 1;
    }
    return DressUp::mustExecute();
}

App::DocumentObjectExecReturn* Thread::execute()
{
    AddSubShape.setValue(Part::TopoShape());
    reducedBasePreviewShape = Part::TopoShape();

    try {
        Part::TopoShape base = getBaseTopoShape();
        base.setTransform(Base::Matrix4D());

        bool isThreadEmpty = !LateralFace.getValue();

        if ((!ModelThread.getValue() && !CosmeticThread.getValue()) || isThreadEmpty) {
            this->positionByBaseFeature();
            this->Shape.setValue(base);
            return App::DocumentObject::StdReturn;
        }

        auto* res = threadUtils.validateParameters(LateralFace);
        if (res != App::DocumentObject::StdReturn) {
            Base::Console().error("Failed to create thread:\n%s\n", res->Why.c_str());
            return res;
        }

        IsInternal.setValue(threadUtils.isInternalFace(LateralFace, base.getShape()));
        addSubType = IsInternal.getValue() ? FeatureAddSub::Subtractive : FeatureAddSub::Additive;

        double diameter = threadUtils.getLateralFaceDiameter(LateralFace, StartPlane);
        Diameter.setValue(diameter);

        const std::string series = getThreadSeriesName();
        const CustomThreadValues custom = getCustomThreadValues();
        const bool isTruncated = isThreadTruncated();

        bool hasSizeMismatch = false;
        bool hasPitchMismatch = false;
        double definedDiameter = 0.0;
        if (custom.size) {
            ThreadManager::ThreadInfo threadInfo = threadManager.getThreadInfo(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadPitch.getValue(),
                series,
                custom
            );
            if (!threadInfo.definition) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: No thread definition selected")
                );
            }
            definedDiameter
                = threadManager.getSupportDiameter(threadInfo, IsInternal.getValue(), isTruncated);
        }
        else if (!IsInternal.getValue()) {
            std::vector<double> diameters = threadManager.getThreadSizeValues(ThreadType.getValue());
            int nearestSize = threadManager.findNearestThreadSize(ThreadType.getValue(), diameter);
            if (nearestSize < 0 || nearestSize >= static_cast<int>(diameters.size())) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: Thread size index out of definition range"
                ));
            }
            definedDiameter = diameters[nearestSize];
            hasSizeMismatch = nearestSize != ThreadSize.getValue();
            if (hasSizeMismatch) {
                const int selectedSize = ThreadSize.getValue();
                if (selectedSize >= 0 && selectedSize < static_cast<int>(diameters.size())
                    && std::abs(diameters[selectedSize] - diameter) <= supportDiameterTolerance) {
                    hasSizeMismatch = false;
                }
            }
        }
        else {
            auto threadInfo = threadManager.findNearestMinorThreadSize(
                ThreadType.getValue(),
                diameter,
                series,
                custom.pitch,
                isTruncated
            );
            if (!threadInfo.definition || threadInfo.sizeIndex < 0) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: No thread definition found for the selected type"
                ));
            }
            definedDiameter = threadInfo.minorDiameter;
            hasSizeMismatch = threadInfo.sizeIndex != ThreadSize.getValue();
            hasPitchMismatch = !custom.pitch && threadInfo.pitchIndex != ThreadPitch.getValue();
        }

        if (ModelThread.getValue() && !threadUtils.isConicalFace(LateralFace)
            && (hasSizeMismatch || hasPitchMismatch
                || std::abs(diameter - definedDiameter) > supportDiameterTolerance)) {
            std::string msg = std::string("Thread error: Selected ")
                + (IsInternal.getValue() ? "internal" : "external")
                + " thread does not match the support diameter "
                + ThreadManager::formatTrimmedDecimal(diameter, 7) + " mm.";
            ThreadManager::ThreadInfo threadInfo = threadManager.getThreadInfo(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadPitch.getValue(),
                series,
                custom
            );
            if (threadInfo.definition) {
                double supportDiameter
                    = threadManager.getSupportDiameter(threadInfo, IsInternal.getValue(), isTruncated);
                msg += " Try " + ThreadManager::formatTrimmedDecimal(supportDiameter, 7) + " mm.";
            }
            return new App::DocumentObjectExecReturn(msg.c_str());
        }

        const double conicalAngle = threadUtils.getConicalAngle(LateralFace);

        double cylinderHeight = 0.0;
        double projStart = 0.0;

        ThreadExtent extent = resolveThreadExtent(base, cylinderHeight, projStart);
        gp_Pnt startPoint = extent.origin;
        const double length = extent.length;

        gp_Vec zDir(extent.direction);
        gp_Vec xDir = threadUtils.computePerpendicular(zDir);
        gp_Dir axisDir(zDir);
        gp_Pnt faceStart = threadUtils.getPointFromFace(LateralFace, axisDir, false);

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

            bool isConicalSupport = threadUtils.isConicalFace(LateralFace);
            const double faceSlope = isConicalSupport ? std::tan(conicalAngle) : 0.0;
            double supportEndRadius = diameter / 2.0 + length * faceSlope;
            if (!std::isfinite(supportEndRadius) || supportEndRadius <= Precision::Confusion()) {
                throw Base::ValueError(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Requested depth reaches the cone apex or has an invalid support radius")
                );
            }
            ThreadManager::ThreadInfo threadInfo = threadManager.getThreadInfo(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                ThreadPitch.getValue(),
                series,
                custom
            );
            if (!threadInfo.definition) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: No thread definition selected")
                );
            }
            double supportDiameter = diameter;
            if (!IsInternal.getValue()) {
                supportDiameter = threadManager.getMinorDiameter(
                    ThreadType.getValue(),
                    ThreadSize.getValue(),
                    ThreadPitch.getValue(),
                    series,
                    custom
                );
            }
            ThreadUtils::ThreadParameters params;
            params.threadInfo = threadInfo;
            params.isInternal = IsInternal.getValue();
            params.isTruncated = isTruncated;
            params.clearance = (UseCustomThreadClearance.getValue() ? CustomThreadClearance.getValue()
                                                                    : getThreadClassClearance())
                / 2.0;
            params.usefulLength = usefulThreadLength;
            params.faceSlope = faceSlope;
            threadUtils.getThreadEndTrims(params, supportDiameter, true);
            std::string depthType(DepthType.getValueAsString());
            bool hasInternalLimit = IsInternal.getValue()
                && (depthType == "Dimension" || depthType == "ThroughAll");
            bool isTrimLimited = depthType == "Dimension" || depthType == "ThroughAll";
            double trimmingStart = 0.0;
            double trimmingEnd = length;
            if (isTrimLimited) {
                trimmingStart = std::max(trimmingStart, -projStart);
                trimmingEnd = std::min(trimmingEnd, cylinderHeight - projStart);
            }
            if (trimmingEnd - trimmingStart <= Precision::Confusion()) {
                throw Base::ValueError(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: Thread depth does not overlap the selected face"
                ));
            }
            double entranceExtension = hasInternalLimit && !StartPlane.getValue() ? selectedPitch
                                                                                  : 0.0;
            double generatedThreadLength = usefulThreadLength + params.nearTrim + params.farTrim
                + entranceExtension;

            if (!IsInternal.getValue()) {
                double majorDiameter = diameter + 2.0 * trimmingStart * faceSlope;
                double minorDiameter = supportDiameter + 2.0 * trimmingStart * faceSlope;

                base = threadUtils.cutExternalBase(
                    base,
                    LateralFace,
                    majorDiameter,
                    minorDiameter,
                    trimmingEnd - trimmingStart,
                    startPoint.Translated(zDir * trimmingStart)
                );
            }

            gp_Ax2 axis(gp_Pnt(0.0, 0.0, 0.0), gp_Dir(zDir), gp_Dir(xDir));
            TopoDS_Shape thread = threadUtils.makeThread(
                axis,
                generatedThreadLength,
                ThreadDirection.getValue(),
                params
            );

            gp_Vec zDirUnit = zDir;
            zDirUnit.Normalize();
            gp_Pnt bottomPoint = startPoint.Translated(
                zDirUnit * (usefulThreadLength + params.farTrim)
            );

            double projBottom = gp_Vec(faceStart, bottomPoint).Dot(gp_Vec(axisDir));

            if (projBottom
                > cylinderHeight - selectedPitch + params.farTrim + Precision::Confusion()) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Thread error: Thread bottom point is below the base of the cylinder face"
                ));
            }

            gp_Trsf translation;
            translation.SetTranslation(gp_Pnt(0.0, 0.0, 0.0), bottomPoint);
            TopLoc_Location locTrans(translation);
            thread.Move(locTrans);

            if (thread.IsNull()) {
                return new App::DocumentObjectExecReturn(
                    QT_TRANSLATE_NOOP("Exception", "Thread error: Resulting shape is empty")
                );
            }

            thread = threadUtils.trimThreadEnds(
                thread,
                gp_Ax1(startPoint, gp_Dir(zDirUnit)),
                trimmingStart,
                trimmingEnd,
                selectedPitch
            );

            Part::TopoShape protoThread(thread);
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

            Part::TopoShape boolOp;
            boolOp.makeElementBoolean(maker, {base, protoThread}, nullptr, FuzzyTolerance.getValue());
            boolOp = getSolid(boolOp);
            boolOp = refineShapeIfActive(boolOp);
            if (!isSingleSolidRuleSatisfied(boolOp.getShape())) {
                return new App::DocumentObjectExecReturn(QT_TRANSLATE_NOOP(
                    "Exception",
                    "Result has multiple solids: enable 'Allow Compound' in the active body."
                ));
            }

            if (!IsInternal.getValue()) {
                reducedBasePreviewShape = base;
            }
            this->Shape.setValue(boolOp);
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
}

const Part::TopoShape& Thread::getPreviewBaseShape() const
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
    std::vector<std::string> names = threadManager.getThreadTypeNameEnums();
    if (names != ThreadTypeName.getEnumVector()) {
        ThreadTypeName.setEnums(names);
    }

    std::vector<std::string> ids = threadManager.getThreadTypeEnums();
    if (ids != ThreadType.getEnumVector()) {
        std::string savedPitch = ThreadPitch.isValid() ? ThreadPitch.getValueAsString()
                                                       : std::string();
        ThreadType.setEnums(ids);
        ThreadPitch.setValue(savedPitch.c_str());
    }
    updateThreadTypeName();

    if (ThreadType.isValid() && ThreadSize.isValid()) {
        auto labels = threadManager.getThreadSizeLabels(ThreadType.getValue());
        auto saved = ThreadSize.getEnumVector();
        if (labels != saved && labels.size() == saved.size()) {
            long index = ThreadSize.getValue();
            ThreadSize.setEnums(labels);
            ThreadSize.setValue(index);
        }
    }

    const ThreadDefinition& threadDefinition = threadManager.getThreadDefinition(ThreadType);

    if (!threadDefinition.id.empty()) {
        const auto& series = threadDefinition.seriesNames;
        if (series != ThreadSeries.getEnumVector()) {
            std::string pitch = ThreadPitch.isValid() ? ThreadPitch.getValueAsString()
                                                      : std::string();
            ThreadSeries.setEnums(series);
            ThreadPitch.setValue(pitch.c_str());
        }
    }

    updateThreadClasses();
    updateProperties();
    updateThreadDesignation();
    DressUp::onDocumentRestored();
}

bool Thread::isThreadTruncated() const
{
    return ThreadTruncated.getValue() && !ThreadTruncated.isReadOnly();
}

bool Thread::threadTypeMatchesFace(int threadType) const
{
    if (!LateralFace.getValue()) {
        return true;
    }

    bool isConical = threadUtils.isConicalFace(LateralFace);

    const auto* def = threadManager.findThreadDefinition(threadType);
    if (!def) {
        return true;
    }
    if (!IsInternal.getValue() && def->isInternalOnly) {
        return false;
    }
    if (IsInternal.getValue() && def->isExternalOnly) {
        return false;
    }
    return isConical == def->isConical;
}

void Thread::updateThreadClasses()
{
    bool isNone = !ThreadType.isValid() || std::string(ThreadType.getValueAsString()) == "None";
    std::vector<std::string> classes;
    if (!isNone) {
        classes = threadManager.getThreadClasses(ThreadType.getValue(), IsInternal.getValue());
    }

    if (classes.empty()) {
        const auto& current = ThreadClass.getEnumVector();
        if (current.size() != 1 || current.front() != "None") {
            ThreadClass.setEnums(ThreadUtils::ThreadClass_None_Enums);
        }
        ThreadClass.setReadOnly(true);
        return;
    }

    if (classes != ThreadClass.getEnumVector()) {
        ThreadClass.setEnums(classes);
    }
    ThreadClass.setReadOnly(classes.size() <= 1);
}

void Thread::updateThreadTypeName()
{
    if (!ThreadType.isValid()) {
        return;
    }
    long index = ThreadType.getValue();
    if (index >= 0 && static_cast<size_t>(index) < ThreadTypeName.getEnumVector().size()
        && (!ThreadTypeName.isValid() || ThreadTypeName.getValue() != index)) {
        ThreadTypeName.setValue(index);
    }
}

void Thread::updateThreadDesignation()
{
    std::string threadClass = ThreadClass.isValid() ? ThreadClass.getValueAsString() : "";
    ThreadManager::ThreadInfo threadInfo = threadManager.getThreadInfo(
        ThreadType.getValue(),
        ThreadSize.getValue(),
        ThreadPitch.getValue(),
        getThreadSeriesName(),
        getCustomThreadValues()
    );
    std::string designation = threadManager.getThreadDesignations(
        threadInfo,
        ThreadDirection.getValue() == 1,
        threadClass,
        isThreadTruncated()
    );

    if (designation != ThreadDesignation.getValue()) {
        ThreadDesignation.setValue(designation);
    }
}

std::string Thread::getThreadSeriesName() const
{
    return ThreadSeries.isValid() ? std::string(ThreadSeries.getValueAsString()) : std::string();
}

double Thread::getThreadClassClearance() const
{
    return threadManager.getThreadClassClearance(getThreadPitch(), ThreadClass);
}

CustomThreadValues Thread::getCustomThreadValues() const
{
    CustomThreadValues custom;
    bool hasCustomSize = UseCustomThreadSize.getValue() && !CustomThreadSize.isReadOnly();
    if ((UseCustomThreadPitch.getValue() || hasCustomSize) && !CustomThreadPitch.isReadOnly()) {
        custom.pitch = CustomThreadPitch.getValue();
    }
    if (hasCustomSize) {
        custom.size = CustomThreadSize.getValue();
    }
    return custom;
}

void Thread::updateThreadSeries()
{
    std::vector<std::string> series;
    std::vector<std::string> seriesForSize;
    if (ThreadType.isValid()) {
        if (const auto* def = threadManager.findThreadDefinition(ThreadType.getValue())) {
            series = def->seriesNames;
        }
        if (ThreadSize.isValid()) {
            seriesForSize
                = threadManager.getThreadSeriesForSize(ThreadType.getValue(), ThreadSize.getValue());
        }
    }

    std::string current = getThreadSeriesName();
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

void Thread::updateThreadPitches()
{
    std::vector<std::string> pitches;
    if (ThreadType.isValid() && ThreadSize.isValid()) {
        pitches = threadManager.getThreadPitches(
            ThreadType.getValue(),
            ThreadSize.getValue(),
            getThreadSeriesName()
        );
    }
    ThreadPitch.setEnums(pitches);
    if (ThreadPitch.hasEnums()) {
        ThreadPitch.setValue(0L);
    }
}

void Thread::updateProperties()
{
    const ThreadDefinition& threadDefinition = threadManager.getThreadDefinition(ThreadType);
    bool isPitchAllowed = threadDefinition.hasCustomPitch;
    bool isSizeAllowed = isPitchAllowed && threadDefinition.hasCustomSize;
    ThreadPitch.setReadOnly(!threadDefinition.isPitchSelectable);
    ThreadDirection.setReadOnly(!threadDefinition.hasLeftHand);
    UseCustomThreadPitch.setReadOnly(!isPitchAllowed);
    CustomThreadPitch.setReadOnly(!isPitchAllowed);
    UseCustomThreadSize.setReadOnly(!isSizeAllowed);
    CustomThreadSize.setReadOnly(!isSizeAllowed);
    ThreadTruncated.setReadOnly(!threadDefinition.canTruncate());
}

void Thread::roundCustomThreadSize()
{
    if (!UseCustomThreadSize.getValue() || CustomThreadSize.isReadOnly()) {
        return;
    }
    double size = CustomThreadSize.getValue();
    double rounded = threadManager.roundCustomThreadSize(ThreadType.getValue(), size);
    if (std::abs(rounded - size) > Precision::Confusion()) {
        CustomThreadSize.setValue(rounded);
    }
}

void Thread::initCustomThreadValues()
{
    if (!ThreadType.isValid() || !ThreadSize.isValid()) {
        return;
    }
    bool hasCustomPitch = UseCustomThreadPitch.getValue() || UseCustomThreadSize.getValue();
    if (hasCustomPitch && CustomThreadPitch.getValue() <= 0.0) {
        auto threadInfo = threadManager.getThreadInfo(
            ThreadType.getValue(),
            ThreadSize.getValue(),
            ThreadPitch.getValue(),
            getThreadSeriesName(),
            {}
        );
        if (threadInfo.definition && threadInfo.pitch > 0.0) {
            CustomThreadPitch.setValue(threadInfo.pitch);
        }
    }
    if (UseCustomThreadSize.getValue() && CustomThreadSize.getValue() <= 0.0) {
        auto diameters = threadManager.getThreadSizeValues(ThreadType.getValue());
        long size = ThreadSize.getValue();
        if (size >= 0 && static_cast<size_t>(size) < diameters.size()) {
            CustomThreadSize.setValue(diameters[size]);
        }
    }
}

void Thread::onChanged(const App::Property* prop)
{
    if (isRestoring()
        && (prop == &ThreadType || prop == &IsInternal || prop == &ThreadSize
            || prop == &ThreadSeries)) {
        DressUp::onChanged(prop);
        return;
    }

    if (prop == &ThreadType || prop == &IsInternal) {
        if (ThreadType.isValid()) {
            if (prop == &ThreadType) {
                ThreadSize.setEnums(threadManager.getThreadSizeLabels(ThreadType.getValue()));
                if (!ThreadSize.isValid() && ThreadSize.hasEnums()) {
                    ThreadSize.setValue(0L);
                }
                updateThreadSeries();
                updateThreadPitches();
                updateProperties();
                ThreadTruncated.setValue(
                    threadManager.getThreadDefinition(ThreadType).isTruncatedByDefault
                );
                roundCustomThreadSize();
                updateThreadTypeName();
            }

            updateThreadClasses();
            if (ThreadDirection.isReadOnly() && ThreadDirection.isValid()
                && ThreadDirection.getValue() != 0) {
                ThreadDirection.setValue(0L);
            }
            updateThreadDesignation();
        }
        else {
            std::vector<std::string> emptySizes;
            ThreadSize.setEnums(emptySizes);
            updateThreadSeries();
            updateThreadPitches();
            updateThreadClasses();
            updateProperties();
            updateThreadDesignation();
        }
    }
    else if (prop == &ThreadSize) {
        if (ThreadType.isValid() && ThreadSize.isValid()) {
            updateThreadSeries();
        }
        updateThreadPitches();
        updateThreadDesignation();
    }
    else if (prop == &ThreadSeries) {
        updateThreadPitches();
        updateThreadDesignation();
    }
    else if (prop == &ThreadTypeName) {
        if (!isRestoring() && ThreadTypeName.isValid()) {
            long index = ThreadTypeName.getValue();
            if (static_cast<size_t>(index) < ThreadType.getEnumVector().size()
                && (!ThreadType.isValid() || ThreadType.getValue() != index)) {
                ThreadType.setValue(index);
            }
        }
    }
    else if (prop == &UseCustomThreadPitch || prop == &UseCustomThreadSize) {
        if (!isRestoring()) {
            initCustomThreadValues();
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
    else if (
        prop == &ThreadPitch || prop == &ThreadDirection || prop == &ThreadClass
        || prop == &ThreadTruncated
    ) {
        updateThreadDesignation();
    }
    else if (prop == &LateralFace || prop == &StartPlane) {
        App::DocumentObject* faceObj = LateralFace.getValue();
        if (isRestoring() || isRemoving() || !faceObj || !faceObj->getNameInDocument()) {
            DressUp::onChanged(prop);
            return;
        }

        if (auto* res = threadUtils.validateParameters(LateralFace);
            res != App::DocumentObject::StdReturn) {
            delete res;
            DressUp::onChanged(prop);
            return;
        }

        double diameter = threadUtils.getLateralFaceDiameter(LateralFace, StartPlane);
        if (diameter <= 0.0) {
            DressUp::onChanged(prop);
            return;
        }

        Diameter.setValue(diameter);

        Part::TopoShape base = getBaseTopoShape(true);
        if (base.isNull()) {
            DressUp::onChanged(prop);
            return;
        }
        bool isInternal = threadUtils.isInternalFace(LateralFace, base.getShape());

        IsInternal.setValue(isInternal);

        const CustomThreadValues custom = getCustomThreadValues();
        const bool isTruncated = isThreadTruncated();
        if (custom.size) {
            double size = IsInternal.getValue() ? threadManager.getMajorDiameterForMinor(
                                                      ThreadType.getValue(),
                                                      diameter,
                                                      custom.pitch.value_or(0.0),
                                                      isTruncated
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
            nearestSize = threadManager.findNearestThreadSize(ThreadType.getValue(), diameter);
        }
        else {
            auto threadInfo = threadManager.findNearestMinorThreadSize(
                ThreadType.getValue(),
                diameter,
                getThreadSeriesName(),
                custom.pitch,
                isTruncated
            );
            if (threadInfo.definition) {
                nearestSize = threadInfo.sizeIndex;
                nearestPitch = threadInfo.pitchIndex;
            }
        }

        auto sizes = threadManager.getThreadSizeValues(ThreadType.getValue());
        if (nearestSize >= 0 && static_cast<size_t>(nearestSize) < sizes.size()
            && nearestSize != ThreadSize.getValue()) {
            ThreadSize.setValue(nearestSize);
        }
        if (nearestPitch >= 0 && ThreadSize.isValid()) {
            auto pitches = threadManager.getThreadPitches(
                ThreadType.getValue(),
                ThreadSize.getValue(),
                getThreadSeriesName()
            );
            if (static_cast<size_t>(nearestPitch) < pitches.size()
                && nearestPitch != ThreadPitch.getValue()) {
                ThreadPitch.setValue(nearestPitch);
            }
        }
    }

    DressUp::onChanged(prop);
}

double Thread::getThreadPitch() const
{
    return threadManager.getThreadPitch(
        ThreadType.getValue(),
        ThreadSize.getValue(),
        ThreadPitch.getValue(),
        getThreadSeriesName(),
        getCustomThreadValues()
    );
}

gp_Dir Thread::getThreadNormal() const
{
    gp_Vec zDir = threadUtils.getThreadZAxis(LateralFace, false);
    if (zDir.Magnitude() < Precision::Confusion()) {
        return gp_Dir(0.0, 0.0, 1.0);
    }
    return gp_Dir(zDir);
}

}  // namespace PartDesign
