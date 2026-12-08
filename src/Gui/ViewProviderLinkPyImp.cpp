/****************************************************************************
 *   Copyright (c) 2017 Zheng Lei (realthunder) <realthunder.dev@gmail.com> *
 *                                                                          *
 *   This file is part of the FreeCAD CAx development system.               *
 *                                                                          *
 *   This library is free software; you can redistribute it and/or          *
 *   modify it under the terms of the GNU Library General Public            *
 *   License as published by the Free Software Foundation; either           *
 *   version 2 of the License, or (at your option) any later version.       *
 *                                                                          *
 *   This library  is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of         *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the          *
 *   GNU Library General Public License for more details.                   *
 *                                                                          *
 *   You should have received a copy of the GNU Library General Public      *
 *   License along with this library; see the file COPYING.LIB. If not,     *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,          *
 *   Suite 330, Boston, MA  02111-1307, USA                                 *
 *                                                                          *
 ****************************************************************************/

#include <cstring>
#include <sstream>

#include <Base/PlacementPy.h>
#include <App/PropertyStandard.h>

// generated out of ViewProviderLink.pyi
#include "ViewProviderLinkPy.h"
#include "ViewProviderLinkPy.cpp"

using namespace Gui;

// returns a string which represents the object e.g. when printed in python
std::string ViewProviderLinkPy::representation() const
{
    std::stringstream str;
    str << "<ViewProviderLink at " << getViewProviderLinkPtr() << ">";

    return str.str();
}

Py::Object ViewProviderLinkPy::getDraggingPlacement() const
{
    return Py::asObject(
        new Base::PlacementPy(new Base::Placement(getViewProviderLinkPtr()->getDraggerPlacement()))
    );
}

void ViewProviderLinkPy::setDraggingPlacement(Py::Object arg)
{
    if (!PyObject_TypeCheck(arg.ptr(), &Base::PlacementPy::Type)) {
        throw Py::TypeError("expects a placement");
    }
    getViewProviderLinkPtr()->setDraggerPlacement(
        *static_cast<Base::PlacementPy*>(arg.ptr())->getPlacementPtr()
    );
}

Py::Object ViewProviderLinkPy::getLinkView() const
{
    return Py::Object(getViewProviderLinkPtr()->getPyLinkView(), true);
}

static bool warnDeprecatedAttribute(const char* qualifiedName, const char* replacement)
{
    return Base::warnDeprecatedPythonApi(
        "Attribute",
        qualifiedName,
        Base::PythonApiDeprecation {
            .deprecatedIn = "26.3",
            .removedIn = "27.2",
            .replacement = replacement,
        }
    );
}

PyObject* ViewProviderLinkPy::getCustomAttributes(const char* attr) const
{
    if (strcmp(attr, "ShapeColor") == 0) {
        if (!warnDeprecatedAttribute("ViewObject.ShapeColor", "ShapeAppearance[0].DiffuseColor")) {
            return nullptr;
        }

        App::PropertyColor prop;
        prop.setValue(getViewProviderLinkPtr()->ShapeAppearance.getDiffuseColor());
        return prop.getPyObject();
    }
    if (strcmp(attr, "ShapeMaterial") == 0) {
        if (!warnDeprecatedAttribute("ViewObject.ShapeMaterial", "ShapeAppearance[0]")) {
            return nullptr;
        }

        App::PropertyMaterial prop;
        prop.setValue(getViewProviderLinkPtr()->ShapeAppearance[0]);
        return prop.getPyObject();
    }
    return nullptr;
}

int ViewProviderLinkPy::setCustomAttributes(const char* attr, PyObject* obj)
{
    if (strcmp(attr, "ShapeColor") == 0) {
        if (!warnDeprecatedAttribute("ViewObject.ShapeColor", "ShapeAppearance[0].DiffuseColor")) {
            return 0;
        }

        App::PropertyColor prop;
        prop.setPyObject(obj);
        getViewProviderLinkPtr()->ShapeAppearance.setDiffuseColor(prop.getValue());
        return 1;
    }
    if (strcmp(attr, "ShapeMaterial") == 0) {
        if (!warnDeprecatedAttribute("ViewObject.ShapeMaterial", "ShapeAppearance[0]")) {
            return 0;
        }

        App::PropertyMaterial prop;
        prop.setPyObject(obj);
        getViewProviderLinkPtr()->ShapeAppearance.setValue(prop.getValue());
        return 1;
    }
    return 0;
}
