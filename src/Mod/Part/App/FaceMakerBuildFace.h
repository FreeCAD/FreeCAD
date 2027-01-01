// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 FreeCAD contributors                               *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

#pragma once

#include "FaceMaker.h"

#include <gp_Pln.hxx>
#include <TopTools_ListOfShape.hxx>
#include <TopoDS_Face.hxx>

#include <vector>

#include <Mod/Part/PartGlobal.h>

namespace Part
{

/**
 * @brief The FaceMakerBuildFace class creates faces by splitting edges at
 * intersections using OCCT's BOPAlgo_BuilderFace. Unlike FaceMakerBullseye
 * which relies on pre-formed closed wires, this maker handles arbitrary
 * overlapping geometry by first splitting all edges at mutual intersections,
 * then finding all bounded planar face regions.
 */
class PartExport FaceMakerBuildFace: public FaceMakerPublic
{
    TYPESYSTEM_HEADER_WITH_OVERRIDE();

public:
    /// Whether the result also holds the input edges that bound no face. They are split at
    /// intersections, except for infinite ones, which are kept whole.
    /// Only this maker's own build honours Keep: subclasses and the makers built for nested
    /// compounds return faces only.
    enum class LooseEdgePolicy
    {
        Drop,
        Keep
    };

    std::string getUserFriendlyName() const override;
    std::string getBriefExplanation() const override;

    void setPlane(const gp_Pln& plane) override;
    void setLooseEdgePolicy(LooseEdgePolicy policy);

protected:
    void Build_Essence() override;

    // Helpers exposed to subclasses (e.g. FaceMakerUnified) so the planar
    // pipeline can be reused without duplicating the implementation.
    TopTools_ListOfShape collectEdgesFromWires() const;
    bool findPlane(const TopTools_ListOfShape& edges, gp_Pln& plane) const;
    TopTools_ListOfShape splitAtIntersections(const TopTools_ListOfShape& edges);
    TopTools_ListOfShape splitSelfIntersecting(const TopTools_ListOfShape& edges, const gp_Pln& plane);

    /// Run BOPAlgo_BuilderFace on `edges` against a large base face in `plane`
    /// and return the bounded inner faces (outer/degenerate areas filtered).
    std::vector<TopoDS_Face> collectBoundedFaces(const TopTools_ListOfShape& edges, const gp_Pln& plane);

    gp_Pln myPlane;
    bool planeSupplied = false;

private:
    /// Under LooseEdgePolicy::Keep, adds to the result what the splitter made of each of `edges`,
    /// save for the fragments a result face uses.
    void appendLooseEdges(const TopTools_ListOfShape& edges);

    LooseEdgePolicy myLooseEdgePolicy = LooseEdgePolicy::Drop;
};

}  // namespace Part
