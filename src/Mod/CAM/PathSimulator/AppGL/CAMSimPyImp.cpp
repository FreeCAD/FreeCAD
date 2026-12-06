// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2017 Shai Seger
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


#include <Base/PlacementPy.h>
#include <Base/RotationPy.h>
#include <Base/VectorPy.h>
#include <Base/PyWrapParseTupleAndKeywords.h>

#include <Gui/Document.h>
#include <Mod/Mesh/App/MeshPy.h>
#include <Mod/CAM/App/CommandPy.h>
#include <Mod/Part/App/TopoShapePy.h>

#include "DocumentPy.h"
#include "SimUnits.h"
// inclusion of the generated files (generated out of CAMSimPy.xml)
#include "CAMSimPy.h"
#include "CAMSimPy.cpp"


namespace CAMSimulator
{

// returns a string which represents the object e.g. when printed in python
std::string CAMSimPy::representation() const
{
    return std::string("<CAMSim object>");
}

PyObject* CAMSimPy::PyMake(struct _typeobject*, PyObject*, PyObject*)  // Python wrapper
{
    // create a new instance of CAMSimPy and the Twin object
    return new CAMSimPy(new CAMSim);
}

// constructor method
int CAMSimPy::PyInit(PyObject* /*args*/, PyObject* /*kwd*/)
{
    return 0;
}


PyObject* CAMSimPy::ResetSimulation(PyObject* args)
{
    PyObject* pObjDoc;
    if (!PyArg_ParseTuple(args, "O!", &(Gui::DocumentPy::Type), &pObjDoc)) {
        return nullptr;
    }
    CAMSim* sim = getCAMSimPtr();
    Gui::Document* doc = static_cast<Gui::DocumentPy*>(pObjDoc)->getDocumentPtr();
    sim->resetSimulation(doc);
    Py_IncRef(Py_None);
    return Py_None;
}

PyObject* CAMSimPy::BeginSimulation(PyObject* args, PyObject* kwds)
{
    static const std::array<const char*, 4> kwlist {"stock", "resolution", "detail", nullptr};
    PyObject* pObjStock;
    float resolution;
    float detail = 0;
    if (!Base::Wrapped_ParseTupleAndKeywords(
            args,
            kwds,
            "O!f|f",
            kwlist,
            &(Part::TopoShapePy::Type),
            &pObjStock,
            &resolution,
            &detail
        )) {
        return nullptr;
    }
    CAMSim* sim = getCAMSimPtr();
    const Part::TopoShape& stock = *static_cast<Part::TopoShapePy*>(pObjStock)->getTopoShapePtr();
    sim->BeginSimulation(stock, resolution, detail);
    Py_IncRef(Py_None);
    return Py_None;
}

namespace
{

// A tuple of the sequence's items, owned by the caller: a list changed while it is read cannot
// drop an item. Null with the Python error set, what as its message when obj is no sequence.
PyObject* SequenceSnapshot(PyObject* obj, const char* what)
{
    PyObject* tuple = PySequence_Tuple(obj);
    if (!tuple && PyErr_ExceptionMatches(PyExc_TypeError)) {
        PyErr_SetString(PyExc_TypeError, what);
    }
    return tuple;
}

// appends a sequence of numbers to out (None adds nothing); false with the Python error set
bool ParseFloatList(PyObject* obj, const char* what, std::vector<float>& out)
{
    if (obj == Py_None) {
        return true;
    }
    PyObject* seq = SequenceSnapshot(obj, what);
    if (!seq) {
        return false;
    }
    const Py_ssize_t n = PyTuple_GET_SIZE(seq);
    for (Py_ssize_t i = 0; i < n; ++i) {
        const double value = PyFloat_AsDouble(PyTuple_GET_ITEM(seq, i));
        if (PyErr_Occurred()) {
            Py_DECREF(seq);
            return false;
        }
        out.push_back((float)value);
    }
    Py_DECREF(seq);
    return true;
}

}  // namespace

PyObject* CAMSimPy::AddTool(PyObject* args, PyObject* kwds)
{
    static const std::array<const char*, 8>
        kwlist {"shape", "toolnumber", "diameter", "resolution", "name", "spins", "toothed", nullptr};
    PyObject* pObjToolShape;
    int toolNumber;
    float resolution;
    float diameter;
    const char* name = "";
    int spins = 1;
    int toothed = 0;
    if (!Base::Wrapped_ParseTupleAndKeywords(
            args,
            kwds,
            "Oiff|spp",
            kwlist,
            &pObjToolShape,
            &toolNumber,
            &diameter,
            &resolution,
            &name,
            &spins,
            &toothed
        )) {
        return nullptr;
    }
    // The tool shape is defined by a list of 2d points that represents the tool revolving profile
    Py_ssize_t num_floats = PyList_Size(pObjToolShape);
    std::vector<float> toolProfile;
    for (Py_ssize_t i = 0; i < num_floats; ++i) {
        PyObject* item = PyList_GetItem(pObjToolShape, i);
        toolProfile.push_back(static_cast<float>(PyFloat_AsDouble(item)));
    }

    CAMSim* sim = getCAMSimPtr();
    sim->addTool(toolProfile, toolNumber, diameter, resolution, name, spins != 0, toothed != 0);
    Py_Return;
}

PyObject* CAMSimPy::SetBaseShape(PyObject* args, PyObject* kwds)
{
    static const std::array<const char*, 3> kwlist {"shape", "resolution", nullptr};
    PyObject* pObjBaseShape;
    float resolution;
    if (!Base::Wrapped_ParseTupleAndKeywords(
            args,
            kwds,
            "O!f",
            kwlist,
            &(Part::TopoShapePy::Type),
            &pObjBaseShape,
            &resolution
        )) {
        return nullptr;
    }
    if (!PyArg_ParseTuple(args, "O!f", &(Part::TopoShapePy::Type), &pObjBaseShape, &resolution)) {
        return nullptr;
    }
    CAMSim* sim = getCAMSimPtr();
    const Part::TopoShape& baseShape
        = static_cast<Part::TopoShapePy*>(pObjBaseShape)->getTopoShapePtr()->getShape();
    sim->SetBaseShape(baseShape, resolution);

    Py_IncRef(Py_None);
    return Py_None;
}

PyObject* CAMSimPy::SetUnits(PyObject* args)
{
    const char* units = "";
    if (!PyArg_ParseTuple(args, "s", &units)) {
        return nullptr;
    }
    const std::string name = units;
    if (name == "metric") {
        simUnits() = SimUnits::Metric;
    }
    else if (name == "imperial") {
        simUnits() = SimUnits::Imperial;
    }
    else if (name.empty()) {
        simUnits() = SimUnits::Schema;
    }
    else {
        PyErr_SetString(PyExc_ValueError, "units are \"metric\", \"imperial\" or \"\"");
        return nullptr;
    }
    Py_Return;
}

PyObject* CAMSimPy::SetMachineRates(PyObject* args)
{
    float feed = 0;
    float rpm = 0;
    if (!PyArg_ParseTuple(args, "ff", &feed, &rpm)) {
        return nullptr;
    }
    DlgCAMSimulator::instance()->setMachineRates(feed, rpm);
    Py_Return;
}

PyObject* CAMSimPy::PlannedRays(PyObject* args)
{
    if (!PyArg_ParseTuple(args, "")) {
        return nullptr;
    }
    float spacing = 0;
    float closest = 0;
    int coarsened = 0;
    if (!DlgCAMSimulator::instance()->plannedRays(spacing, closest, coarsened)) {
        Py_Return;
    }
    return Py_BuildValue("(ffi)", spacing, closest, coarsened);
}

PyObject* CAMSimPy::AddCommand(PyObject* args)
{
    PyObject* pObjCmd;
    // false: not listed at all, as the simulator's own feed lines
    int listed = 1;
    // the command as the program writes it, from the Job's zero
    PyObject* pObjProgram = nullptr;
    if (!PyArg_ParseTuple(
            args,
            "O!|pO!",
            &(Path::CommandPy::Type),
            &pObjCmd,
            &listed,
            &(Path::CommandPy::Type),
            &pObjProgram
        )) {
        return nullptr;
    }
    CAMSim* sim = getCAMSimPtr();
    Path::Command* cmd = static_cast<Path::CommandPy*>(pObjCmd)->getCommandPtr();
    Path::Command* program = pObjProgram != nullptr
        ? static_cast<Path::CommandPy*>(pObjProgram)->getCommandPtr()
        : nullptr;
    sim->AddCommand(cmd, listed != 0, program);

    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* CAMSimPy::BeginOperation(PyObject* args)
{
    const char* name;
    int next = 0;
    int roughing = 0;
    if (!PyArg_ParseTuple(args, "s|ip", &name, &next, &roughing)) {
        return nullptr;
    }
    DlgCAMSimulator::instance()->beginOperation(name, next, roughing != 0);
    Py_Return;
}

PyObject* CAMSimPy::SetFrame(PyObject* args)
{
    PyObject* pObjPlacement;
    PyObject* pObjPose = nullptr;
    float indexRate = 0;
    PyObject* pObjAngles = nullptr;
    // the frame as the program writes it, measured from the Job's zero
    PyObject* pObjProgram = nullptr;
    if (!PyArg_ParseTuple(
            args,
            "O!|O!fOO!",
            &(Base::PlacementPy::Type),
            &pObjPlacement,
            &(Base::RotationPy::Type),
            &pObjPose,
            &indexRate,
            &pObjAngles,
            &(Base::PlacementPy::Type),
            &pObjProgram
        )) {
        return nullptr;
    }
    Base::Rotation pose;
    if (pObjPose) {
        pose = *static_cast<Base::RotationPy*>(pObjPose)->getRotationPtr();
    }
    std::vector<float> angles;
    if (pObjAngles && !ParseFloatList(pObjAngles, "angles must be a sequence of numbers", angles)) {
        return nullptr;
    }
    DlgCAMSimulator::instance()->setFrame(
        *static_cast<Base::PlacementPy*>(pObjPlacement)->getPlacementPtr(),
        pose,
        indexRate,
        angles,
        pObjProgram != nullptr ? *static_cast<Base::PlacementPy*>(pObjProgram)->getPlacementPtr()
                               : Base::Placement()
    );
    Py_Return;
}

PyObject* CAMSimPy::SetWorkZero(PyObject* args)
{
    PyObject* pObjPlacement;
    if (!PyArg_ParseTuple(args, "O!", &(Base::PlacementPy::Type), &pObjPlacement)) {
        return nullptr;
    }
    DlgCAMSimulator::instance()->setWorkZero(
        *static_cast<Base::PlacementPy*>(pObjPlacement)->getPlacementPtr()
    );
    Py_Return;
}

PyObject* CAMSimPy::SetRotaryAxes(PyObject* args)
{
    PyObject* pObjAxes;
    if (!PyArg_ParseTuple(args, "O", &pObjAxes)) {
        return nullptr;
    }
    PyObject* seq = SequenceSnapshot(
        pObjAxes,
        "axes must be a sequence of (name, direction, rate, sequence, head)"
    );
    if (!seq) {
        return nullptr;
    }
    std::vector<SimRotaryAxis> axes;
    for (Py_ssize_t i = 0; i < PyTuple_GET_SIZE(seq); i++) {
        const char* name;
        PyObject* pObjDir;
        int head = 0;
        SimRotaryAxis axis;
        if (!PyArg_ParseTuple(
                PyTuple_GET_ITEM(seq, i),
                "sO!fi|p",
                &name,
                &(Base::VectorPy::Type),
                &pObjDir,
                &axis.rate,
                &axis.sequence,
                &head
            )) {
            Py_DECREF(seq);
            return nullptr;
        }
        const Base::Vector3d dir = *static_cast<Base::VectorPy*>(pObjDir)->getVectorPtr();
        vec3_set(axis.axis, (float)dir.x, (float)dir.y, (float)dir.z);
        axis.name = name;
        axis.head = head != 0;
        axes.push_back(axis);
    }
    Py_DECREF(seq);
    DlgCAMSimulator::instance()->setRotaryAxes(axes);

    Py_INCREF(Py_None);
    return Py_None;
}

PyObject* CAMSimPy::getCustomAttributes(const char* /*attr*/) const
{
    return nullptr;
}

int CAMSimPy::setCustomAttributes(const char* /*attr*/, PyObject* /*obj*/)
{
    return 0;
}

}  // namespace CAMSimulator
