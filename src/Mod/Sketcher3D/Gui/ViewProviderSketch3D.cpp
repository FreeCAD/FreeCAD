// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 Yash Suthar <yashsuthar983@gmail.com>              *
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

#include "PreCompiled.h"


#include <QApplication>
#include <QMenu>
#include <Inventor/SbLine.h>
#include <Inventor/SbPlane.h>
#include <Inventor/SbVec3f.h>
#include <Inventor/details/SoFaceDetail.h>
#include <Inventor/details/SoLineDetail.h>
#include <Inventor/details/SoPointDetail.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/nodes/SoFaceSet.h>
#include <Inventor/nodes/SoNormal.h>
#include <Inventor/nodes/SoPickStyle.h>
#include <Inventor/nodes/SoScale.h>
#include <Inventor/nodes/SoSphere.h>
#include <Inventor/nodes/SoTransform.h>

#include <App/Document.h>
#include <Base/Console.h>
#include <Base/Rotation.h>
#include <Gui/Command.h>
#include <Gui/Control.h>
#include <Gui/Inventor/SoFCPlacementIndicatorKit.h>
#include <Gui/ToolBarManager.h>
#include <Gui/Utilities.h>
#include <Gui/View3DInventorViewer.h>
#include <Gui/Selection/SoFCUnifiedSelection.h>
#include <Mod/Part/Gui/SoBrepEdgeSet.h>
#include <Mod/Part/Gui/SoBrepFaceSet.h>
#include <Mod/Part/Gui/SoBrepPointSet.h>
#include <Mod/Sketcher3D/App/GeomReferencePlane3D.h>
#include <Mod/Sketcher/App/PropertyConstraintList.h>
#include <Mod/Sketcher3D/App/Sketch3DObject.h>

#include "DrawSketchHandler3D.h"
#include "EditModeConstraintCoinManager3D.h"
#include "SnapManager3D.h"
#include "TaskDlgEditSketch3D.h"
#include "TaskSketcher3DTool.h"
#include "Utils.h"
#include "ViewProviderSketch3D.h"

using namespace Sketcher3DGui;

PROPERTY_SOURCE(Sketcher3DGui::ViewProviderSketch3D, PartGui::ViewProviderPart)

namespace
{
inline QStringList editModeToolbarNames()
{
    return {QStringLiteral("Sketcher3D Edit")};
}

inline QStringList nonEditModeToolbarNames()
{
    return {
        QStringLiteral("Structure"),
        QStringLiteral("Sketcher"),
    };
}

constexpr const char* kEditingWorkbench = "SketcherWorkbench";

void setDiffuseColor(SoMaterial* material, const Color3f& color)
{
    material->diffuseColor.setValue(color[0], color[1], color[2]);
}

void setEmissiveColor(SoMaterial* material, const Color3f& color, float scale = 1.0F)
{
    material->emissiveColor.setValue(color[0] * scale, color[1] * scale, color[2] * scale);
}

float planeSizeFromFrame(const ViewProviderSketch3D::ActivePlaneFrame& frame, const Base::Vector3d& cursor)
{
    Base::Vector3d d = cursor - frame.origin;
    double alongU = std::abs(d * frame.xAxis);
    double alongV = std::abs(d * frame.yAxis);
    return static_cast<float>(std::max(alongU, alongV));
}

int spaceHandleTriadAxesForPlane(Sketcher3D::CardinalPlane plane)
{
    using Axis = Gui::SoFCPlacementIndicatorKit::Axis;
    switch (plane) {
        case Sketcher3D::CardinalPlane::YZ:
            return Axis::Y | Axis::Z;
        case Sketcher3D::CardinalPlane::ZX:
            return Axis::X | Axis::Z;
        case Sketcher3D::CardinalPlane::XY:
        default:
            return Axis::X | Axis::Y;
    }
}

}  // namespace

ViewProviderSketch3D::ViewProviderSketch3D()
{
    PartGui::ViewProviderAttachExtension::initExtension(this);
    PointSize.setValue(5.0F);
    LineWidth.setValue(2.0F);
    updateActivePlaneFrame();
}

ViewProviderSketch3D::~ViewProviderSketch3D()
{
    if (referenceGeometryRoot) {
        referenceGeometryRoot->unref();
    }
}

bool ViewProviderSketch3D::isEditingSketch3D() const
{
    return getActiveSketch3DVP() == this;
}

void ViewProviderSketch3D::ensureReferenceGeometry()
{
    if (referenceGeometryRoot) {
        return;
    }

    referenceGeometryRoot = new SoSeparator();
    referenceGeometryRoot->setName("Sketcher3DReferenceGeometry");
    referenceGeometryRoot->ref();
    referenceGeometryRoot->renderCaching.setValue(SoSeparator::OFF);

    referenceGeometrySwitch = new SoSwitch();
    referenceGeometrySwitch->whichChild = SO_SWITCH_NONE;
    referenceGeometryRoot->addChild(referenceGeometrySwitch);

    auto* faces = new SoSeparator();
    faces->setName("Face");
    faces->renderCaching = SoSeparator::OFF;

    referenceFaceCoords = new SoCoordinate3();
    faces->addChild(referenceFaceCoords);

    referenceFaceNormals = new SoNormal();
    faces->addChild(referenceFaceNormals);

    referenceFaceMaterial = new SoMaterial();
    setDiffuseColor(referenceFaceMaterial, kPlaneOverlayColor);
    referenceFaceMaterial->transparency.setValue(kPlaneTransparency);
    faces->addChild(referenceFaceMaterial);

    auto* faceStyle = new SoDrawStyle();
    faceStyle->style.setValue(SoDrawStyle::FILLED);
    faces->addChild(faceStyle);

    auto* facePick = new SoPickStyle();
    facePick->style.setValue(SoPickStyle::SHAPE);
    faces->addChild(facePick);

    referenceFaceset = new PartGui::SoBrepFaceSet();
    faces->addChild(referenceFaceset);
    referenceGeometrySwitch->addChild(faces);

    referenceCoords = new SoCoordinate3();
    referenceGeometrySwitch->addChild(referenceCoords);

    referenceNormals = new SoNormal();
    referenceGeometrySwitch->addChild(referenceNormals);

    auto* pointsRoot = new SoSeparator();
    pointsRoot->setName("PointsRoot");
    pointsRoot->renderCaching = SoSeparator::OFF;

    auto* pointMaterial = new SoMaterial();
    setDiffuseColor(pointMaterial, kReferenceColor);
    pointsRoot->addChild(pointMaterial);

    auto* pointStyle = new SoDrawStyle();
    pointStyle->style.setValue(SoDrawStyle::POINTS);
    pointStyle->pointSize.setValue(PointSize.getValue());
    pointsRoot->addChild(pointStyle);

    referencePointset = new PartGui::SoBrepPointSet();
    pointsRoot->addChild(referencePointset);
    referenceGeometrySwitch->addChild(pointsRoot);

    auto* edges = new SoSeparator();
    edges->setName("Edge");
    edges->renderCaching = SoSeparator::OFF;

    auto* edgeMaterial = new SoMaterial();
    setDiffuseColor(edgeMaterial, kReferenceColor);
    edges->addChild(edgeMaterial);

    auto* edgeStyle = new SoDrawStyle();
    edgeStyle->style.setValue(SoDrawStyle::LINES);
    edgeStyle->lineWidth.setValue(LineWidth.getValue());
    edges->addChild(edgeStyle);

    referenceLineset = new PartGui::SoBrepEdgeSet();
    edges->addChild(referenceLineset);
    referenceGeometrySwitch->addChild(edges);

    pcRoot->addChild(referenceGeometryRoot);
}

void ViewProviderSketch3D::updateReferenceGeometry()
{
    ensureReferenceGeometry();
    auto* sketch = getSketch3DObject();

    if (!isEditingSketch3D()) {
        referenceGeometrySwitch->whichChild = SO_SWITCH_NONE;
        return;
    }

    updateReferencePlanes();

    const auto& shape = sketch->ReferenceShape.getShape();
    if (!lastRenderedRefShape.getShape().IsPartner(shape.getShape())) {
        lastRenderedRefShape = shape;

        Gui::SoSelectionElementAction saction(Gui::SoSelectionElementAction::None);
        saction.apply(referenceLineset);
        saction.apply(referencePointset);

        auto* scratchFaceset = new PartGui::SoBrepFaceSet();
        scratchFaceset->ref();
        PartGui::ViewProviderPartExt::setupCoinGeometry(
            shape.getShape(),
            referenceCoords,
            scratchFaceset,
            referenceNormals,
            referenceLineset,
            referencePointset,
            Deviation.getValue(),
            AngularDeflection.getValue()
        );
        scratchFaceset->unref();
    }

    referenceGeometrySwitch->whichChild = SO_SWITCH_ALL;
}

void ViewProviderSketch3D::updateReferencePlanes()
{
    planeGeoIds.clear();

    auto* sketch = getSketch3DObject();
    const auto& geos = sketch->Geometry.getValues();
    std::vector<Part::TopoShape> faceShapes;
    for (int i = 0; i < static_cast<int>(geos.size()); ++i) {
        if (!geos[i] || !geos[i]->is<Sketcher3D::GeomReferencePlane3D>()) {
            continue;
        }
        TopoDS_Shape face = geos[i]->toShape();
        if (face.IsNull()) {
            continue;
        }
        faceShapes.emplace_back(face);
        planeGeoIds.push_back(i);
    }

    Part::TopoShape faceCompound;
    faceCompound.makeElementCompound(faceShapes);

    referenceFaceCoords->point.setNum(0);
    referenceFaceNormals->vector.setNum(0);
    referenceFaceset->coordIndex.setNum(0);
    referenceFaceset->partIndex.setNum(0);

    // Face borders are discarded.
    auto* tempLineset = new PartGui::SoBrepEdgeSet();
    tempLineset->ref();
    auto* tempPointset = new PartGui::SoBrepPointSet();
    tempPointset->ref();
    PartGui::ViewProviderPartExt::setupCoinGeometry(
        faceCompound.getShape(),
        referenceFaceCoords,
        referenceFaceset,
        referenceFaceNormals,
        tempLineset,
        tempPointset,
        Deviation.getValue(),
        AngularDeflection.getValue()
    );
    tempLineset->unref();
    tempPointset->unref();
}

std::string ViewProviderSketch3D::constraintSubName(int index)
{
    return Sketcher::PropertyConstraintList::getConstraintName(index);
}

int ViewProviderSketch3D::constraintIndexFromSubName(const std::string& subname)
{
    if (!subname.starts_with("Constraint")) {
        return -1;
    }
    return Sketcher::PropertyConstraintList::getIndexFromConstraintName(subname);
}

bool ViewProviderSketch3D::getElementPicked(const SoPickedPoint* pp, std::string& subname) const
{
    if (constraintCoinManager) {
        const int index = constraintCoinManager->getConstraintIndex(pp->getPath());
        if (index >= 0) {
            subname = constraintSubName(index);
            return true;
        }
    }

    const SoDetail* detail = pp->getDetail();
    if (!detail) {
        return false;
    }

    auto hit = [&](SoNode* node, SoType detailType) {
        return node && pp->getPath()->containsNode(node) && detail->getTypeId() == detailType;
    };

    const char* element = nullptr;
    // this is beause the referance plane is only view and follow part 1 based index
    // and other element is follow 0 based index
    int number = -1;

    if (hit(referenceFaceset, SoFaceDetail::getClassTypeId())) {
        element = "Face";
        int partIdx = static_cast<const SoFaceDetail*>(detail)->getPartIndex();
        if (partIdx >= 0 && partIdx < static_cast<int>(planeGeoIds.size())) {
            number = planeGeoIds[partIdx];
        }
    }
    else if (hit(referenceLineset, SoLineDetail::getClassTypeId())) {
        element = "Edge";
        number = static_cast<const SoLineDetail*>(detail)->getLineIndex();
    }
    else if (hit(referencePointset, SoPointDetail::getClassTypeId())) {
        element = "Vertex";
        number = static_cast<const SoPointDetail*>(detail)->getCoordinateIndex()
            - referencePointset->startIndex.getValue();
    }
    else {
        return PartGui::ViewProviderPart::getElementPicked(pp, subname);
    }

    if (number < 0) {
        return false;
    }
    subname = Sketcher3D::Sketch3DObject::referencePrefix() + element + std::to_string(number + 1);
    return true;
}

bool ViewProviderSketch3D::getDetailPath(
    const char* subname,
    SoFullPath* pPath,
    bool append,
    SoDetail*& det
) const
{
    if (subname && constraintCoinManager) {
        const int constraintIndex = constraintIndexFromSubName(subname);
        if (constraintIndex >= 0) {
            det = nullptr;
            if (!append) {
                return constraintCoinManager->hasConstraintVisual(constraintIndex);
            }
            pPath->append(pcRoot);
            return constraintCoinManager->appendDetailPath(constraintIndex, pPath);
        }
    }

    const auto& prefix = Sketcher3D::Sketch3DObject::referencePrefix();
    if (!subname || !std::string_view(subname).starts_with(prefix)) {
        return PartGui::ViewProviderPart::getDetailPath(subname, pPath, append, det);
    }

    auto [element, occIndex] = Part::TopoShape::getElementTypeAndIndex(subname + prefix.size());
    int index = static_cast<int>(occIndex) - 1;
    if (index < 0 || !referenceGeometryRoot) {
        return false;
    }

    std::unique_ptr<SoDetail> detail;

    if (element == "Edge") {
        auto* lineDetail = new SoLineDetail();
        lineDetail->setLineIndex(index);
        detail.reset(lineDetail);
    }
    else if (element == "Vertex") {
        auto* pointDetail = new SoPointDetail();
        pointDetail->setCoordinateIndex(index + referencePointset->startIndex.getValue());
        detail.reset(pointDetail);
    }
    else if (element == "Face") {
        auto it = std::find(planeGeoIds.begin(), planeGeoIds.end(), index);
        if (it != planeGeoIds.end()) {
            auto* faceDetail = new SoFaceDetail();
            faceDetail->setPartIndex(static_cast<int>(std::distance(planeGeoIds.begin(), it)));
            detail.reset(faceDetail);
        }
    }

    if (!detail) {
        return false;
    }

    if (append && pPath) {
        pPath->append(pcRoot);
        pPath->append(referenceGeometryRoot);
        pPath->append(referenceGeometrySwitch);
    }
    det = detail.release();
    return true;
}

Sketcher3D::Sketch3DObject* ViewProviderSketch3D::getSketch3DObject() const
{
    return static_cast<Sketcher3D::Sketch3DObject*>(getObject());
}

void ViewProviderSketch3D::updateData(const App::Property* prop)
{
    PartGui::ViewProviderPart::updateData(prop);
    auto* sketch = getSketch3DObject();
    if (prop == &sketch->ReferenceShape) {
        if (!getActiveReferencePlane()) {
            activeUserPlaneGeoId = -1;
        }
        updateReferenceGeometry();
    }

    if (prop == &sketch->Geometry || prop == &sketch->Constraints) {
        if (handler) {
            handler->clearCurrentPick();
        }
        resetLabelInteraction();
    }
    if (constraintCoinManager
        && (prop == &sketch->Constraints || prop == &sketch->Geometry || prop == &sketch->Placement)) {
        constraintCoinManager->redraw();
    }
    if (prop == &sketch->Constraints) {
        signalConstraintsChanged();
    }
    if (prop == &sketch->Shape || prop == &sketch->ReferenceShape) {
        Gui::Selection().clearSelection();
        signalElementsChanged();
    }
}

void ViewProviderSketch3D::setupContextMenu(QMenu* menu, QObject* receiver, const char* member)
{
    menu->addAction(tr("Edit 3D Sketch"), receiver, member);
    Gui::ViewProvider::setupContextMenu(menu, receiver, member);
}

bool ViewProviderSketch3D::onDelete(const std::vector<std::string>& subList)
{
    if (!isEditingSketch3D()) {
        return PartGui::ViewProviderPart::onDelete(subList);
    }

    auto* sketch = getSketch3DObject();
    std::vector<int> geoIds;
    std::vector<int> constraintIds;
    for (const auto& sub : subList) {
        const int constraintIndex = constraintIndexFromSubName(sub);
        if (constraintIndex >= 0) {
            constraintIds.push_back(constraintIndex);
            continue;
        }
        int geoId = sketch->resolveSubName(sub).GeoId;
        if (geoId >= 0) {
            geoIds.push_back(geoId);
        }
    }
    if (geoIds.empty() && constraintIds.empty()) {
        return false;
    }

    Gui::Selection().clearSelection();
    sketch->delConstraints(std::move(constraintIds));
    sketch->delGeometries(std::move(geoIds));
    sketch->recomputeFeature();
    return false;
}

bool ViewProviderSketch3D::setEdit(int ModNum)
{
    if (ModNum != ViewProviderSketch3D::Default) {
        return PartGui::ViewProviderPart::setEdit(ModNum);
    }

    if (Gui::Control().activeDialog()) {
        Base::Console().warning(
            "Sketcher3D: cannot enter edit mode while another task dialog is open.\n"
        );
        return false;
    }

    Gui::Selection().clearSelection();
    Gui::Selection().rmvPreselect();

    oldWb = Gui::Command::assureWorkbench(kEditingWorkbench);

    // save non edit toolbar state and switch to edit mode toolbars
    Gui::ToolBarManager::getInstance()->setState(
        nonEditModeToolbarNames(),
        Gui::ToolBarManager::State::SaveState
    );
    Gui::ToolBarManager::getInstance()->setState(
        editModeToolbarNames(),
        Gui::ToolBarManager::State::ForceAvailable
    );
    Gui::ToolBarManager::getInstance()->setState(
        nonEditModeToolbarNames(),
        Gui::ToolBarManager::State::ForceHidden
    );

    ensurePlaneOverlay();
    ensureSnapMarker();
    updateReferenceGeometry();
    snapManager = std::make_unique<SnapManager3D>(*this);

    constraintCoinManager = std::make_unique<EditModeConstraintCoinManager3D>(*this, *pcRoot);
    constraintCoinManager->redraw();

    auto* dlg = new TaskDlgEditSketch3D(this);
    Gui::Control().showDialog(dlg);
    setToolPanel(dlg->getToolPanel());

    return true;
}

void ViewProviderSketch3D::setEditViewer(Gui::View3DInventorViewer* viewer, int ModNum)
{
    PartGui::ViewProviderPart::setEditViewer(viewer, ModNum);
    // TODO: own selection drops box selection, need to work around or introduce oour own.
    viewer->setSelectionEnabled(false);
    updateReferenceGeometry();
}

void ViewProviderSketch3D::unsetEditViewer(Gui::View3DInventorViewer* viewer)
{
    viewer->setSelectionEnabled(true);
    PartGui::ViewProviderPart::unsetEditViewer(viewer);
}

void ViewProviderSketch3D::unsetEdit(int ModNum)
{
    if (ModNum != ViewProviderSketch3D::Default) {
        PartGui::ViewProviderPart::unsetEdit(ModNum);
        return;
    }

    purgeHandler();
    setToolPanel(nullptr);
    snapManager.reset();
    resetLabelInteraction();
    constraintCoinManager.reset();
    Gui::Selection().rmvPreselect();
    lastRenderedRefShape = Part::TopoShape();
    updateReferenceGeometry();

    if (snapMarker) {
        pcRoot->removeChild(snapMarker);
        snapMarker->unref();
        snapMarker = nullptr;
        snapMarkerSwitch = nullptr;
        snapMarkerXf = nullptr;
    }

    if (planeOverlay) {
        pcRoot->removeChild(planeOverlay);
        planeOverlay->unref();
        planeOverlay = nullptr;
        planeOverlayOrigin = nullptr;
        planeOverlayTransform = nullptr;
        planeOverlayScale = nullptr;
        spaceHandleTriad = nullptr;
    }

    Gui::ToolBarManager::getInstance()->setState(
        editModeToolbarNames(),
        Gui::ToolBarManager::State::RestoreDefault
    );
    Gui::ToolBarManager::getInstance()->setState(
        nonEditModeToolbarNames(),
        Gui::ToolBarManager::State::RestoreDefault
    );

    Gui::Control().closeDialog();

    // restore the workbench that was active before setEdit.
    if (!oldWb.empty()) {
        Gui::Command::assureWorkbench(oldWb.c_str());
        oldWb.clear();
    }
}

void ViewProviderSketch3D::activateHandler(std::unique_ptr<DrawSketchHandler3D> h)
{
    purgeHandler();
    constraintCoinManager->setLabelsPickable(false);
    handler = std::move(h);
    handler->activate(this);
}

void ViewProviderSketch3D::purgeHandler()
{
    if (handler) {
        hideSnapMarker();
        handler->quit();
        handler.reset();
    }
    constraintCoinManager->setLabelsPickable(true);
}

void ViewProviderSketch3D::setHandlerToolWidget(std::unique_ptr<Sketcher3DToolWidget> widget)
{
    toolPanel->setToolWidget(std::move(widget));
}

void ViewProviderSketch3D::clearHandlerToolWidget()
{
    toolPanel->clearToolWidget();
}

Sketcher3DToolWidget* ViewProviderSketch3D::handlerToolWidget() const
{
    return toolPanel->toolWidget();
}

bool ViewProviderSketch3D::tryActivatePickedPlane(const std::string& subName)
{
    auto* sketch = getSketch3DObject();
    Sketcher3D::GeoElementId3D id = sketch->resolveSubName(subName);
    if (!sketch->getGeometry<Sketcher3D::GeomReferencePlane3D>(id.GeoId)) {
        return false;
    }

    setActiveUserPlane(id.GeoId);
    return true;
}

bool ViewProviderSketch3D::mouseButtonPressed(
    int button,
    bool pressed,
    const SbVec2s& cursorPos,
    const Gui::View3DInventorViewer* viewer
)
{
    if (labelDrag.active) {
        if (button == SoMouseButtonEvent::BUTTON1 && !pressed) {
            commitLabelDrag();
        }
        else if (button == SoMouseButtonEvent::BUTTON2 && pressed) {
            endLabelDrag();
        }
        return true;
    }

    if (button != SoMouseButtonEvent::BUTTON1) {
        return false;
    }
    if (!pressed) {
        labelDrag.index = -1;
        if (handler) {
            updatePreselection(cursorPos, viewer);
            return handler->releaseButton();
        }
        selectPicked(cursorPos, viewer);
        return true;
    }

    // try dimension label / reference plane picking
    if (!handler) {
        std::string subName = getPickedSubName(cursorPos, viewer);
        int constraintIndex = constraintIndexFromSubName(subName);
        if (constraintIndex >= 0) {
            if (isLabelDoubleClick(constraintIndex)) {
                editConstraintDatum(constraintIndex);
                return true;
            }
            labelDrag.index = constraintIndex;
            labelDrag.start = cursorPos;
            return false;
        }
        return tryActivatePickedPlane(subName);
    }

    updatePreselection(cursorPos, viewer);
    Base::Vector3d p = snapPosition(projectToSketchPlane(cursorPos, viewer));
    hideSnapMarker();
    return handler->pressButton(p);
}

bool ViewProviderSketch3D::mouseMove(const SbVec2s& cursorPos, Gui::View3DInventorViewer* viewer)
{
    if (!handler && labelDrag.index >= 0) {
        if (!labelDrag.active) {
            if (SbVec2f(cursorPos - labelDrag.start).length()
                < static_cast<float>(QApplication::startDragDistance())) {
                return true;
            }
            beginLabelDrag();
        }
        if (placeLabelAtCursor(labelDrag.moved, cursorPos, viewer)) {
            constraintCoinManager->drawTemporary(labelDrag.index, labelDrag.moved);
        }
        return true;
    }

    updatePreselection(cursorPos, viewer);
    if (!handler) {
        return false;
    }

    if (handler->mouseMoveRaw(cursorPos, viewer)) {
        return true;
    }

    Base::Vector3d raw = projectToSketchPlane(cursorPos, viewer);
    updatePlaneOverlaySize(raw);
    Base::Vector3d p = snapPosition(raw);
    if (snapManager->isSnapped()) {
        showSnapMarker(p);
    }
    else {
        hideSnapMarker();
    }
    return handler->mouseMove(p);
}

bool ViewProviderSketch3D::keyPressed(bool pressed, int key)
{
    if (key == SoKeyboardEvent::ESCAPE) {
        if (labelDrag.active) {
            if (!pressed) {
                endLabelDrag();
            }
            return true;
        }
        if (handler) {
            return !pressed ? handler->keyPressed(key) : true;
        }
        if (!pressed && activeUserPlaneGeoId >= 0) {
            activeUserPlaneGeoId = -1;
            updatePlaneOverlay();
            return true;
        }
        return false;
    }

    if (!pressed) {
        return false;
    }
    if (key == SoKeyboardEvent::TAB) {
        cyclePlane();
        if (labelDrag.active) {
            labelDrag.moved.labelPlane = activeLabelPlane();
            constraintCoinManager->drawTemporary(labelDrag.index, labelDrag.moved);
        }
        else if (handler) {
            handler->keyPressed(key);
        }
        return true;
    }
    return handler && handler->keyPressed(key);
}

void ViewProviderSketch3D::setPreviewConstraint(const Sketcher3D::Constraint3D* preview)
{
    constraintCoinManager->setPreviewConstraint(preview);
}

bool ViewProviderSketch3D::placeLabelAtCursor(
    Sketcher3D::Constraint3D& c,
    const SbVec2s& cursorPos,
    const Gui::View3DInventorViewer* viewer
) const
{
    EditModeConstraintCoinManager3D::AnnotationFrame frame;
    if (!EditModeConstraintCoinManager3D::resolveAnnotationFrame(*getSketch3DObject(), c, frame)) {
        return false;
    }
    Base::Vector3d normal = frame.placement.getRotation().multVec(Base::Vector3d::UnitZ);
    Base::Vector3d hit = projectToPlane(cursorPos, viewer, frame.placement.getPosition(), normal);
    Base::Vector3d local;
    frame.placement.inverse().multVec(hit, local);
    c.LabelDistance = static_cast<float>(local.y);
    c.LabelPosition = static_cast<float>(local.x);
    return true;
}

void ViewProviderSketch3D::beginLabelDrag()
{
    labelDrag.moved = getSketch3DObject()->Constraints.getConstraints()[labelDrag.index];
    labelDrag.active = true;
    lastClickedLabel = -1;
}

void ViewProviderSketch3D::endLabelDrag()
{
    if (labelDrag.active) {
        constraintCoinManager->redraw();
    }
    labelDrag = {};
}

void ViewProviderSketch3D::resetLabelInteraction()
{
    endLabelDrag();
    lastClickedLabel = -1;
}

void ViewProviderSketch3D::commitLabelDrag()
{
    const int index = labelDrag.index;
    const Sketcher3D::Constraint3D moved = std::move(labelDrag.moved);
    labelDrag = {};

    commitDimension(
        getSketch3DObject(),
        moved,
        index,
        QT_TRANSLATE_NOOP("Command", "Move dimension label")
    );
}

bool ViewProviderSketch3D::isLabelDoubleClick(int index)
{
    const bool isDoubleClick = index == lastClickedLabel
        && labelClickTimer.elapsed() <= QApplication::doubleClickInterval();
    lastClickedLabel = isDoubleClick ? -1 : index;
    labelClickTimer.start();
    return isDoubleClick;
}

void ViewProviderSketch3D::editConstraintDatum(int index)
{
    Sketcher3D::Constraint3D constraint = getSketch3DObject()->Constraints.getConstraints()[index];
    if (!promptDimensionValue(constraint)) {
        return;
    }

    commitDimension(getSketch3DObject(), constraint, index);
}

const Sketcher3D::GeomReferencePlane3D* ViewProviderSketch3D::getActiveReferencePlane() const
{
    if (activeUserPlaneGeoId < 0) {
        return nullptr;
    }
    return getSketch3DObject()->getGeometry<Sketcher3D::GeomReferencePlane3D>(activeUserPlaneGeoId);
}

Sketcher3D::CardinalPlane ViewProviderSketch3D::activeLabelPlane() const
{
    if (!activeFrame.isUserPlane) {
        return activeBasePlane;
    }
    double x = std::abs(activeFrame.normal.x);
    double y = std::abs(activeFrame.normal.y);
    double z = std::abs(activeFrame.normal.z);
    if (z >= x && z >= y) {
        return Sketcher3D::CardinalPlane::XY;
    }
    return x >= y ? Sketcher3D::CardinalPlane::YZ : Sketcher3D::CardinalPlane::ZX;
}

void ViewProviderSketch3D::cyclePlane()
{
    const int next = (static_cast<int>(activeBasePlane) + 1) % 3;
    setActiveBasePlane(static_cast<Sketcher3D::CardinalPlane>(next));
}

void ViewProviderSketch3D::setActiveBasePlane(Sketcher3D::CardinalPlane p)
{
    activeBasePlane = p;
    activeUserPlaneGeoId = -1;
    updatePlaneOverlay();
}

void ViewProviderSketch3D::setActiveUserPlane(int geoId)
{
    activeUserPlaneGeoId = geoId;
    updatePlaneOverlay();
}

void ViewProviderSketch3D::updateActivePlaneFrame()
{
    activeFrame.isUserPlane = false;
    activeFrame.geoId = -1;

    if (auto* plane = getActiveReferencePlane()) {
        activeFrame.isUserPlane = true;
        activeFrame.geoId = activeUserPlaneGeoId;
        activeFrame.origin = plane->getLocation();
        activeFrame.xAxis = plane->getXDir();
        activeFrame.normal = plane->getDir();
        activeFrame.yAxis = plane->getYDir();
        return;
    }

    activeFrame.origin = planeBase;
    switch (activeBasePlane) {
        case Sketcher3D::CardinalPlane::XY:
            activeFrame.xAxis = Base::Vector3d::UnitX;
            activeFrame.yAxis = Base::Vector3d::UnitY;
            activeFrame.normal = Base::Vector3d::UnitZ;
            break;
        case Sketcher3D::CardinalPlane::YZ:
            activeFrame.xAxis = Base::Vector3d::UnitY;
            activeFrame.yAxis = Base::Vector3d::UnitZ;
            activeFrame.normal = Base::Vector3d::UnitX;
            break;
        case Sketcher3D::CardinalPlane::ZX:
            activeFrame.xAxis = Base::Vector3d::UnitZ;
            activeFrame.yAxis = Base::Vector3d::UnitX;
            activeFrame.normal = Base::Vector3d::UnitY;
            break;
    }
}

void ViewProviderSketch3D::updatePlaneOverlayTransform()
{
    const auto& frame = getActivePlaneFrame();
    planeOverlayOrigin->translation.setValue(frame.origin.x, frame.origin.y, frame.origin.z);

    auto rot = Base::Rotation::makeRotationByAxes(frame.xAxis, Base::Vector3d(), frame.normal, "ZXY");
    planeOverlayTransform->rotation.setValue(Base::convertTo<SbRotation>(rot));

    spaceHandleTriad->axes.setValue(spaceHandleTriadAxesForPlane(activeBasePlane));
}

void ViewProviderSketch3D::setPlaneBase(const Base::Vector3d& base)
{
    if (activeFrame.isUserPlane) {
        return;
    }
    planeBase = base;
    updatePlaneOverlay();
}

void ViewProviderSketch3D::ensurePlaneOverlay()
{
    if (planeOverlay) {
        updatePlaneOverlay();
        return;
    }

    planeOverlay = new SoSeparator();
    planeOverlay->setName("Sketcher3DPlaneOverlay");
    planeOverlay->ref();
    planeOverlay->renderCaching = SoSeparator::OFF;

    auto* pick = new SoPickStyle();
    pick->style.setValue(SoPickStyle::UNPICKABLE);
    planeOverlay->addChild(pick);

    planeOverlayOrigin = new SoTranslation();
    planeOverlay->addChild(planeOverlayOrigin);

    auto* planeSep = new SoSeparator();
    planeOverlayTransform = new SoTransform();
    planeSep->addChild(planeOverlayTransform);

    auto* quadSep = new SoSeparator();
    quadSep->setName("Sketcher3DPlaneQuad");

    auto* material = new SoMaterial();
    setDiffuseColor(material, kPlaneOverlayColor);
    material->transparency.setValue(kPlaneTransparency);
    quadSep->addChild(material);

    auto* style = new SoDrawStyle();
    style->style.setValue(SoDrawStyle::FILLED);
    quadSep->addChild(style);

    planeOverlayScale = new SoScale();
    quadSep->addChild(planeOverlayScale);

    auto* coords = new SoCoordinate3();
    coords->point.setNum(kPlaneQuadVertexCount);
    SbVec3f* pts = coords->point.startEditing();
    pts[0] = {-1.0F, -1.0F, 0.0F};
    pts[1] = {1.0F, -1.0F, 0.0F};
    pts[2] = {1.0F, 1.0F, 0.0F};
    pts[3] = {-1.0F, 1.0F, 0.0F};
    coords->point.finishEditing();
    quadSep->addChild(coords);

    auto* face = new SoFaceSet();
    face->numVertices.setNum(1);
    face->numVertices.set1Value(0, kPlaneQuadVertexCount);
    quadSep->addChild(face);

    planeSep->addChild(quadSep);
    planeOverlay->addChild(planeSep);

    using Part = Gui::SoFCPlacementIndicatorKit::Part;
    spaceHandleTriad = new Gui::SoFCPlacementIndicatorKit();
    spaceHandleTriad->setName("Sketcher3DSpaceHandleTriad");
    spaceHandleTriad->parts.setValue(Part::Axes | Part::ArrowHeads);
    spaceHandleTriad->axisLength.setValue(2);
    planeOverlay->addChild(spaceHandleTriad);

    pcRoot->addChild(planeOverlay);
    updatePlaneOverlay();
}

void ViewProviderSketch3D::updatePlaneOverlay()
{
    updateActivePlaneFrame();
    updatePlaneOverlayTransform();
}

void ViewProviderSketch3D::updatePlaneOverlaySize(const Base::Vector3d& cursorPos)
{
    float size = planeSizeFromFrame(getActivePlaneFrame(), cursorPos);
    planeOverlayScale->scaleFactor.setValue(size, size, 1.0F);
}

Base::Vector3d ViewProviderSketch3D::projectToSketchPlane(
    const SbVec2s& cursorPx,
    const Gui::View3DInventorViewer* viewer
) const
{
    const auto& frame = getActivePlaneFrame();
    return projectToPlane(cursorPx, viewer, frame.origin, frame.normal);
}

Base::Vector3d ViewProviderSketch3D::projectToPlane(
    const SbVec2s& cursorPx,
    const Gui::View3DInventorViewer* viewer,
    const Base::Vector3d& origin,
    const Base::Vector3d& normal
) const
{
    SbVec3f rayStart;
    SbVec3f rayEnd;
    viewer->projectPointToLine(cursorPx, rayStart, rayEnd);

    Base::Placement invPlm = App::GeoFeature::getGlobalPlacement(getSketch3DObject()).inverse();
    Base::Vector3d localStart;
    Base::Vector3d localEnd;
    invPlm.multVec(Base::Vector3d(rayStart[0], rayStart[1], rayStart[2]), localStart);
    invPlm.multVec(Base::Vector3d(rayEnd[0], rayEnd[1], rayEnd[2]), localEnd);

    SbPlane plane(Base::convertTo<SbVec3f>(normal), Base::convertTo<SbVec3f>(origin));

    SbVec3f hit;
    if (!plane.intersect(
            SbLine(Base::convertTo<SbVec3f>(localStart), Base::convertTo<SbVec3f>(localEnd)),
            hit
        )) {
        SbVec3f fp = viewer->getPointOnFocalPlane(cursorPx);
        Base::Vector3d localFp;
        invPlm.multVec(Base::Vector3d(fp[0], fp[1], fp[2]), localFp);
        return localFp;
    }
    return Base::Vector3d(hit[0], hit[1], hit[2]);
}

void ViewProviderSketch3D::updatePreselection(
    const SbVec2s& cursorPos,
    const Gui::View3DInventorViewer* viewer
)
{
    auto* sketch = getSketch3DObject();
    SbVec3f pt;
    const std::string subName = getPickedSubName(cursorPos, viewer, &pt);
    preselection = sketch->resolveSubName(subName);

    if (subName.empty()) {
        Gui::Selection().rmvPreselect();
        return;
    }
    Gui::Selection().setPreselect(
        sketch->getDocument()->getName(),
        sketch->getNameInDocument(),
        subName.c_str(),
        pt[0],
        pt[1],
        pt[2]
    );
}

Base::Vector3d ViewProviderSketch3D::snapPosition(const Base::Vector3d& raw)
{
    snapManager->snap(raw, preselection);
    return snapManager->position();
}

std::string ViewProviderSketch3D::getPickedSubName(
    const SbVec2s& cursorPx,
    const Gui::View3DInventorViewer* viewer,
    SbVec3f* pickedPoint
) const
{
    std::unique_ptr<SoPickedPoint> point(getPointOnRay(cursorPx, viewer));
    if (!point) {
        return {};
    }

    std::string subName;
    if (!getElementPicked(point.get(), subName)) {
        return {};
    }
    if (pickedPoint) {
        *pickedPoint = point->getPoint();
    }
    return subName;
}

void ViewProviderSketch3D::selectPicked(const SbVec2s& cursorPos, const Gui::View3DInventorViewer* viewer)
{
    auto* sketch = getSketch3DObject();
    const char* docName = sketch->getDocument()->getName();
    const char* objName = sketch->getNameInDocument();
    bool ctrl = QApplication::keyboardModifiers() & Qt::ControlModifier;

    SbVec3f pt;
    std::string subName = getPickedSubName(cursorPos, viewer, &pt);
    if (!ctrl) {
        Gui::Selection().clearSelection();
    }
    if (subName.empty()) {
        return;
    }
    if (ctrl && Gui::Selection().isSelected(sketch, subName.c_str())) {
        Gui::Selection().rmvSelection(docName, objName, subName.c_str());
        return;
    }
    Gui::Selection().addSelection(docName, objName, subName.c_str(), pt[0], pt[1], pt[2]);
}

void ViewProviderSketch3D::ensureSnapMarker()
{
    if (snapMarker) {
        return;
    }
    snapMarker = new SoSeparator();
    snapMarker->setName("Sketcher3DSnapMarker");
    snapMarker->ref();
    snapMarker->renderCaching = SoSeparator::OFF;

    snapMarkerSwitch = new SoSwitch();
    snapMarkerSwitch->whichChild = SO_SWITCH_NONE;
    snapMarker->addChild(snapMarkerSwitch);

    auto* content = new SoSeparator();

    auto* pick = new SoPickStyle();
    pick->style.setValue(SoPickStyle::UNPICKABLE);
    content->addChild(pick);

    auto* material = new SoMaterial();
    setDiffuseColor(material, kSnapMarkerDiffuseColor);
    setEmissiveColor(material, kSnapMarkerEmissiveColor);
    content->addChild(material);

    snapMarkerXf = new SoTranslation();
    content->addChild(snapMarkerXf);

    auto* sphere = new SoSphere();
    sphere->radius.setValue(kSnapMarkerRadius);
    content->addChild(sphere);

    snapMarkerSwitch->addChild(content);

    pcRoot->addChild(snapMarker);
}

void ViewProviderSketch3D::hideSnapMarker()
{
    snapMarkerSwitch->whichChild = SO_SWITCH_NONE;
}

void ViewProviderSketch3D::showSnapMarker(const Base::Vector3d& pos)
{
    snapMarkerXf->translation.setValue(pos.x, pos.y, pos.z);
    snapMarkerSwitch->whichChild = 0;
}
