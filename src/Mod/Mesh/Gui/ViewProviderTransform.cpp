// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2004 Werner Mayer <wmayer[at]users.sourceforge.net>     *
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

#include <QtGlobal>
#include <Inventor/manips/SoTransformerManip.h>
#include <Inventor/nodes/SoDrawStyle.h>
#include <Inventor/nodes/SoMaterial.h>
#include <Inventor/nodes/SoNormalBinding.h>
#include <Inventor/nodes/SoSeparator.h>


#include <Gui/Selection/SoFCSelection.h>
#include <Mod/Mesh/App/MeshFeature.h>

#include "ViewProviderTransform.h"


using namespace MeshGui;
using Mesh::Feature;

PROPERTY_SOURCE(MeshGui::ViewProviderMeshTransform, MeshGui::ViewProviderMesh)

ViewProviderMeshTransform::ViewProviderMeshTransform()
{
    // NOLINTBEGIN
    pcTransformerDragger = new SoTransformerManip();
    pcTransformerDragger->ref();
    // NOLINTEND
}

ViewProviderMeshTransform::~ViewProviderMeshTransform()
{
    pcTransformerDragger->unref();
}

void ViewProviderMeshTransform::attach(App::DocumentObject* obj)
{
    // creates the standard viewing modes
    ViewProviderMesh::attach(obj);

    auto pcEditRoot = new SoSeparator();

    // flat shaded (Normal) ------------------------------------------
    auto pcFlatStyle = new SoDrawStyle();
    pcFlatStyle->style = SoDrawStyle::FILLED;
    auto pcBinding = new SoNormalBinding();
    pcBinding->value = SoNormalBinding::PER_FACE;

    pcEditRoot->addChild(pcTransformerDragger);
    pcEditRoot->addChild(pcFlatStyle);
    pcEditRoot->addChild(pcShapeMaterial);
    pcEditRoot->addChild(pcBinding);
    pcEditRoot->addChild(pcHighlight);

    // adding to the switch
    addDisplayMaskMode(pcEditRoot, "Edit");
}

void ViewProviderMeshTransform::updateData(const App::Property* prop)
{
    ViewProviderMesh::updateData(prop);
}

void ViewProviderMeshTransform::setDisplayMode(const char* ModeName)
{
    if (strcmp("Transform", ModeName) == 0) {
        setDisplayMaskMode("Edit");
    }
    ViewProviderMesh::setDisplayMode(ModeName);
}

const char* ViewProviderMeshTransform::getDefaultDisplayMode() const
{
    return "Transform";
}

std::vector<std::string> ViewProviderMeshTransform::getDisplayModes() const
{
    std::vector<std::string> StrList = ViewProviderMesh::getDisplayModes();
    StrList.emplace_back(QT_TRANSLATE_NOOP("DisplayModes", "Transform"));
    return StrList;
}
