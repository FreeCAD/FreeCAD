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

#include <Mod/Sketcher3D/App/Constraint3D.h>
#include <Mod/Sketcher3D/App/GeoEnum3D.h>

#include "DrawSketchHandler3D.h"

namespace Sketcher3DGui
{

/// Pick geometry, place the label and enter the distance.
class Sketcher3DGuiExport DrawSketchHandlerDimension3D: public DrawSketchHandler3D
{
public:
    DrawSketchHandlerDimension3D(
        Sketcher3D::Constraint3D::Constraint3DType type,
        std::vector<Sketcher3D::GeoElementId3D> preselection
    );

    bool mouseMoveRaw(const SbVec2s& cursorPos, const Gui::View3DInventorViewer* viewer) override;
    bool pressButton(const Base::Vector3d& pos) override;
    bool releaseButton() override;
    bool keyPressed(int key) override;
    void clearCurrentPick() override;

protected:
    void onActivated() override;

private:
    bool rebuildCandidate();

    Sketcher3D::Constraint3D::Constraint3DType type;
    std::vector<Sketcher3D::GeoElementId3D> preselection;
    bool placing {false};
    Sketcher3D::Constraint3D candidate;
};

}  // namespace Sketcher3DGui
