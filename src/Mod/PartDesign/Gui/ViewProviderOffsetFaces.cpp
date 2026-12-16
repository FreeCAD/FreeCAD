// SPDX-License-Identifier: LGPL-2.1-or-later

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/


#include "TaskOffsetFacesParameters.h"
#include "ViewProviderOffsetFaces.h"

using namespace PartDesignGui;

PROPERTY_SOURCE(PartDesignGui::ViewProviderOffsetFaces, PartDesignGui::ViewProviderDressUp)


const std::string& ViewProviderOffsetFaces::featureName() const
{
    static const std::string name = "OffsetFaces";
    return name;
}

void ViewProviderOffsetFaces::setupContextMenu(QMenu* menu, QObject* receiver, const char* member)
{
    addDefaultAction(menu, QObject::tr("Edit Offset Faces"));
    PartDesignGui::ViewProvider::setupContextMenu(menu, receiver, member);
}

TaskDlgFeatureParameters* ViewProviderOffsetFaces::getEditDialog()
{
    return new TaskDlgOffsetFacesParameters(this);
}
