// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2015 Yorik van Havre <yorik@uncreated.net>              *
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

#include <App/Document.h>
#include <App/DocumentObjectPy.h>
#include <App/PropertyLinks.h>
#include <Base/Interpreter.h>
#include <Base/PlacementPy.h>
#include <Mod/Part/App/OCCError.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/Part/App/TopoShapePy.h>


namespace DraftUtils
{
class Module: public Py::ExtensionModule<Module>
{
public:
    Module()
        : Py::ExtensionModule<Module>("DraftUtils")
    {
        add_varargs_method(
            "readDXF",
            &Module::readDXF,
            "readDXF(filename,[document,ignore_errors]): "
            "Deprecated compatibility entry point. "
            "Use Import.readDXF instead."
        );
        add_varargs_method(
            "_setPolarArrayShape",
            &Module::setPolarArrayShape,
            "Set the non-fused polar array shape with names for each instance."
        );
        initialize(
            "The DraftUtils module contains utility functions for the Draft module."
        );  // register
            // with
            // Python
    }

private:
    static Part::TopoShape makePolarArrayShape(
        const Part::Feature& array,
        const Part::TopoShape& base,
        const Py::Sequence& placements,
        const Py::Sequence& visible
    )
    {
        std::vector<Part::TopoShape> shapes;
        shapes.reserve(placements.size());
        for (Py::Sequence::size_type index = 0; index < placements.size(); ++index) {
            if (index < visible.size() && !visible[index].isTrue()) {
                continue;
            }
            Py::Object item = placements[index];
            if (!PyObject_TypeCheck(item.ptr(), &Base::PlacementPy::Type)) {
                throw Py::TypeError("Expected placements for the array instances");
            }
            const auto placement = static_cast<Base::PlacementPy*>(item.ptr())->getPlacementPtr();
            const auto postfix = "DraftPolar" + std::to_string(index);
            shapes.emplace_back(base.Tag, base.Hasher)
                .makeElementTransform(base, placement->toMatrix(), postfix.c_str());
        }

        // Use the final owner when mapping the instances, so the compound itself
        // does not get a second name layer whose format depends on its size.
        Part::TopoShape compound(array.getID(), array.getDocument()->getStringHasher());
        compound.makeElementCompound(shapes);
        return compound;
    }

    Py::Object setPolarArrayShape(const Py::Tuple& args)
    try {
        PyObject* object = nullptr;
        PyObject* baseShape = nullptr;
        PyObject* placements = nullptr;
        PyObject* previousPlacements = nullptr;
        PyObject* visibility = nullptr;
        if (!PyArg_ParseTuple(
                args.ptr(),
                "O!O!OOO",
                &App::DocumentObjectPy::Type,
                &object,
                &Part::TopoShapePy::Type,
                &baseShape,
                &placements,
                &previousPlacements,
                &visibility
            )) {
            throw Py::Exception();
        }
        auto documentObject = static_cast<App::DocumentObjectPy*>(object)->getDocumentObjectPtr();
        auto array = freecad_cast<Part::Feature*>(documentObject);
        if (!array || !array->getDocument()) {
            throw Py::TypeError("Expected a Part feature in a document");
        }

        const auto& base = *static_cast<Part::TopoShapePy*>(baseShape)->getTopoShapePtr();
        auto visible = Py::Sequence(visibility);
        auto result = makePolarArrayShape(*array, base, Py::Sequence(placements), visible);
        auto previous = Py::Sequence(previousPlacements);
        if (previous.size() && !App::PropertyLinkBase::getElementReferences(array).empty()) {
            const auto& old = array->Shape.getShape();
            for (auto indexed : {"Vertex1", "Edge1", "Face1"}) {
                auto mapped = old.getMappedName(Data::IndexedName(indexed));
                if (!mapped) {
                    continue;
                }
                if (!result.getIndexedName(mapped)) {
                    // Let existing links follow the new names while their geometry is
                    // still at the old placements, before applying the user's edit.
                    array->Shape.setValue(makePolarArrayShape(*array, base, previous, visible));
                }
                break;
            }
        }
        array->Shape.setValue(result);
        return Py::None();
    }
    _PY_CATCH_OCC(throw Py::Exception())

    Py::Object readDXF(const Py::Tuple& /*args*/)
    {
        if (!Base::warnDeprecatedPythonApi(
                "Method",
                "DraftUtils.readDXF",
                Base::PythonApiDeprecation {
                    .deprecatedIn = "26.3",
                    .removedIn = "27.2",
                    .replacement = "Import.readDXF",
                    .details = "This compatibility entry point no longer imports files.",
                }
            )) {
            throw Py::Exception();
        }
        return Py::None();
    }
};

PyObject* initModule()
{
    return Base::Interpreter().addModule(new Module);
}

}  // namespace DraftUtils
