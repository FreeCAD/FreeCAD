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

#include <cmath>

#include <Precision.hxx>

#include <Inventor/SoFullPath.h>
#include <Inventor/nodes/SoAnnotation.h>
#include <Inventor/nodes/SoMatrixTransform.h>
#include <Inventor/nodes/SoPickStyle.h>
#include <Inventor/nodes/SoSeparator.h>
#include <Inventor/nodes/SoSwitch.h>

#include <QApplication>
#include <QFontMetricsF>
#include <QScreen>

#include <App/Application.h>
#include <Base/Placement.h>
#include <Base/Quantity.h>
#include <Gui/SoDatumLabel.h>
#include <Gui/Utilities.h>
#include <Mod/Sketcher3D/App/Sketch3DObject.h>

#include "EditModeConstraintCoinManager3D.h"
#include "ViewProviderSketch3D.h"

using namespace Sketcher3D;
using namespace Sketcher3DGui;

bool EditModeConstraintCoinManager3D::resolveAnnotationFrame(
    const Sketch3DObject& sketch,
    const Constraint3D& c,
    AnnotationFrame& out
)
{
    // Dont know why i did this but it works
    const auto axis = static_cast<unsigned short>(c.Type - Constraint3D::DistanceX3D);
    const bool alongAxis = axis < 3;
    if (!alongAxis && c.Type != Constraint3D::Distance3D) {
        return false;
    }

    const auto& els = c.getElements();
    Base::Vector3d p1;
    Base::Vector3d p2;
    if (alongAxis && els.size() == 1) {
        // One point: measured from the origin along the axis.
        if (!sketch.getPointAt(els[0], p2)) {
            return false;
        }
        p1 = p2;
        p1[axis] = 0.0;
    }
    else if (els.size() != 2 || !sketch.getPointAt(els[0], p1) || !sketch.getPointAt(els[1], p2)) {
        return false;
    }

    Base::Vector3d dimDir = p2 - p1;
    if (alongAxis) {
        dimDir = Base::Vector3d();
        dimDir[axis] = 1.0;
    }
    if (dimDir.Length() <= Precision::Confusion()) {
        return false;
    }

    Base::Vector3d normal = Base::Vector3d::UnitZ;
    if (c.labelPlane == CardinalPlane::YZ) {
        normal = Base::Vector3d::UnitX;
    }
    else if (c.labelPlane == CardinalPlane::ZX) {
        normal = Base::Vector3d::UnitY;
    }

    auto rot = Base::Rotation::makeRotationByAxes(dimDir, Base::Vector3d(), normal, "XZY");

    out.placement = Base::Placement((p1 + p2) * 0.5, rot);
    out.p1 = p1;
    out.p2 = p2;
    return true;
}

EditModeConstraintCoinManager3D::EditModeConstraintCoinManager3D(ViewProviderSketch3D& vp, SoGroup& parent)
    : Gui::SelectionObserver(&vp)
    , viewProvider(vp)
    , parentGroup(parent)
    , overlayRoot(new SoAnnotation())
    , slotsRoot(new SoSeparator())
    , labelPick(new SoPickStyle())
{
    ParameterGrp::handle hGrp = App::GetApplication().GetParameterGroupByPath(
        "User parameter:BaseApp/Preferences/View"
    );
    auto readColor = [&](const char* key, SbColor& color) {
        float transparency = 0.F;
        color.setPackedValue(
            static_cast<uint32_t>(hGrp->GetUnsigned(key, color.getPackedValue())),
            transparency
        );
    };
    readColor("ConstrainedDimColor", dimColor);
    readColor("NonDrivingConstrDimColor", nonDrivingDimColor);
    readColor("HighlightColor", preselectColor);
    readColor("SelectionColor", selectColor);
    // Same as the 2D Sketcher: pref is in pixels, SoDatumLabel wants points.
    if (const QScreen* screen = QApplication::primaryScreen()) {
        const double defaultPixels = QFontMetricsF(QApplication::font()).height();
        const double pixels = hGrp->GetInt("EditSketcherFontSize", std::lround(defaultPixels));
        labelFontSize = static_cast<int>(
            std::lround(pixels * screen->devicePixelRatio() * 72.0 / screen->logicalDotsPerInchX())
        );
    }

    // Shared by all labels, ref'd so it outlives the slots.
    labelPick->ref();
    labelPick->style = SoPickStyle::SHAPE_ON_TOP;

    overlayRoot->ref();
    overlayRoot->renderCaching = SoSeparator::OFF;
    // Only labels are pickable.
    auto* unpickable = new SoPickStyle();
    unpickable->style = SoPickStyle::UNPICKABLE;
    overlayRoot->addChild(unpickable);

    slotsRoot->renderCaching = SoSeparator::OFF;
    overlayRoot->addChild(slotsRoot);
    previewSlot = createSlot();
    overlayRoot->addChild(previewSlot.group);
    parentGroup.addChild(overlayRoot);
}

EditModeConstraintCoinManager3D::~EditModeConstraintCoinManager3D()
{
    parentGroup.removeChild(overlayRoot);
    overlayRoot->unref();
    labelPick->unref();
}

EditModeConstraintCoinManager3D::DimensionSlot EditModeConstraintCoinManager3D::createSlot()
{
    DimensionSlot slot;
    slot.group = new SoSeparator();
    slot.visibility = new SoSwitch();
    slot.visibility->whichChild = SO_SWITCH_NONE;
    slot.group->addChild(slot.visibility);

    slot.visibility->addChild(labelPick);
    slot.plane = new SoMatrixTransform();
    slot.visibility->addChild(slot.plane);
    slot.label = new Gui::SoDatumLabel();
    // Every dimension measures along local X.
    slot.label->datumtype = Gui::SoDatumLabel::DISTANCEX;
    slot.label->size = labelFontSize;
    slot.visibility->addChild(slot.label);
    return slot;
}

void EditModeConstraintCoinManager3D::rebuildSlots()
{
    auto* sketch = viewProvider.getSketch3DObject();
    if (!sketch) {
        return;
    }
    const auto& constraints = sketch->Constraints.getConstraints();
    slotsRoot->removeAllChildren();
    slots.clear();
    // TODO: draw the other constraint types too.
    for (std::size_t i = 0; i < constraints.size(); ++i) {
        slots.push_back(createSlot());
        slotsRoot->addChild(slots.back().group);
    }
    redraw();
}

void EditModeConstraintCoinManager3D::redraw()
{
    auto* sketch = viewProvider.getSketch3DObject();
    if (!sketch) {
        return;
    }
    const auto& constraints = sketch->Constraints.getConstraints();
    if (slots.size() != constraints.size()) {
        rebuildSlots();
        return;
    }
    for (std::size_t i = 0; i < constraints.size(); ++i) {
        populateSlot(slots[i], constraints[i]);
    }
}

void EditModeConstraintCoinManager3D::setLabelsPickable(bool pickable)
{
    labelPick->style = pickable ? SoPickStyle::SHAPE_ON_TOP : SoPickStyle::UNPICKABLE;
}

void EditModeConstraintCoinManager3D::setPreviewConstraint(const Constraint3D* preview)
{
    if (!preview) {
        previewSlot.visibility->whichChild = SO_SWITCH_NONE;
        return;
    }
    populateSlot(previewSlot, *preview);
}

void EditModeConstraintCoinManager3D::drawTemporary(int index, const Constraint3D& c)
{
    if (hasConstraintVisual(index)) {
        populateSlot(slots[index], c);
    }
}

void EditModeConstraintCoinManager3D::populateSlot(DimensionSlot& slot, const Constraint3D& c)
{
    auto* sketch = viewProvider.getSketch3DObject();
    if (!sketch) {
        return;
    }

    AnnotationFrame frame;
    if (!resolveAnnotationFrame(*sketch, c, frame)) {
        slot.visibility->whichChild = SO_SWITCH_NONE;
        return;
    }

    slot.plane->matrix = Base::convertTo<SbMatrix>(frame.placement.toMatrix());

    // Points off the label plane get projected onto it.
    const Base::Placement worldToLocal = frame.placement.inverse();
    auto toLocal = [&](const Base::Vector3d& p) {
        Base::Vector3d local;
        worldToLocal.multVec(p, local);
        return SbVec3f(float(local.x), float(local.y), 0.F);
    };
    SbVec3f pnts[] = {toLocal(frame.p1), toLocal(frame.p2)};
    // SoDatumLabel wants the points in increasing x.
    if (pnts[1][0] < pnts[0][0]) {
        std::swap(pnts[0], pnts[1]);
    }
    slot.label->pnts.setValues(0, 2, pnts);

    Base::Rotation worldRot = sketch->globalPlacement().getRotation() * frame.placement.getRotation();
    slot.label->norm = Base::convertTo<SbVec3f>(worldRot.multVec(Base::Vector3d::UnitZ));
    slot.label->param1 = c.LabelDistance;
    slot.label->param2 = c.LabelPosition;
    slot.label->string = Base::Quantity(c.Value, Base::Unit::Length).getUserString().c_str();
    slot.label->textColor = c.isDriving ? dimColor : nonDrivingDimColor;
    slot.visibility->whichChild = SO_SWITCH_ALL;
}

void EditModeConstraintCoinManager3D::onSelectionChanged(const Gui::SelectionChanges& msg)
{
    // Clear has no subname, so reset all.
    if (msg.Type == Gui::SelectionChanges::ClrSelection) {
        redraw();
        return;
    }
    auto* sketch = viewProvider.getSketch3DObject();
    if (!sketch || msg.Object.getObjectName() != sketch->getNameInDocument()) {
        return;
    }
    const int index = ViewProviderSketch3D::constraintIndexFromSubName(msg.pSubName);
    if (!hasConstraintVisual(index)) {
        return;
    }
    if (msg.Type == Gui::SelectionChanges::SetPreselect) {
        slots[index].label->textColor = preselectColor;
    }
    else if (Gui::Selection().isSelected(sketch, msg.pSubName)) {
        slots[index].label->textColor = selectColor;
    }
    else {
        const bool driving = sketch->Constraints.getConstraints()[index].isDriving;
        slots[index].label->textColor = driving ? dimColor : nonDrivingDimColor;
    }
}

int EditModeConstraintCoinManager3D::getConstraintIndex(const SoPath* path) const
{
    if (!path) {
        return -1;
    }
    const int at = path->findNode(slotsRoot);
    if (at < 0 || at + 1 >= path->getLength()) {
        return -1;
    }
    return path->getIndex(at + 1);
}

bool EditModeConstraintCoinManager3D::hasConstraintVisual(int index) const
{
    return index >= 0 && index < static_cast<int>(slots.size())
        && slots[index].visibility->whichChild.getValue() == SO_SWITCH_ALL;
}

bool EditModeConstraintCoinManager3D::appendDetailPath(int index, SoFullPath* path) const
{
    if (!path || !hasConstraintVisual(index)) {
        return false;
    }
    path->append(overlayRoot);
    path->append(slotsRoot);
    path->append(slots[index].group);
    path->append(slots[index].visibility);
    path->append(slots[index].label);
    return true;
}
