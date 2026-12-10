// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 sliptonic <shopinthewoods@gmail.com>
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

#pragma once

// Conversion of Python annotation keys and values, shared by Path.Command and Path.Path.
// Each function throws Py::Exception with the Python error set when it refuses a value.

#include <string>

#include <CXX/Objects.hxx>

#include "Command.h"

namespace Path::AnnotationPy
{

/// The UTF-8 text of a str. A str that has no UTF-8 form (a lone surrogate) is refused,
/// and a NUL inside the text is kept.
inline std::string toString(PyObject* obj)
{
    Py_ssize_t size = 0;
    const char* text = PyUnicode_AsUTF8AndSize(obj, &size);
    if (!text) {
        throw Py::Exception();
    }
    return {text, static_cast<std::size_t>(size)};
}

/// The value of an int or a float. An int too large for a double is refused.
inline double toNumber(PyObject* obj)
{
    const double value = PyLong_Check(obj) ? PyLong_AsDouble(obj) : PyFloat_AsDouble(obj);
    if (value == -1.0 && PyErr_Occurred()) {
        throw Py::Exception();
    }
    return value;
}

/// The annotations of a dict of str keys and str or number values. All items are converted
/// before the function returns, so a refused item leaves the caller's annotations unchanged.
inline AnnotationMap fromDict(PyObject* dict)
{
    AnnotationMap items;
    PyObject* key = nullptr;
    PyObject* value = nullptr;
    Py_ssize_t pos = 0;
    while (PyDict_Next(dict, &pos, &key, &value)) {
        if (!PyUnicode_Check(key)) {
            throw Py::TypeError("Annotation keys must be strings");
        }
        const std::string ckey = toString(key);
        if (PyUnicode_Check(value)) {
            items[ckey] = toString(value);
        }
        else if (PyFloat_Check(value) || PyLong_Check(value)) {
            items[ckey] = toNumber(value);
        }
        else {
            throw Py::TypeError("Annotation values must be strings or numbers");
        }
    }
    return items;
}

}  // namespace Path::AnnotationPy
