// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *   Copyright (c) 2026 Boyer Pierre-Louis <pierrelouis.boyer@gmail.com>    *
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

#include <QTimer>
#include <QVBoxLayout>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>
#include <gp_Vec.hxx>
#include <Precision.hxx>
#include <format>

#include <QComboBox>
#include <QStandardItemModel>

#include <App/Document.h>
#include <App/DocumentObject.h>
#include <Base/Console.h>
#include <Base/Tools.h>
#include <Gui/Command.h>
#include <Gui/Application.h>
#include <Gui/Macro.h>
#include <Gui/PointMarkers.h>
#include <Gui/Inventor/MarkerBitmaps.h>
#include "PatternInstanceControls.h"
#include <Standard_Failure.hxx>

#include <Mod/Part/App/PolarPatternExtension.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/Part/App/Tools.h>

#include "PatternParametersWidget.h"
#include "PatternCircularParametersWidget.h"
#include "PatternPathParametersWidget.h"
#include "PatternPointParametersWidget.h"
#include "TaskPatternParameters.h"

#include "Mod/Part/App/PointPatternExtension.h"

using namespace PartGui;

namespace
{
std::string patternReferenceCommand(
    const App::DocumentObject* object,
    const std::vector<std::string>& subnames
)
{
    if (!object && subnames.empty()) {
        return "None";
    }
    std::string command = "(";
    command += object ? Gui::Command::getObjectCmd(object) : "None";
    command += ", [";
    for (const auto& subname : subnames) {
        command += Base::Tools::quoted(Base::Tools::escapeEncodeString(subname)) + ", ";
    }
    return command + "])";
}
}  // namespace

TaskPatternParameters::TaskPatternParameters() = default;

TaskPatternParameters::~TaskPatternParameters() = default;

void TaskPatternParameters::setupPatternParameterUI(
    QWidget* parent,
    QWidget* firstPlaceholder,
    QWidget* secondPlaceholder,
    Gui::View3DInventorViewer* viewer,
    QObject* signalContext
)
{
    auto* pattern = getPatternObject();
    if (!pattern) {
        return;
    }

    auto* linear = pattern->getExtension<Part::LinearPatternExtension>();
    auto* polar = pattern->getExtension<Part::PolarPatternExtension>();
    if (!linear && !polar) {
        Base::Console().warning(
            "Pattern task panel property binding failed. Unsupported pattern object.\n"
        );
        return;
    }

    PartGui::PatternType type = linear ? PartGui::PatternType::Linear : PartGui::PatternType::Polar;

    parametersWidget = new PartGui::PatternParametersWidget(type, viewer, parent);
    auto* placeholderLayout = new QVBoxLayout(firstPlaceholder);
    placeholderLayout->setContentsMargins(0, 0, 0, 0);
    placeholderLayout->addWidget(parametersWidget);
    firstPlaceholder->setLayout(placeholderLayout);

    fillDirectionCombo(parametersWidget->dirLinks, Part::LinearPatternDirection::First);
    QObject::connect(
        parametersWidget,
        &PartGui::PatternParametersWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            activeDirectionWidget = parametersWidget;
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        parametersWidget,
        &PartGui::PatternParametersWidget::parametersChanged,
        signalContext,
        [this]() { onPatternParametersChanged(); }
    );

    if (linear) {
        parametersWidget2 = new PartGui::PatternParametersWidget(type, viewer, parent);
        auto* placeholderLayout2 = new QVBoxLayout(secondPlaceholder);
        placeholderLayout2->setContentsMargins(0, 0, 0, 0);
        placeholderLayout2->addWidget(parametersWidget2);
        secondPlaceholder->setLayout(placeholderLayout2);

        fillDirectionCombo(parametersWidget2->dirLinks, Part::LinearPatternDirection::Second);
        QObject::connect(
            parametersWidget2,
            &PartGui::PatternParametersWidget::requestReferenceSelection,
            signalContext,
            [this]() {
                activeDirectionWidget = parametersWidget2;
                onReferenceSelectionRequested();
            }
        );
        QObject::connect(
            parametersWidget2,
            &PartGui::PatternParametersWidget::parametersChanged,
            signalContext,
            [this]() { onPatternParametersChanged(); }
        );
        parametersWidget2->setTitle(tr("Direction 2"));
        parametersWidget2->setCheckable(true);
    }

    bindPatternProperties();

    setupUpdateViewTimer(signalContext);
}

void TaskPatternParameters::setupCircularPatternParameterUI(
    QWidget* parent,
    QWidget* placeholder,
    QObject* signalContext,
    App::PropertyLinkSub* axis,
    App::PropertyLength* radialDistance,
    App::PropertyLength* tangentialDistance,
    App::PropertyIntegerConstraint* numberCircles,
    App::PropertyIntegerConstraint* symmetry,
    App::PropertyBool* startAtShape,
    App::PropertyLinkSub* binormalAxis,
    App::PropertyBool* flipBinormalAxis
)
{
    circularParametersWidget = new PatternCircularParametersWidget(parent);
    auto* layout = new QVBoxLayout(placeholder);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(circularParametersWidget);

    fillDirectionCombo(
        circularParametersWidget->getAxisWidget()->dirLinks,
        Part::LinearPatternDirection::First
    );
    fillDirectionCombo(
        circularParametersWidget->getBinormalAxisWidget()->dirLinks,
        Part::LinearPatternDirection::First
    );
    circularParametersWidget->bindProperties(
        axis,
        radialDistance,
        tangentialDistance,
        numberCircles,
        symmetry,
        startAtShape,
        binormalAxis,
        flipBinormalAxis
    );

    QObject::connect(
        circularParametersWidget->getAxisWidget(),
        &PartGui::PatternReferenceWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            activeDirectionWidget = circularParametersWidget->getAxisWidget();
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        circularParametersWidget->getBinormalAxisWidget(),
        &PartGui::PatternReferenceWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            activeDirectionWidget = circularParametersWidget->getBinormalAxisWidget();
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        circularParametersWidget->getAxisWidget(),
        &PartGui::PatternReferenceWidget::parametersChanged,
        signalContext,
        [this]() { onPatternParametersChanged(); }
    );
    QObject::connect(
        circularParametersWidget->getBinormalAxisWidget(),
        &PartGui::PatternReferenceWidget::parametersChanged,
        signalContext,
        [this]() { onPatternParametersChanged(); }
    );

    setupUpdateViewTimer(signalContext);
}

void TaskPatternParameters::setupPathPatternParameterUI(
    QWidget* parent,
    QWidget* placeholder,
    QObject* signalContext,
    App::PropertyLinkSub* path,
    App::PropertyIntegerConstraint* count,
    App::PropertyEnumeration* spacingMode,
    App::PropertyLength* spacing,
    App::PropertyLength* startOffset,
    App::PropertyLength* endOffset,
    App::PropertyDistance* cyclicOffset,
    App::PropertyBool* reversePath,
    App::PropertyBool* align,
    App::PropertyLinkSub* tangentAxis,
    App::PropertyBool* flipTangentAxis,
    App::PropertyLinkSub* verticalAxis,
    App::PropertyBool* flipVerticalAxis,
    App::PropertyInteger* originPointIndex,
    App::PropertyBool* relativeToFirst
)
{
    pathParametersWidget = new PatternPathParametersWidget(parent);
    auto* layout = new QVBoxLayout(placeholder);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(pathParametersWidget);
    setupReferenceCombo(pathParametersWidget->referenceCombo(), signalContext);

    fillDirectionCombo(
        pathParametersWidget->getTangentAxisWidget()->dirLinks,
        Part::LinearPatternDirection::First,
        true
    );
    fillDirectionCombo(
        pathParametersWidget->getVerticalAxisWidget()->dirLinks,
        Part::LinearPatternDirection::Second,
        true
    );

    pathParametersWidget->bindProperties(
        path,
        count,
        spacingMode,
        spacing,
        startOffset,
        endOffset,
        cyclicOffset,
        reversePath,
        align,
        tangentAxis,
        flipTangentAxis,
        verticalAxis,
        flipVerticalAxis,
        originPointIndex,
        relativeToFirst
    );

    QObject::connect(
        pathParametersWidget->getPathWidget(),
        &PartGui::PatternReferenceWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            if (pendingReference) {
                cancelPatternSelection();
                updateReferenceCombo();
            }
            activeDirectionWidget = pathParametersWidget->getPathWidget();
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        pathParametersWidget->getTangentAxisWidget(),
        &PartGui::PatternReferenceWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            if (pendingReference) {
                cancelPatternSelection();
                updateReferenceCombo();
            }
            activeDirectionWidget = pathParametersWidget->getTangentAxisWidget();
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        pathParametersWidget->getVerticalAxisWidget(),
        &PartGui::PatternReferenceWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            if (pendingReference) {
                cancelPatternSelection();
                updateReferenceCombo();
            }
            activeDirectionWidget = pathParametersWidget->getVerticalAxisWidget();
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        pathParametersWidget->getPathWidget(),
        &PartGui::PatternReferenceWidget::parametersChanged,
        signalContext,
        [this]() { onPatternParametersChanged(); }
    );

    setupUpdateViewTimer(signalContext);
}

void TaskPatternParameters::setupPointPatternParameterUI(
    QWidget* parent,
    QWidget* placeholder,
    QObject* signalContext,
    App::PropertyLinkSub* pointObject,
    App::PropertyBool* relativeToFirst,
    App::PropertyInteger* originPointIndex,
    App::PropertyBool* distanceBasedIndex
)
{
    pointParametersWidget = new PatternPointParametersWidget(parent);
    auto* layout = new QVBoxLayout(placeholder);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(pointParametersWidget);
    setupReferenceCombo(pointParametersWidget->referenceCombo(), signalContext);
    pointParametersWidget
        ->bindProperty(pointObject, relativeToFirst, originPointIndex, distanceBasedIndex);

    QObject::connect(
        pointParametersWidget,
        &PatternPointParametersWidget::requestReferenceSelection,
        signalContext,
        [this]() {
            if (pendingReference) {
                cancelPatternSelection();
                updateReferenceCombo();
            }
            activeDirectionWidget = pointParametersWidget;
            onReferenceSelectionRequested();
        }
    );
    QObject::connect(
        pointParametersWidget,
        &PatternPointParametersWidget::parametersChanged,
        signalContext,
        [this]() { onPatternParametersChanged(); }
    );

    setupUpdateViewTimer(signalContext);
}

void TaskPatternParameters::bindPatternProperties()
{
    auto* pattern = getPatternObject();
    if (!pattern) {
        return;
    }

    if (auto* linear = pattern->getExtension<Part::LinearPatternExtension>()) {
        parametersWidget->bindProperties(
            &linear->Direction,
            &linear->Reversed,
            &linear->Mode,
            &linear->Length,
            &linear->Offset,
            &linear->Spacings,
            &linear->SpacingPattern,
            &linear->Occurrences,
            pattern
        );
        parametersWidget2->bindProperties(
            &linear->Direction2,
            &linear->Reversed2,
            &linear->Mode2,
            &linear->Length2,
            &linear->Offset2,
            &linear->Spacings2,
            &linear->SpacingPattern2,
            &linear->Occurrences2,
            pattern
        );
        return;
    }

    if (auto* polar = pattern->getExtension<Part::PolarPatternExtension>()) {
        parametersWidget->bindProperties(
            &polar->Axis,
            &polar->Reversed,
            &polar->Mode,
            &polar->Angle,
            &polar->Offset,
            &polar->Spacings,
            &polar->SpacingPattern,
            &polar->Occurrences,
            pattern
        );
        return;
    }

    Base::Console().warning(
        "Pattern task panel property binding failed. Unsupported pattern object.\n"
    );
}

void TaskPatternParameters::updateReferenceMarkers(
    Gui::View3DInventorViewer* viewer,
    const Base::Matrix4D& location,
    PatternInstanceControls* controls
)
{
    auto* pattern = getPatternObject();
    auto* extension = pattern ? pattern->getExtension<Part::PatternReferenceExtension>() : nullptr;
    if (controls) {
        controls->setMarkerPositions({});
    }
    if (!viewer || !extension) {
        markers.reset();
        return;
    }

    // An incomplete path or reference is normal while the task is being edited.
    std::optional<Part::PatternReferenceExtension::Positions> positions;
    try {
        positions = extension->getReferencePositions();
    }
    catch (const Base::Exception&) {
    }
    catch (const Standard_Failure&) {
    }
    if (!positions) {
        markers.reset();
        return;
    }
    if (!markers) {
        markers = std::make_unique<Gui::PointMarkers>(viewer);
    }
    using Gui::Inventor::MarkerBitmaps;
    const auto target = location * positions->target;
    const auto reference = location * positions->reference;
    markers->setMarkers({
        {target, SbColor(0, 1, 0), MarkerBitmaps::getMarkerIndex("PLUS", 15)},
        {reference, SbColor(1, 1, 0), MarkerBitmaps::getMarkerIndex("SQUARE_LINE", 20)},
    });
    if (controls) {
        controls->setMarkerPositions({target, reference});
    }
}

bool TaskPatternParameters::patternUsesFeatures() const
{
    return false;
}

void TaskPatternParameters::setupReferenceCombo(QComboBox* combo, QObject* context)
{
    using Type = Part::PatternReferenceExtension::ReferenceType;
    referenceCombo = combo;
    updateReferenceCombo();
    QObject::connect(combo, &QComboBox::activated, context, [this](int index) {
        auto* extension = getPatternObject()->getExtension<Part::PatternReferenceExtension>();
        if (!referenceCombo->itemData(index).isValid()) {
            cancelPatternSelection();
            updateReferenceCombo();
            return;
        }
        auto type = static_cast<Type>(referenceCombo->itemData(index).toInt());
        cancelPatternSelection();
        if (type == Type::Reference || type == Type::Solid || type == Type::Feature) {
            pendingReference = type;
            onReferenceSelectionRequested();
            updateReferenceCombo();
            return;
        }
        setupPatternTransaction();
        extension->Reference.setValue(nullptr);
        extension->ReferenceMode.setValue(static_cast<long>(type));
        updateReferenceCombo();
        onPatternParametersChanged();
    });
}

void TaskPatternParameters::updateReferenceCombo()
{
    if (!referenceCombo || !getPatternObject()) {
        return;
    }
    using Type = Part::PatternReferenceExtension::ReferenceType;
    auto* extension = getPatternObject()->getExtension<Part::PatternReferenceExtension>();
    const auto current = static_cast<Type>(extension->ReferenceMode.getValue());
    referenceCombo->clear();
    const auto add = [this](Type type, const QString& text, bool enabled = true) {
        referenceCombo->addItem(text, static_cast<int>(type));
        if (!enabled) {
            auto* model = qobject_cast<QStandardItemModel*>(referenceCombo->model());
            model->item(referenceCombo->count() - 1)->setEnabled(false);
        }
    };
    add(Type::Reference, tr("Select Reference…"));
    add(Type::Solid, tr("Select Solid…"));
    const bool body = extension->ReferenceMode.isPartOf("Feature");
    if (body) {
        add(Type::Feature, tr("Select Feature…"));
    }
    referenceCombo->insertSeparator(referenceCombo->count());
    add(Type::Origin, tr("Origin"));
    if (body) {
        add(Type::WholeBody, tr("Whole body volume center"));
        add(Type::AllFeatures, tr("All selected features volume center"), patternUsesFeatures());
    }
    if (pendingReference) {
        referenceCombo->addItem(tr("Cancel Selection"));
        referenceCombo->setCurrentIndex(referenceCombo->findData(static_cast<int>(*pendingReference)));
    }
    else if (
        auto* object = extension->Reference.getValue();
        object && (current == Type::Feature || current == Type::Solid || current == Type::Reference)
    ) {
        auto label = QString::fromUtf8(object->Label.getValue());
        const auto& names = extension->Reference.getSubValues();
        if (!names.empty() && !names.front().empty()) {
            label += QStringLiteral(".") + QString::fromStdString(names.front());
        }
        referenceCombo->addItem(label);
        referenceCombo->setCurrentIndex(referenceCombo->count() - 1);
    }
    else {
        referenceCombo->setCurrentIndex(referenceCombo->findData(static_cast<int>(current)));
    }
}

bool TaskPatternParameters::selectPatternReference(App::DocumentObject* object, const std::string& subname)
{
    auto* feature = freecad_cast<Part::Feature*>(object);
    auto* pattern = getPatternObject();
    if (!pendingReference || !feature || !pattern || object == pattern
        || object->isInOutListRecursive(pattern)) {
        return false;
    }

    std::vector<std::string> names;
    if (*pendingReference != ReferenceType::Feature) {
        const auto& shape = feature->Shape.getShape();
        auto selected = subname.empty() ? shape.getShape() : shape.getSubShape(subname.c_str(), true);
        if (selected.IsNull()) {
            return false;
        }
        const auto kind = selected.ShapeType();
        if (*pendingReference == ReferenceType::Solid) {
            if (kind == TopAbs_SOLID) {
                names.emplace_back(subname.empty() ? "Solid1" : subname);
            }
            else if (kind == TopAbs_FACE || kind == TopAbs_EDGE) {
                const auto solids = shape.findAncestors(selected, TopAbs_SOLID);
                if (solids.size() != 1 || solids.front() <= 0) {
                    return false;
                }
                names.emplace_back("Solid" + std::to_string(solids.front()));
            }
            else {
                return false;
            }
        }
        else if (kind == TopAbs_VERTEX || kind == TopAbs_EDGE || kind == TopAbs_FACE) {
            names.push_back(subname);
        }
        else {
            return false;
        }
    }

    setupPatternTransaction();
    auto* extension = pattern->getExtension<Part::PatternReferenceExtension>();
    extension->Reference.setValue(object, names);
    extension->ReferenceMode.setValue(static_cast<long>(*pendingReference));
    pendingReference.reset();
    return true;
}

void TaskPatternParameters::updatePatternParameterUI()
{
    updateReferenceCombo();
    if (parametersWidget) {
        parametersWidget->updateUI();
    }
    if (parametersWidget2) {
        parametersWidget2->updateUI();
    }
    if (circularParametersWidget) {
        circularParametersWidget->updateUI();
    }
    if (pathParametersWidget) {
        pathParametersWidget->updateUI();
    }
    if (pointParametersWidget) {
        pointParametersWidget->updateUI();
    }
}

void TaskPatternParameters::setupUpdateViewTimer(QObject* signalContext)
{
    constexpr int previewDebounceIntervalMs = 500;
    updateViewTimer = new QTimer(signalContext);
    updateViewTimer->setSingleShot(true);
    updateViewTimer->setInterval(previewDebounceIntervalMs);
    QObject::connect(updateViewTimer, &QTimer::timeout, signalContext, [this]() {
        onUpdateViewTimer();
    });
}

void TaskPatternParameters::onUpdateViewTimer()
{
    setupPatternTransaction();
    recomputePatternFeature();
    updatePatternSpacingLabels();
    updatePatternParameterUI();
}

void TaskPatternParameters::kickUpdateViewTimer() const
{
    if (updateViewTimer) {
        updateViewTimer->start();
    }
}

void TaskPatternParameters::cancelPendingUpdate()
{
    if (updateViewTimer) {
        updateViewTimer->stop();
    }
}

bool TaskPatternParameters::consumePendingUpdate()
{
    if (updateViewTimer && updateViewTimer->isActive()) {
        updateViewTimer->stop();
        recomputePatternFeature();
        return true;
    }

    return false;
}

void TaskPatternParameters::applyPatternParameters(App::DocumentObject* pattern) const
{
    if (!pattern) {
        return;
    }

    if (auto* extension = pattern->getExtension<Part::PatternReferenceExtension>()) {
        const auto& ref = extension->Reference;
        FCMD_OBJ_CMD(
            pattern,
            "Reference = " << patternReferenceCommand(ref.getValue(), ref.getSubValues())
        );
        FCMD_OBJ_CMD(pattern, "ReferenceMode = " << extension->ReferenceMode.getValue());
    }

    if (pathParametersWidget) {
        std::vector<std::string> subnames;
        App::DocumentObject* object = nullptr;
        pathParametersWidget->getPath(object, subnames);
        FCMD_OBJ_CMD(pattern, "Path = " << patternReferenceCommand(object, subnames));
        pathParametersWidget->getTangentAxisWidget()->getAxis(object, subnames);
        std::string direction = buildDirectionReferencePythonString(object, subnames);
        FCMD_OBJ_CMD(pattern, "TangentAxis = " << direction.c_str());
        FCMD_OBJ_CMD(pattern, "FlipTangentAxis = " << pathParametersWidget->getFlipTangentAxis());
        pathParametersWidget->getVerticalAxisWidget()->getAxis(object, subnames);
        direction = buildDirectionReferencePythonString(object, subnames);
        FCMD_OBJ_CMD(pattern, "VerticalAxis = " << direction.c_str());
        FCMD_OBJ_CMD(pattern, "FlipVerticalAxis = " << pathParametersWidget->getFlipVerticalAxis());
        FCMD_OBJ_CMD(pattern, "RelativeToFirst = " << pathParametersWidget->getRelativeToFirst());
        FCMD_OBJ_CMD(pattern, "OriginPointIndex = " << pathParametersWidget->getOriginPointIndex());
        pathParametersWidget->applyQuantitySpinboxes();
        return;
    }

    if (pointParametersWidget) {
        App::DocumentObject* object = nullptr;
        std::vector<std::string> subnames;
        pointParametersWidget->getPointObject(object, subnames);
        FCMD_OBJ_CMD(pattern, "PointObject = " + patternReferenceCommand(object, subnames));
        FCMD_OBJ_CMD(pattern, "RelativeToFirst = " << pointParametersWidget->getRelativeToFirst());
        FCMD_OBJ_CMD(pattern, "OriginPointIndex = " << pointParametersWidget->getOriginPointIndex());
        FCMD_OBJ_CMD(pattern, "DistanceBasedIndex = " << pointParametersWidget->getDistanceBasedIndex());
        return;
    }

    if (circularParametersWidget) {
        std::vector<std::string> subnames;
        App::DocumentObject* object = nullptr;
        circularParametersWidget->getAxisWidget()->getAxis(object, subnames);
        std::string direction = buildDirectionReferencePythonString(object, subnames);
        FCMD_OBJ_CMD(pattern, "Axis = " << direction.c_str());
        circularParametersWidget->getBinormalAxisWidget()->getAxis(object, subnames);
        direction = buildDirectionReferencePythonString(object, subnames);
        FCMD_OBJ_CMD(pattern, "BinormalAxis = " << direction.c_str());
        FCMD_OBJ_CMD(pattern, "StartAtShape = " << circularParametersWidget->startAtShape());
        FCMD_OBJ_CMD(pattern, "FlipBinormalAxis = " << circularParametersWidget->flipBinormalAxis());
        circularParametersWidget->applyQuantitySpinboxes();
        return;
    }

    if (!parametersWidget) {
        return;
    }

    auto applyWidget = [this, pattern](
                           PartGui::PatternParametersWidget* widget,
                           const char* directionProperty,
                           const char* reversedProperty,
                           const char* modeProperty,
                           const char* spacingPatternProperty
                       ) {
        std::vector<std::string> dirs;
        App::DocumentObject* obj = nullptr;
        widget->getAxis(obj, dirs);
        const std::string direction = buildDirectionReferencePythonString(obj, dirs);
        FCMD_OBJ_CMD(pattern, directionProperty << " = " << direction.c_str());
        FCMD_OBJ_CMD(pattern, reversedProperty << " = " << widget->getReverse());
        FCMD_OBJ_CMD(pattern, modeProperty << " = " << widget->getMode());
        widget->applyQuantitySpinboxes();
        FCMD_OBJ_CMD(pattern, spacingPatternProperty << " = " << widget->getSpacingPatternsAsString());
    };

    if (pattern->getExtension<Part::LinearPatternExtension>()) {
        applyWidget(parametersWidget, "Direction", "Reversed", "Mode", "SpacingPattern");
        if (parametersWidget2) {
            applyWidget(parametersWidget2, "Direction2", "Reversed2", "Mode2", "SpacingPattern2");
        }
        return;
    }

    if (pattern->getExtension<Part::PolarPatternExtension>()) {
        applyWidget(parametersWidget, "Axis", "Reversed", "Mode", "SpacingPattern");
    }
}

void TaskPatternParameters::updatePatternSpacingLabels()
{
    auto* pattern = getPatternObject();
    if (!pattern) {
        return;
    }

    if (auto* linearPattern = pattern->getExtension<Part::LinearPatternExtension>()) {
        const Base::Vector3d startPoint = getPatternStartPoint();

        auto updateLinearLabels = [this, linearPattern, startPoint](
                                      PartGui::PatternParametersWidget* widget,
                                      Part::LinearPatternDirection dir,
                                      const Base::Vector3d& fallbackDirection
                                  ) {
            if (!widget) {
                return;
            }

            Base::Vector3d direction = fallbackDirection;
            try {
                gp_Vec offset = linearPattern->calculateOffsetVector(dir);
                if (offset.Magnitude() > Precision::Confusion()) {
                    offset.Normalize();
                    direction = Base::convertTo<Base::Vector3d>(offset);
                }
            }
            catch (const Base::Exception& e) {
                Base::Console().warning(
                    "Could not update linear pattern spacing labels: {}\n",
                    e.what()
                );
            }

            direction = transformLinearPatternDirection(direction);
            widget->updateSpacingLabels(startPoint, direction, getLinearPatternLabelPlaneNormal(dir));
        };

        updateLinearLabels(
            parametersWidget,
            Part::LinearPatternDirection::First,
            getLinearPatternFallbackDirection(Part::LinearPatternDirection::First)
        );
        updateLinearLabels(
            parametersWidget2,
            Part::LinearPatternDirection::Second,
            getLinearPatternFallbackDirection(Part::LinearPatternDirection::Second)
        );
        return;
    }

    if (auto* polarPattern = pattern->getExtension<Part::PolarPatternExtension>()) {
        try {
            gp_Ax2 axisDef = polarPattern->getRotation();
            transformPolarPatternAxis(axisDef);

            gp_Pnt centerGp = axisDef.Location();
            gp_Dir axisGp = axisDef.Direction();
            Base::Vector3d center = Base::convertTo<Base::Vector3d>(centerGp);
            Base::Vector3d axis = Base::convertTo<Base::Vector3d>(axisGp);

            Base::Rotation labelRot(Base::Vector3d::UnitZ, axis);
            Base::Vector3d xDir;
            labelRot.multVec(Base::Vector3d::UnitX, xDir);

            const Base::Vector3d startPoint = getPatternStartPoint();
            Base::Vector3d startRadiusVec = startPoint - center;
            double radius = startRadiusVec.Length();
            if (radius < Precision::Confusion()) {
                radius = 1.0;
            }

            double initialAngleRad = 0.0;
            Base::Vector3d projectedRadiusVec = startRadiusVec - (startRadiusVec.Dot(axis)) * axis;
            if (projectedRadiusVec.Length() > 1e-6) {
                initialAngleRad = xDir.GetAngleOriented(projectedRadiusVec, axis);
            }

            if (parametersWidget) {
                parametersWidget->updateSpacingLabels(center, axis, radius, initialAngleRad);
            }
        }
        catch (const Base::Exception& e) {
            Base::Console().warning("Could not update polar pattern spacing labels: {}\n", e.what());
        }
    }
}

PatternParametersWidget* TaskPatternParameters::getPrimaryParametersWidget() const
{
    return parametersWidget;
}

PatternParametersWidget* TaskPatternParameters::getSecondaryParametersWidget() const
{
    return parametersWidget2;
}

PatternCircularParametersWidget* TaskPatternParameters::getCircularParametersWidget() const
{
    return circularParametersWidget;
}

PatternPathParametersWidget* TaskPatternParameters::getPathParametersWidget() const
{
    return pathParametersWidget;
}

PatternPointParametersWidget* TaskPatternParameters::getPointParametersWidget() const
{
    return pointParametersWidget;
}

PatternReferenceWidget* TaskPatternParameters::getActiveDirectionWidget() const
{
    return activeDirectionWidget;
}

void TaskPatternParameters::clearActiveDirectionWidget()
{
    activeDirectionWidget = nullptr;
    pendingReference.reset();
}

Base::Vector3d TaskPatternParameters::getPatternStartPoint() const
{
    return Base::Vector3d(0.0, 0.0, 0.0);
}

Base::Vector3d TaskPatternParameters::getLinearPatternFallbackDirection(
    Part::LinearPatternDirection direction
) const
{
    if (direction == Part::LinearPatternDirection::Second) {
        return Base::Vector3d::UnitY;
    }

    return Base::Vector3d::UnitX;
}

Base::Vector3d TaskPatternParameters::transformLinearPatternDirection(
    const Base::Vector3d& direction
) const
{
    return direction;
}

Base::Vector3d TaskPatternParameters::getLinearPatternLabelPlaneNormal(Part::LinearPatternDirection) const
{
    return Base::Vector3d();
}

void TaskPatternParameters::transformPolarPatternAxis(gp_Ax2&) const
{}

std::string TaskPatternParameters::buildDirectionReferencePythonString(
    const App::DocumentObject* obj,
    const std::vector<std::string>& subs
) const
{
    return patternReferenceCommand(obj, subs);
}
