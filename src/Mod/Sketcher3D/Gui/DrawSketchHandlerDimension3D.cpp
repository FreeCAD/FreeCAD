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

#include <Mod/Sketcher3D/App/Sketch3DObject.h>

#include "DrawSketchHandlerDimension3D.h"
#include "EditModeConstraintCoinManager3D.h"
#include "Utils.h"
#include "ViewProviderSketch3D.h"

using namespace Sketcher3D;
using namespace Sketcher3DGui;

DrawSketchHandlerDimension3D::DrawSketchHandlerDimension3D(
    Constraint3D::Constraint3DType t,
    std::vector<GeoElementId3D> preselected
)
    : type(t)
    , preselection(std::move(preselected))
{}

void DrawSketchHandlerDimension3D::onActivated()
{
    if (!preselection.empty() && !rebuildCandidate()) {
        clearCurrentPick();
        Base::Console().warning("Sketcher3D: the selection does not form this dimension.\n");
    }
}

bool DrawSketchHandlerDimension3D::rebuildCandidate()
{
    GeoElementId3D& first = preselection.front();
    // distance from a point waits for the second pick.
    if (type == Constraint3D::Distance3D && preselection.size() == 1
        && (first.Kind == GeoKind::Point || first.Pos != PointPos::none)) {
        return true;
    }

    candidate.Type = type;
    candidate.labelPlane = getSketchVP()->activeLabelPlane();
    if (preselection.size() == 1 && first.Kind == GeoKind::Line && first.Pos == PointPos::none) {
        candidate.setElements({
            GeoElementId3D(first.GeoId, PointPos::start, GeoKind::Line),
            GeoElementId3D(first.GeoId, PointPos::end, GeoKind::Line),
        });
    }
    else {
        candidate.setElements(preselection);
    }

    EditModeConstraintCoinManager3D::AnnotationFrame frame;
    if (!EditModeConstraintCoinManager3D::resolveAnnotationFrame(*getSketch(), candidate, frame)) {
        return false;
    }
    // xAxis is the measuring direction, so this is the length or the signed X/Y/Z distance.
    const Base::Vector3d xAxis = frame.placement.getRotation().multVec(Base::Vector3d::UnitX);
    candidate.Value = (frame.p2 - frame.p1).Dot(xAxis);
    placing = true;
    getSketchVP()->setPreviewConstraint(&candidate);
    return true;
}

void DrawSketchHandlerDimension3D::clearCurrentPick()
{
    preselection.clear();
    placing = false;
    if (auto* vp = getSketchVP()) {
        vp->setPreviewConstraint(nullptr);
    }
}

bool DrawSketchHandlerDimension3D::mouseMoveRaw(
    const SbVec2s& cursorPos,
    const Gui::View3DInventorViewer* viewer
)
{
    if (!placing) {
        return true;
    }
    auto* vp = getSketchVP();
    candidate.labelPlane = vp->activeLabelPlane();
    if (vp->placeLabelAtCursor(candidate, cursorPos, viewer)) {
        vp->setPreviewConstraint(&candidate);
    }
    return true;
}

bool DrawSketchHandlerDimension3D::pressButton(const Base::Vector3d& /*pos*/)
{
    return true;
}

bool DrawSketchHandlerDimension3D::releaseButton()
{
    auto entity = getPreselection();
    bool secondPoint = placing && candidate.getElements().size() == 1
        && entity != preselection.front()
        && (entity.Kind == GeoKind::Point || entity.Pos != PointPos::none);
    if (placing && !secondPoint) {
        bool accepted = promptDimensionValue(candidate);
        clearCurrentPick();
        if (accepted) {
            commitDimension(getSketch(), candidate);
        }
        return true;
    }

    if (!entity.isValid()
        || std::find(preselection.begin(), preselection.end(), entity) != preselection.end()) {
        return true;
    }
    preselection.push_back(entity);
    if (!rebuildCandidate()) {
        preselection.pop_back();
    }
    return true;
}

bool DrawSketchHandlerDimension3D::keyPressed(int key)
{
    if (key == SoKeyboardEvent::ESCAPE && !preselection.empty()) {
        clearCurrentPick();
        return true;
    }
    if (key == SoKeyboardEvent::TAB && placing) {
        candidate.labelPlane = getSketchVP()->activeLabelPlane();
        getSketchVP()->setPreviewConstraint(&candidate);
        return true;
    }
    return DrawSketchHandler3D::keyPressed(key);
}
