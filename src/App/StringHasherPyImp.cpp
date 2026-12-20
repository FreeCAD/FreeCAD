// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2018 Zheng Lei
// SPDX-FileNotice: Part of the FreeCAD project.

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


#include "StringHasher.h"

#include "StringHasherPy.h"
#include "StringHasherPy.cpp"
#include <Base/PyWrapParseTupleAndKeywords.h>
#include <Base/Base64.h>

using namespace App;

// returns a string which represent the object e.g. when printed in python
std::string StringHasherPy::representation() const
{
    std::ostringstream str;
    str << "<StringHasher at " << getStringHasherPtr() << ">";
    return str.str();
}

PyObject* StringHasherPy::PyMake(struct _typeobject*, PyObject*, PyObject*)  // Python wrapper
{
    return new StringHasherPy(new StringHasher);
}

// constructor method
int StringHasherPy::PyInit(PyObject* args, PyObject* kwds)
{
    static const std::array<const char*, 1> kwlist {nullptr};
    if (!Base::Wrapped_ParseTupleAndKeywords(args, kwds, "", kwlist)) {
        return -1;
    }

    return 0;
}

PyObject* StringHasherPy::isSame(PyObject* args) const
{
    PyObject* other;
    if (!PyArg_ParseTuple(args, "O!", &StringHasherPy::Type, &other)) {
        return nullptr;
    }

    auto otherHasher = static_cast<StringHasherPy*>(other)->getStringHasherPtr();
    bool same = getStringHasherPtr() == otherHasher;

    return PyBool_FromLong(same ? 1 : 0);
}

PyObject* StringHasherPy::getID(PyObject* args)
{
    long id;
    int index = 0;
    if (PyArg_ParseTuple(args, "l|i", &id, &index)) {
        if (id > 0) {
            PY_TRY
            {
                auto sid = getStringHasherPtr()->getID(id, index);
                if (!sid) {
                    Py_Return;
                }

                return sid.getPyObject();
            }
            PY_CATCH;
        }
        else {
            PyErr_SetString(PyExc_ValueError, "Id must be positive integer");
            return nullptr;
        }
    }

    PyErr_Clear();
    PyObject* value = nullptr;
    PyObject* base64 = Py_False;
    if (PyArg_ParseTuple(args, "O!|O!", &PyUnicode_Type, &value, &PyBool_Type, &base64)) {
        PY_TRY
        {
            const char* utf8 = PyUnicode_AsUTF8(value);
            if (!utf8) {
                return nullptr;  // e.g. a lone surrogate, the Python error is set
            }
            std::string txt = utf8;
            StringIDRef sid;
            if (PyObject_IsTrue(base64)) {
                const std::string decoded = Base::base64_decode_lenient(txt);
                sid = getStringHasherPtr()->getID(Base::asBytes(decoded),
                                                  StringHasher::Option::Binary);
            }
            else {
                sid = getStringHasherPtr()->getID(txt.c_str(), txt.size());
            }

            return sid.getPyObject();
        }
        PY_CATCH;
    }

    PyErr_SetString(PyExc_TypeError,
                    "Positive integer and optional integer or "
                    "string and optional boolean is required");
    return nullptr;
}

Py::Long StringHasherPy::getCount() const
{
    return Py::Long(PyLong_FromSize_t(getStringHasherPtr()->count()), true);
}

Py::Long StringHasherPy::getSize() const
{
    return Py::Long(PyLong_FromSize_t(getStringHasherPtr()->size()), true);
}

Py::Boolean StringHasherPy::getSaveAll() const
{
    return {getStringHasherPtr()->getSaveAll()};
}

void StringHasherPy::setSaveAll(Py::Boolean value)
{
    getStringHasherPtr()->setSaveAll(value);
}

Py::Long StringHasherPy::getThreshold() const
{
    return Py::Long(getStringHasherPtr()->getThreshold());
}

void StringHasherPy::setThreshold(Py::Long value)
{
    getStringHasherPtr()->setThreshold(value);
}

Py::Dict StringHasherPy::getTable() const
{
    Py::Dict dict;
    for (const auto& v : getStringHasherPtr()->getIDMap()) {
        dict.setItem(Py::Long(v.first), Py::String(v.second.dataToText()));
    }

    return dict;
}

PyObject* StringHasherPy::getCustomAttributes(const char* /*attr*/) const
{
    return nullptr;
}

int StringHasherPy::setCustomAttributes(const char* /*attr*/, PyObject* /*obj*/)
{
    return 0;
}
