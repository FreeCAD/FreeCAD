// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 WandererFan <wandererfan@gmail.com>                *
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


#include <Base/Console.h>
#include <Base/Vector3D.h>
#include <Base/VectorPy.h>

#include <Mod/TechDraw/App/DrawAuxiliaryViewPy.h>
#include <Mod/TechDraw/App/DrawAuxiliaryViewPy.cpp>


using namespace TechDraw;

// returns a string which represents the object e.g. when printed in python
std::string DrawAuxiliaryViewPy::representation() const
{
    return {"<DrawAuxiliaryView object>"};
}

PyObject* DrawAuxiliaryViewPy::autoPositionNow(PyObject *args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }

       // DrawAuxiliaryView *getDrawAuxiliaryViewPtr() const;
    DrawAuxiliaryView* dav = getDrawAuxiliaryViewPtr();
    dav->autoPositionNow();

    Py_Return;
}

PyObject* DrawAuxiliaryViewPy::getBaseView(PyObject *args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }

    DrawAuxiliaryView* dav = getDrawAuxiliaryViewPtr();
    DrawViewPart* baseView = dav->getBaseView();
    return Py::new_reference_to(baseView->getPyObject());
}


PyObject* DrawAuxiliaryViewPy::getAutoPosition(PyObject *args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }

    DrawAuxiliaryView* dav = getDrawAuxiliaryViewPtr();
    Base::Vector3d pointOut = dav->getAutoPosition();
    return new Base::VectorPy(new Base::Vector3d(pointOut));
}


PyObject* DrawAuxiliaryViewPy::getAlignedRotationDeg(PyObject *args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }

    DrawAuxiliaryView* dav = getDrawAuxiliaryViewPtr();
    double rotation = dav->getAlignedRotationDeg();
    PyObject* pRotation = PyFloat_FromDouble(rotation);
    return pRotation;
}


PyObject* DrawAuxiliaryViewPy::isISOProjection(PyObject *args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }
    DrawAuxiliaryView* dav = getDrawAuxiliaryViewPtr();
    PyObject* isISO = Py_False;
    if (dav->isISOProjection()) {
        isISO = Py_True;
    }
    return isISO;
}


PyObject* DrawAuxiliaryViewPy::isISOArrow(PyObject *args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }
    DrawAuxiliaryView* dav = getDrawAuxiliaryViewPtr();
    PyObject* isIso = Py_False;
    if (dav->isISOArrow()) {
        isIso = Py_True;
    }
    return isIso;
}


//==============================================================================
PyObject *DrawAuxiliaryViewPy::getCustomAttributes(const char* /*attr*/) const
{
    return nullptr;
}

int DrawAuxiliaryViewPy::setCustomAttributes(const char* /*attr*/, PyObject* /*obj*/)
{
    return 0;
}
