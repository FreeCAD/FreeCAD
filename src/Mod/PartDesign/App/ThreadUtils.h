// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 Caio Venâncio <caio.venancio784@gmail.com>          *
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

#include "ThreadManager.h"

class BRepAdaptor_Curve;
class gp_Lin;
class gp_Pln;

namespace PartDesign
{
class PartDesignExport ThreadUtils
{
public:
    explicit ThreadUtils(const ThreadManager* threadManager)
        : manager {threadManager}
    {}

    struct ThreadParameters
    {
        ThreadManager::ThreadInfo threadInfo;
        bool isInternal {false};
        bool isTruncated {false};
        double clearance {0.0};
        double usefulLength {0.0};
        double faceSlope {0.0};
        double nearTrim {0.0};
        double farTrim {0.0};
    };

    TopoDS_Shape makeThread(
        const gp_Ax2& axis,
        double length,
        int leftHanded,
        const ThreadParameters& params
    );
    App::DocumentObjectExecReturn* validateParameters(const App::PropertyLinkSub& lateralFace);
    bool isInternalFace(const App::PropertyLinkSub& faceProp, const TopoDS_Shape& solid);
    gp_Vec getThreadZAxis(const App::PropertyLinkSub& lateralFace, bool throwOnInvalid = true) const;
    gp_Vec computePerpendicular(const gp_Vec&) const;
    gp_Pnt getThreadStartPoint(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startPlane
    );

    gp_Pnt getPointFromFace(const App::PropertyLinkSub& lateralFace, const gp_Dir& zDir, bool atEnd) const;
    /// Major/minor diameters are measured at startPoint; length follows the face axis.
    Part::TopoShape cutExternalBase(
        Part::TopoShape base,
        const App::PropertyLinkSub& lateralFace,
        double majorDiameter,
        double minorDiameter,
        double length,
        const gp_Pnt& startPoint
    );
    static void calculateThreadEndTrims(
        const TopoDS_Wire& normalizedProfile,
        double pitch,
        double nearXAtYZero,
        double nearSlope,
        double farXAtYZero,
        double farSlope,
        double& nearEnd,
        double& farEnd
    );
    void getThreadEndTrims(
        ThreadParameters& params,
        double supportDiameter,
        bool isReferenceAtStart = false
    ) const;
    double getUpToGeometryLength(
        const App::PropertyLinkSub& upToGeometry,
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startPlane
    );
    double getUpToFirstLength(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startFace,
        Part::TopoShape base,
        double majorRadius
    );
    /// Signed semi-angle in radians relative to the lateral face axis; zero for cylinders.
    double getConicalAngle(const App::PropertyLinkSub& lateralFace);
    static const char* DepthTypeEnums[];
    static const char* ThreadDirectionEnums[];

    static const char* ThreadClass_None_Enums[];

    double getLateralFaceDiameter(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startPlane
    );
    bool isConicalFace(const App::PropertyLinkSub& lateralFace) const;
    TopoDS_Shape trimThreadEnds(
        const TopoDS_Shape& thread,
        const gp_Ax1& axis,
        double trimmingStart,
        double trimmingEnd,
        double pitch
    ) const;

private:
    Part::TopoShape prepareThreadProfile(
        const ThreadParameters& params,
        double majorRadius,
        const gp_Ax2& axis
    ) const;
    Part::TopoShape makeLegacyProfile(
        const std::string& threadType,
        double majorRadius,
        double pitch,
        const gp_Vec& xDir,
        const gp_Vec& zDir
    ) const;
    Part::TopoShape makeWhitworthProfile(
        double majorRadius,
        double pitch,
        const gp_Vec& xDir,
        const gp_Vec& zDir
    ) const;
    void rotateToNormal(const gp_Dir& helixAxis, const gp_Dir& normalAxis, TopoDS_Shape& helixShape) const;
    gp_Pnt getPlaneLineIntersection(const gp_Pln& plane, const gp_Lin& line);
    std::vector<gp_Pnt> findLineCurveIntersections(const gp_Lin& line, const BRepAdaptor_Curve& curve);
    gp_Pnt findAxisIntersection(const TopoDS_Shape& shape, const gp_Ax1& axis, bool isForwardFromOrigin);
    static TopoDS_Face getSelectedFace(const App::PropertyLinkSub& faceProp);
    static TopoDS_Shape getSelectedSubShape(const App::PropertyLinkSub& prop);

    static constexpr bool useExtendedWhitworthRoot = true;
    static constexpr double threadTrimFuzzyValue = 1e-3;
    const ThreadManager* manager;
};

}  // namespace PartDesign
