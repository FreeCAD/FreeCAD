// SPDX-License-Identifier: LGPL-2.1-or-later

/******************************************************************************
 *   Copyright (c) 2012 Jan Rheinländer <jrheinlaender@users.sourceforge.net> *
 *                                                                            *
 *   This file is part of the FreeCAD CAx development system.                 *
 *                                                                            *
 *   This library is free software; you can redistribute it and/or            *
 *   modify it under the terms of the GNU Library General Public              *
 *   License as published by the Free Software Foundation; either             *
 *   version 2 of the License, or (at your option) any later version.         *
 *                                                                            *
 *   This library  is distributed in the hope that it will be useful,         *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            *
 *   GNU Library General Public License for more details.                     *
 *                                                                            *
 *   You should have received a copy of the GNU Library General Public        *
 *   License along with this library; see the file COPYING.LIB. If not,       *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,            *
 *   Suite 330, Boston, MA  02111-1307, USA                                   *
 *                                                                            *
 ******************************************************************************/

#include <QMessageBox>
#include <QVBoxLayout>
#include <Bnd_Box.hxx>
#include <BRepBndLib.hxx>
#include <gp_Ax2.hxx>
#include <gp_Dir.hxx>
#include <gp_Vec.hxx>
#include <gp_Pnt.hxx>
#include <Standard_Failure.hxx>

#include <BRep_Builder.hxx>
#include <TopoDS_Compound.hxx>

#include <algorithm>
#include <list>
#include <optional>

#include <App/Document.h>
#include <App/DocumentObject.h>
#include <App/Origin.h>
#include <Base/Console.h>
#include <Gui/Application.h>
#include <Gui/Document.h>
#include <Gui/MainWindow.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Selection/Selection.h>
#include <Gui/Command.h>
#include <Gui/View3DInventor.h>
#include <Gui/View3DInventorViewer.h>
#include <Gui/ViewProviderCoordinateSystem.h>
#include <Mod/PartDesign/App/Body.h>
#include <Mod/PartDesign/App/DatumLine.h>
#include <Mod/PartDesign/App/DatumPlane.h>
#include <Mod/PartDesign/App/FeatureCircularPattern.h>
#include <Mod/PartDesign/App/FeatureLinearPattern.h>
#include <Mod/PartDesign/App/FeaturePathPattern.h>
#include <Mod/PartDesign/App/FeaturePointPattern.h>
#include <Mod/PartDesign/App/FeaturePolarPattern.h>
#include <Mod/PartDesign/App/FeatureAddSub.h>
#include <Mod/Part/Gui/PatternInstanceControls.h>
#include <Mod/Part/Gui/PatternParametersWidget.h>
#include <Mod/Part/App/Tools.h>
#include <Mod/Part/Gui/PatternPathParametersWidget.h>
#include <Mod/Part/Gui/PatternCircularParametersWidget.h>

#include "ui_TaskPatternParameters.h"
#include "TaskPatternParameters.h"
#include "ReferenceSelection.h"
#include "TaskMultiTransformParameters.h"


using namespace PartDesignGui;
using namespace Gui;

namespace
{

std::optional<Base::Matrix4D> standalonePatternEditingTransform(
    ViewProviderTransformed* view,
    PartDesign::Transformed* pattern
)
{
    const bool supported = freecad_cast<PartDesign::LinearPattern*>(pattern)
        || freecad_cast<PartDesign::PolarPattern*>(pattern);
    if (!supported || !view || view->getObject() != pattern) {
        return std::nullopt;
    }
    auto* document = Gui::Application::Instance->editDocument([view](Gui::Document* doc) {
        return doc->getEditViewProvider() == view;
    });
    if (!document) {
        return std::nullopt;
    }
    const auto& transform = document->getEditingTransform();
    if (transform.hasScale() != Base::ScaleType::NoScaling) {
        return std::nullopt;
    }
    return transform;
}

std::optional<Base::Vector3d> shapeCenter(const TopoDS_Shape& shape)
{
    if (shape.IsNull()) {
        return std::nullopt;
    }

    Bnd_Box bndBox;
    BRepBndLib::Add(shape, bndBox);
    if (bndBox.IsVoid()) {
        return std::nullopt;
    }

    double xmin = 0.0;
    double ymin = 0.0;
    double zmin = 0.0;
    double xmax = 0.0;
    double ymax = 0.0;
    double zmax = 0.0;
    bndBox.Get(xmin, ymin, zmin, xmax, ymax, zmax);

    return Base::Vector3d((xmin + xmax) / 2.0, (ymin + ymax) / 2.0, (zmin + zmax) / 2.0);
}

Base::Vector3d transformedPoint(const Base::Vector3d& point, const gp_Trsf& transform)
{
    gp_Pnt pnt = Base::convertTo<gp_Pnt>(point);
    pnt.Transform(transform);
    return Base::convertTo<Base::Vector3d>(pnt);
}

Base::Vector3d transformedVector(const Base::Vector3d& vector, const gp_Trsf& transform)
{
    gp_Vec vec = Base::convertTo<gp_Vec>(vector);
    vec.Transform(transform);
    return Base::convertTo<Base::Vector3d>(vec);
}

}  // namespace

/* TRANSLATOR PartDesignGui::TaskPatternParameters */

TaskPatternParameters::TaskPatternParameters(ViewProviderTransformed* TransformedView, QWidget* parent)
    : TaskTransformedParameters(TransformedView, parent)
    , ui(new Ui_TaskPatternParameters)
{
    setupUI();
    updatePatternSpacingLabels();
    setupInstanceControls();
}

TaskPatternParameters::TaskPatternParameters(
    TaskMultiTransformParameters* parentTask,
    QWidget* parameterWidget
)
    : TaskTransformedParameters(parentTask)
    , ui(new Ui::TaskPatternParameters)
{
    setupParameterUI(parameterWidget);
    updatePatternSpacingLabels();
    setupInstanceControls();
}

bool TaskPatternParameters::patternUsesFeatures() const
{
    auto* pattern = getTopTransformedObject();
    return pattern && pattern->TransformMode.isValue("Features");
}

void TaskPatternParameters::setupParameterUI(QWidget* widget)
{
    ui->setupUi(widget);  // Setup the Task's own minimal UI (placeholder)
    QMetaObject::connectSlotsByName(this);

    if (getObject()->getExtension<Part::PatternReferenceExtension>()) {
        auto* owner = getTopTransformedObject();
        modeConnection = owner->signalChanged.connect(
            [this, owner](const App::DocumentObject&, const App::Property& property) {
                if (&property == &owner->TransformMode) {
                    auto* extension = getObject()->getExtension<Part::PatternReferenceExtension>();
                    if (!patternUsesFeatures() && extension->ReferenceMode.isValue("All features")) {
                        extension->ReferenceMode.setValue(static_cast<long>(ReferenceType::Origin));
                    }
                    updateReferenceCombo();
                }
            }
        );
    }

    if (auto* point = freecad_cast<PartDesign::PointPattern*>(getObject())) {
        ui->parametersWidgetPlaceholder2->hide();
        setupPointPatternParameterUI(
            widget,
            ui->parametersWidgetPlaceholder,
            this,
            &point->PointObject,
            &point->RelativeToFirst,
            &point->OriginPointIndex,
            &point->DistanceBasedIndex
        );
    }
    else if (auto* path = freecad_cast<PartDesign::PathPattern*>(getObject())) {
        ui->parametersWidgetPlaceholder2->hide();
        setupPathPatternParameterUI(
            widget,
            ui->parametersWidgetPlaceholder,
            this,
            &path->Path,
            &path->Count,
            &path->SpacingMode,
            &path->Spacing,
            &path->StartOffset,
            &path->EndOffset,
            &path->CyclicOffset,
            &path->ReversePath,
            &path->Align,
            &path->TangentAxis,
            &path->FlipTangentAxis,
            &path->VerticalAxis,
            &path->FlipVerticalAxis,
            &path->OriginPointIndex,
            &path->RelativeToFirst
        );
    }
    else if (auto* circular = freecad_cast<PartDesign::CircularPattern*>(getObject())) {
        ui->parametersWidgetPlaceholder2->hide();
        setupCircularPatternParameterUI(
            widget,
            ui->parametersWidgetPlaceholder,
            this,
            &circular->Axis,
            &circular->RadialDistance,
            &circular->TangentialDistance,
            &circular->NumberCircles,
            &circular->Symmetry,
            &circular->StartAtShape,
            &circular->BinormalAxis,
            &circular->FlipBinormalAxis
        );
    }
    else {
        setupPatternParameterUI(
            widget,
            ui->parametersWidgetPlaceholder,
            ui->parametersWidgetPlaceholder2,
            getTopTransformedView()->getViewer(),
            this
        );
    }

    // --- Task Specific Setup ---
    showOriginAxes(true);  // Show origin helper axes
}

void TaskPatternParameters::retranslateParameterUI(QWidget* widget)
{
    ui->retranslateUi(widget);
}

App::DocumentObject* TaskPatternParameters::getPatternObject() const
{
    return getObject();
}

void TaskPatternParameters::fillDirectionCombo(
    Gui::ComboLinks& combo,
    Part::LinearPatternDirection /*direction*/,
    bool allowEmpty
)
{
    auto* sketch = freecad_cast<Part::Part2DObject*>(getSketchObject());
    this->fillAxisCombo(combo, sketch, allowEmpty);
}

void TaskPatternParameters::setupPatternTransaction()
{
    setupTransaction();
}

void TaskPatternParameters::recomputePatternFeature()
{
    recomputeFeature();
    updateInstanceControls();
}

Base::Vector3d TaskPatternParameters::getPatternStartPoint() const
{
    const auto point = getStartPoint();
    auto* pattern = freecad_cast<PartDesign::Transformed*>(getObject());
    if (const auto transform = standalonePatternEditingTransform(getTopTransformedView(), pattern)) {
        // getStartPoint is already in Body coordinates; return to the pattern's
        // local frame before applying its complete selected-occurrence transform.
        Base::Vector3d localPoint;
        pattern->Placement.getValue().inverse().multVec(point, localPoint);
        return *transform * localPoint;
    }
    return point;
}

Base::Vector3d TaskPatternParameters::getLinearPatternFallbackDirection(
    Part::LinearPatternDirection direction
) const
{
    if (direction == Part::LinearPatternDirection::Second) {
        return Base::Vector3d::UnitY;
    }

    return Base::Vector3d::UnitZ;
}

Base::Vector3d TaskPatternParameters::transformLinearPatternDirection(
    const Base::Vector3d& direction
) const
{
    auto* transformed = freecad_cast<PartDesign::Transformed*>(getObject());
    if (!transformed) {
        return direction;
    }

    if (const auto transform = standalonePatternEditingTransform(getTopTransformedView(), transformed)) {
        return transform->getCol(0) * direction.x + transform->getCol(1) * direction.y
            + transform->getCol(2) * direction.z;
    }
    return transformedVector(direction, transformed->getLocation().Transformation());
}

Base::Vector3d TaskPatternParameters::getLinearPatternLabelPlaneNormal(Part::LinearPatternDirection) const
{
    return transformLinearPatternDirection(Base::Vector3d::UnitZ);
}

void TaskPatternParameters::transformPolarPatternAxis(gp_Ax2& axis) const
{
    auto* transformed = freecad_cast<PartDesign::Transformed*>(getObject());
    if (const auto transform = standalonePatternEditingTransform(getTopTransformedView(), transformed)) {
        // getRotation() returns the axis in the pattern's local frame.
        axis.Transform(Part::TopoShape::convert(*transform));
    }
    else if (transformed) {
        axis.Transform(transformed->getLocation().Transformation());
    }
}

std::string TaskPatternParameters::buildDirectionReferencePythonString(
    const App::DocumentObject* obj,
    const std::vector<std::string>& subs
) const
{
    return buildLinkSingleSubPythonStr(obj, subs);
}

void TaskPatternParameters::setupInstanceControls()
{
    auto* pattern = freecad_cast<PartDesign::Transformed*>(getObject());
    auto* topPattern = getTopTransformedObject();
    auto* view = getTopTransformedView();
    if (!pattern || !topPattern || pattern != topPattern || !view) {
        instanceControls.reset();
        return;
    }

    auto* viewer = view->getViewer();
    if (!viewer) {
        instanceControls.reset();
        return;
    }

    instanceControls = std::make_unique<PartGui::PatternInstanceControls>(viewer, this);
    connect(
        instanceControls.get(),
        &PartGui::PatternInstanceControls::toggleRequested,
        this,
        &TaskPatternParameters::setInstanceSuppressed
    );
    updateInstanceControls();
}

void TaskPatternParameters::updateInstanceControls()
{
    if (auto* view = getTopTransformedView(); view && getObject()) {
        auto* doc = Gui::Application::Instance->editDocument([view](Gui::Document* document) {
            return document->getEditViewProvider() == view;
        });
        const auto location = doc ? doc->getEditingTransform()
                                  : App::GeoFeature::getGlobalPlacement(getObject()).toMatrix();
        updateReferenceMarkers(view->getViewer(), location, instanceControls.get());
    }
    if (!instanceControls) {
        return;
    }

    auto* pattern = freecad_cast<PartDesign::Transformed*>(getObject());
    if (!pattern) {
        instanceControls->clear();
        return;
    }

    auto sourceCenter = shapeCenter(pattern->PreviewShape.getShape().getShape());
    if (!sourceCenter) {
        instanceControls->clear();
        return;
    }

    std::list<gp_Trsf> transformations;
    try {
        transformations = pattern->getTransformations(pattern->getOriginals());
    }
    catch (const Base::Exception&) {
        instanceControls->clear();
        return;
    }
    catch (const Standard_Failure&) {
        instanceControls->clear();
        return;
    }

    auto* view = getTopTransformedView();
    auto* editDocument = Gui::Application::Instance->editDocument([view](Gui::Document* document) {
        // The viewer has not entered edit mode while this task is being constructed.
        return document->getEditViewProvider() == view;
    });
    if (!editDocument) {
        instanceControls->clear();
        return;
    }

    std::vector<PartGui::PatternInstanceControls::Instance> instances;
    int index = 0;
    // Match the edited occurrence, including enclosing bodies, parts and links.
    const Base::Matrix4D& patternLocation = editDocument->getEditingTransform();
    for (const auto& transformation : transformations) {
        Base::Vector3d center = transformedPoint(*sourceCenter, transformation);
        center = patternLocation * center;
        instances.push_back({index, center, pattern->isTransformationSuppressed(index)});
        ++index;
    }

    instanceControls->setInstances(instances);
}

void TaskPatternParameters::setInstanceSuppressed(int index, bool suppress)
{
    if (index < 0) {
        return;
    }

    auto* pattern = freecad_cast<PartDesign::Transformed*>(getObject());
    if (!pattern) {
        return;
    }

    if (suppress == pattern->isTransformationSuppressed(index)) {
        return;
    }

    setupTransaction();
    pattern->setTransformationSuppressed(index, suppress);
    recomputeFeature();
    updateInstanceControls();
}

// --- Task-Specific Logic ---

void TaskPatternParameters::showOriginAxes(bool show)
{
    PartDesign::Body* body = PartDesign::Body::findBodyOf(getObject());
    if (body) {
        try {
            App::Origin* origin = body->getOrigin();
            auto vpOrigin = freecad_cast<ViewProviderCoordinateSystem*>(
                Gui::Application::Instance->getViewProvider(origin)
            );
            if (!vpOrigin) {
                return;
            }
            if (show) {
                vpOrigin->setTemporaryVisibility(Gui::DatumElement::Axes);
            }
            else {
                vpOrigin->resetTemporaryVisibility();
            }
        }
        catch (const Base::Exception& ex) {
            Base::Console().error("TaskPatternParameters: Error accessing origin axes: {}\n", ex.what());
        }
    }
}

void TaskPatternParameters::enterReferenceSelectionMode()
{
    if (selectionMode == SelectionMode::Reference) {
        return;
    }

    hideObject();  // Hide the pattern feature itself
    showBase();    // Show the base features/body
    Gui::Selection().clearSelection();
    if (pendingReference == ReferenceType::Solid) {
        addReferenceSelectionGate(AllowSelection::SOLID);
        Gui::getMainWindow()->showMessage(tr("Select a face or edge of the reference solid"));
    }
    else if (pendingReference == ReferenceType::Feature) {
        addReferenceSelectionGate(
            AllowSelection::WHOLE | AllowSelection::FACE | AllowSelection::EDGE | AllowSelection::POINT
        );
        Gui::getMainWindow()->showMessage(tr("Select an additive or subtractive feature"));
    }
    else if (pendingReference == ReferenceType::Reference) {
        addReferenceSelectionGate(AllowSelection::POINT | AllowSelection::EDGE | AllowSelection::FACE);
        Gui::getMainWindow()->showMessage(tr("Select a reference vertex, edge or face"));
    }
    else if (getObject()->isDerivedFrom<PartDesign::PointPattern>()) {
        // Clicking visible sketch/shape geometry produces a subelement selection, even though
        // PointObject stores the whole object. Accept every shape subelement here and discard the
        // subelement below when assigning the property.
        addReferenceSelectionGate(
            AllowSelection::POINT | AllowSelection::EDGE | AllowSelection::FACE | AllowSelection::WHOLE
        );
        Gui::getMainWindow()->showMessage(tr("Select a sketch or shape containing the pattern points"));
    }
    else if (getObject()->isDerivedFrom<PartDesign::PathPattern>()) {
        // Whole sketches and SubShapeBinders supply all their edges. A single selected edge is
        // also supported until a proper multi-reference selection widget is available.
        addReferenceSelectionGate(AllowSelection::EDGE | AllowSelection::FACE | AllowSelection::WHOLE);
        Gui::getMainWindow()->showMessage(tr("Select a sketch, Sub-Shape Binder, or path edge"));
    }
    else {
        const bool isPolar = getObject()->isDerivedFrom<PartDesign::PolarPattern>()
            || getObject()->isDerivedFrom<PartDesign::CircularPattern>();
        const AllowSelectionFlags commonReferences = AllowSelection::EDGE | AllowSelection::PLANAR;
        addReferenceSelectionGate(
            commonReferences | (isPolar ? AllowSelection::CIRCLE : AllowSelection::FACE)
        );
        Gui::getMainWindow()->showMessage(tr("Select a direction reference (edge, face, datum line)"));
    }
}

void TaskPatternParameters::exitReferenceSelectionMode()
{
    exitSelectionMode();

    hideBase();
    Gui::getMainWindow()->showMessage(QString());
    clearActiveDirectionWidget();
}


// --- SLOTS ---

void TaskPatternParameters::cancelPatternSelection()
{
    if (selectionMode == SelectionMode::Reference) {
        exitReferenceSelectionMode();
        showObject();
    }
}

void TaskPatternParameters::onReferenceSelectionRequested()
{
    // The embedded widget wants to enter reference selection mode
    enterReferenceSelectionMode();
    selectionMode = SelectionMode::Reference;
}

void TaskPatternParameters::onPatternParametersChanged()
{
    // A parameter in the embedded widget changed, trigger a recompute
    if (blockUpdate) {
        return;  // Avoid loops if change originated from Task update
    }
    PartGui::TaskPatternParameters::kickUpdateViewTimer();  // Debounce recompute
}

void TaskPatternParameters::onUpdateView(bool on)
{
    blockUpdate = !on;
    if (on) {
        PartGui::TaskPatternParameters::kickUpdateViewTimer();
        updateInstanceControls();
    }
}

void TaskPatternParameters::onSelectionChanged(const Gui::SelectionChanges& msg)
{
    // Handle selection ONLY when in reference selection mode
    if (selectionMode == SelectionMode::None || msg.Type != Gui::SelectionChanges::AddSelection) {
        return;
    }

    if (originalSelected(msg)) {
        exitSelectionMode();
        return;
    }

    auto patternObj = getObject();
    if (!patternObj) {
        return;
    }

    std::vector<std::string> directions;
    App::DocumentObject* selObj = nullptr;
    getReferencedSelection(patternObj, msg, selObj, directions);
    if (!selObj) {
        const QString warning = [patternObj]() {
            if (patternObj->isDerivedFrom<PartDesign::PointPattern>()) {
                return tr("Invalid selection. Select a sketch or shape containing points.");
            }
            if (patternObj->isDerivedFrom<PartDesign::PathPattern>()) {
                return tr("Invalid selection. Select a sketch, Sub-Shape Binder, or path edge.");
            }
            return tr("Invalid selection. Select an edge, planar face, or datum line.");
        }();
        Base::Console().warning("{}\n", warning.toUtf8().constData());
        return;
    }

    if (pendingReference && selectionMode == SelectionMode::Reference) {
        if (pendingReference == ReferenceType::Feature
            && !selObj->isDerivedFrom<PartDesign::FeatureAddSub>()) {
            return;
        }
        if (selectPatternReference(selObj, directions.empty() ? "" : directions.front())) {
            exitReferenceSelectionMode();
            recomputePatternFeature();
            updatePatternParameterUI();
        }
        return;
    }

    // Note: ReferenceSelection has already checked the selection for validity
    if (selectionMode == SelectionMode::Reference || selObj->isDerivedFrom<App::Line>()) {
        setupTransaction();

        if (auto* linearPattern = freecad_cast<PartDesign::LinearPattern*>(patternObj)) {
            if (getActiveDirectionWidget() == getPrimaryParametersWidget()) {
                linearPattern->Direction.setValue(selObj, directions);
            }
            else {
                linearPattern->Direction2.setValue(selObj, directions);
            }
        }
        else if (auto* circularPattern = freecad_cast<PartDesign::CircularPattern*>(patternObj)) {
            if (getActiveDirectionWidget()->getSelectionIndex()
                == PartGui::PatternCircularParametersWidget::BINORMAL_AXIS_INDEX) {
                circularPattern->BinormalAxis.setValue(selObj, directions);
            }
            else {
                circularPattern->Axis.setValue(selObj, directions);
            }
        }
        else if (auto* pathPattern = freecad_cast<PartDesign::PathPattern*>(patternObj)) {
            if (getActiveDirectionWidget()->getSelectionIndex()
                == PartGui::PatternPathParametersWidget::TANGENT_AXIS_INDEX) {
                pathPattern->TangentAxis.setValue(selObj, directions);
            }
            else if (
                getActiveDirectionWidget()->getSelectionIndex()
                == PartGui::PatternPathParametersWidget::VERTICAL_AXIS_INDEX
            ) {
                pathPattern->VerticalAxis.setValue(selObj, directions);
            }
            else {
                pathPattern->Path.setValue(selObj, directions);
            }
        }
        else if (auto* pointPattern = freecad_cast<PartDesign::PointPattern*>(patternObj)) {
            pointPattern->PointObject.setValue(selObj);
        }
        else if (auto* polarPattern = freecad_cast<PartDesign::PolarPattern*>(patternObj)) {
            polarPattern->Axis.setValue(selObj, directions);
        }
        recomputePatternFeature();
        updatePatternParameterUI();
    }
    exitReferenceSelectionMode();
}

TaskPatternParameters::~TaskPatternParameters()
{
    cancelPendingUpdate();
    instanceControls.reset();
    showOriginAxes(false);         // Clean up temporary visibility
    exitReferenceSelectionMode();  // Ensure gates are removed etc.
}

void TaskPatternParameters::apply()
{
    auto pattern = getObject();
    if (!pattern
        || (!getPrimaryParametersWidget() && !getCircularParametersWidget()
            && !getPathParametersWidget() && !getPointParametersWidget())) {
        return;
    }

    applyPatternParameters(pattern);

    // The user may have changed a value and immediately hit 'OK' or Enter.
    // This triggers accept() before the update timer for the 3D view has a
    // chance to fire. If the timer is active, it means a recompute is
    // pending.
    if (!consumePendingUpdate()) {
        // force recompute if is wasn't updated by the timer
        recomputePatternFeature();
    }
    updateInstanceControls();
}

Base::Vector3d TaskPatternParameters::getStartPoint() const
{
    Base::Vector3d startPoint(0, 0, 0);

    auto* pattern = freecad_cast<PartDesign::Transformed*>(getObject());
    if (!pattern) {
        return startPoint;
    }

    std::vector<App::DocumentObject*> originals = pattern->getOriginals();
    if (!originals.empty()) {
        BRep_Builder builder;
        TopoDS_Compound compoundShape;
        builder.MakeCompound(compoundShape);

        // 2. Collect the "delta" shapes from each original feature.
        for (App::DocumentObject* obj : originals) {
            // We are only interested in additive/subtractive features.
            if (auto* addSubFeature = freecad_cast<PartDesign::FeatureAddSub*>(obj)) {
                const Part::TopoShape& deltaShape = addSubFeature->AddSubShape.getShape();
                if (!deltaShape.getShape().IsNull()) {
                    TopoDS_Shape shape = deltaShape.getShape();
                    shape.Move(addSubFeature->getLocation());
                    builder.Add(compoundShape, shape);
                }
            }
        }

        // 3. If we collected any shapes, calculate the center of their combined bounding box.
        if (!compoundShape.IsNull()) {
            try {
                if (const auto center = shapeCenter(compoundShape)) {
                    startPoint = *center;
                }
            }
            catch (const Base::Exception& e) {
                Base::Console().warning(
                    "Could not calculate center of patterned features: {}\n",
                    e.what()
                );
                // startPoint remains (0,0,0) as a fallback.
            }
        }
    }
    return startPoint;
}

//**************************************************************************
// TaskDialog Implementation (Remains largely the same)
//**************************************************************************

TaskDlgLinearPatternParameters::TaskDlgLinearPatternParameters(
    ViewProviderTransformed* LinearPatternView
)
    : TaskDlgTransformedParameters(LinearPatternView)  // Use base class constructor
{
    // Create the specific parameter task panel
    parameter = new TaskPatternParameters(LinearPatternView);
    // Add it to the dialog's content list
    Content.push_back(parameter);
    Content.push_back(preview);
}

#include "moc_TaskPatternParameters.cpp"
