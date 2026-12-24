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


#pragma once

#include <vector>

#include <Inventor/SbColor.h>

#include <Base/Placement.h>
#include <Base/Vector3D.h>
#include <Gui/Selection/Selection.h>

namespace Sketcher3D
{
class Constraint3D;
class Sketch3DObject;
}  // namespace Sketcher3D

class SoAnnotation;
class SoFullPath;
class SoGroup;
class SoMatrixTransform;
class SoPath;
class SoPickStyle;
class SoSeparator;
class SoSwitch;

namespace Gui
{
class SoDatumLabel;
}  // namespace Gui

namespace Sketcher3DGui
{

class ViewProviderSketch3D;

/**
 * Draws 3D sketch dimensions in edit mode.
 */
class EditModeConstraintCoinManager3D: public Gui::SelectionObserver
{
public:
    struct AnnotationFrame
    {
        Base::Placement placement;
        Base::Vector3d p1;
        Base::Vector3d p2;
    };

    EditModeConstraintCoinManager3D(ViewProviderSketch3D& vp, SoGroup& parent);
    ~EditModeConstraintCoinManager3D() override;

    EditModeConstraintCoinManager3D(const EditModeConstraintCoinManager3D&) = delete;
    EditModeConstraintCoinManager3D& operator=(const EditModeConstraintCoinManager3D&) = delete;

    /// Redraw all dimensions from the sketch.
    void redraw();

    /// Pass nullptr to hide the preview.
    void setPreviewConstraint(const Sketcher3D::Constraint3D* preview);

    /// Draw slot while dragging its label.
    void drawTemporary(int index, const Sketcher3D::Constraint3D& c);

    void setLabelsPickable(bool pickable);
    int getConstraintIndex(const SoPath* path) const;
    bool hasConstraintVisual(int index) const;
    bool appendDetailPath(int index, SoFullPath* path) const;

    static bool resolveAnnotationFrame(
        const Sketcher3D::Sketch3DObject& sketch,
        const Sketcher3D::Constraint3D& c,
        AnnotationFrame& out
    );

private:
    struct DimensionSlot
    {
        SoSeparator* group {nullptr};
        SoSwitch* visibility {nullptr};
        SoMatrixTransform* plane {nullptr};
        Gui::SoDatumLabel* label {nullptr};
    };

    DimensionSlot createSlot();
    void rebuildSlots();
    void populateSlot(DimensionSlot& slot, const Sketcher3D::Constraint3D& constraint);
    void onSelectionChanged(const Gui::SelectionChanges& msg) override;

    ViewProviderSketch3D& viewProvider;
    SoGroup& parentGroup;
    SoAnnotation* overlayRoot {nullptr};
    SoSeparator* slotsRoot {nullptr};
    SoPickStyle* labelPick {nullptr};

    std::vector<DimensionSlot> slots;
    DimensionSlot previewSlot;

    SbColor dimColor;
    SbColor nonDrivingDimColor;
    SbColor preselectColor;
    SbColor selectColor;
    int labelFontSize;
};

}  // namespace Sketcher3DGui
