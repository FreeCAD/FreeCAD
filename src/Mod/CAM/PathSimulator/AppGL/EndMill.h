// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2024 Shai Seger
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

#include "SimShapes.h"
#include <functional>
#include <vector>

#define PROFILE_BUFFER_POINTS(npoints) ((npoints) * 2 - 1)
#define PROFILE_BUFFER_SIZE(npoints) (PROFILE_BUFFER_POINTS(npoints) * 2)
#define MILL_HEIGHT 10

namespace CAMSimulator
{

class EndMill
{
public:
    std::vector<float> profilePoints;
    float radius;
    int nPoints = 0;
    int toolId = -1;

    Shape pathShape;
    // pathShape as wide as halfToolShape: CSG draws the two as one closed shape
    Shape closedPathShape;
    Shape halfToolShape;
    Shape toolShape;
    // The meshes are polygons with their corners on the outline, so where a cut's ends or bends
    // shape the stock, it stands up to this share of the radius farther in than the tool reaches.
    // The swept paths are this much narrower too, so they stay inside the polygons at their ends.
    float sliceCos = 1;
    // The smallest feature the stock must show, mm: the height of the narrowest tooth, or the
    // diameter when the tool has no teeth (toothed false). Only a tool made with teeth looks
    // for them: on others, a shank narrower than the cutting edges would read as one.
    float detail = 0;
    bool toothed = false;
    // how high the tip's round reaches above it, mm; 0 for a flat bottom or a point
    float tipHeight = 0;
    // Where this tool cuts, the stock's rays are 2^level times closer than elsewhere (0 to
    // DexelMesher::MaxLevel). Set with cutTolerance by DexelSimulation::PlanSpacing, before the
    // moves are made.
    int level = 0;
    // the ray spacing its cuts need, mm, as the level was set for
    float needs = 0;
    // how far the outline was grown past the tool's, mm: a cut shape whose error stays within it
    // never stops short of the tool
    float outlineGrow = 0;
    // the largest error allowed in the cut shape, mm, by the mesh sides and the arc chords
    float cutTolerance = 0.05f;
    // How high above its tip the tool cuts what needs the closer rays, mm, or 0 for all of it:
    // a pointed tool's grooves are only as deep as it reaches into the stock.
    float refineHeight = 0;
    // the tool as drawn: rounder than the one that cuts, as drawing costs next to nothing
    Shape toolDrawShape;

public:
    EndMill(int toolid, float diameter);
    // teeth: its teeth reach out past what is below them, as a keyway cutter's or a dovetail's
    EndMill(const std::vector<float>& toolProfile, int toolid, float diameter, bool teeth = false);
    virtual ~EndMill();
    void GenerateDisplayLists();
    // the tool's width where it is height mm above its tip: the widest it is up to there
    float WidthAt(float height) const;
    unsigned int GenerateArcSegmentDL(float radius, float angleRad, float zShift, Shape* retShape) const;

protected:
    void FindDetail(bool teeth);
    void FindTip(const std::vector<float>& profile);
    void SplitBands();
    // the full outline, both sides, of a half outline that ends on the axis, its radii times scale
    static std::vector<float> Mirrored(const std::vector<float>& half, float scale = 1.f);
    // builds shape with build(shape, half outline), for the whole outline or once per band
    void BuildBands(
        Shape& shape,
        const std::function<void(Shape&, const std::vector<float>&)>& build
    ) const;
    // points in the tool's turned meshes: its bands together repeat the points where they meet
    int MeshPoints() const;
    // sides for a mesh of this radius to stay within cutTolerance of round, as many as a mesh
    // turned from an outline of this many points can have
    int SlicesFor(float outerRadius, int points) const;
    // The outline's convex bands, each from its top down to the axis, when there is more than
    // one: a tool that narrows and widens again cuts one band at a time.
    std::vector<std::vector<float>> bandOutlines;
};

}  // namespace CAMSimulator
