// SPDX-License-Identifier: BSD-3-Clause

// This file is released under the BSD license
//
// Copyright (c) 2009, Daniel Heeks
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without modification,
// are permitted provided that the following conditions are met:
//
//    * Redistributions of source code must retain the above copyright notice, this
//      list of conditions and the following disclaimer.
//    * Redistributions in binary form must reproduce the above copyright notice, this
//      list of conditions and the following disclaimer in the documentation and/or
//      other materials provided with the distribution.
//    * Neither the name of Daniel Heeks nor the names of its contributors may be used
//      to endorse or promote products derived from this software without specific prior
//      written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
// AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
// LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
// CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
// SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
// ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
// POSSIBILITY OF SUCH DAMAGE.

#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <limits>
#include <numbers>
#include <vector>
#include <cstdio>   // DEBUG-TEMP
#include <cstdlib>  // DEBUG-TEMP
#include <string>   // DEBUG-TEMP
#include <deque>

#include <ElCLib.hxx>
#include <GC_MakeArcOfCircle.hxx>
#include <GeomConvert.hxx>
#include <Geom_BSplineCurve.hxx>
#include <Geom_Circle.hxx>
#include <Geom_Line.hxx>
#include <Geom_TrimmedCurve.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <gp_XY.hxx>
#include <gp_Ax2.hxx>
#include <gp_Circ.hxx>
#include <gp_Lin.hxx>
#include <gp_Pln.hxx>


#include "BSplineCurveBiArcs.h"
#include "Geometry.h"
#include "Tools.h"


using Part::BSplineCurveBiArcs;
using Part::GeomBSplineCurve;
using Part::Geometry;

// Algorithm taken from HeeksCAD
namespace Part
{

bool tangentialArc(const gp_Pnt& p0, const gp_Vec& v0, const gp_Pnt& p1, gp_Pnt& c, gp_Dir& axis)
{
    if (p0.Distance(p1) > Precision::Intersection() && v0.Magnitude() > Precision::Intersection()) {
        gp_Vec v1(p0, p1);
        gp_Pnt halfway(p0.XYZ() + v1.XYZ() * 0.5);
        gp_Pln pln1(halfway, v1);
        gp_Pln pln2(p0, v0);
        gp_Lin plane_line;
        if (intersect(pln1, pln2, plane_line)) {
            gp_Lin l1(halfway, v1);
            gp_Pnt p2;
            closestPointsOnLines(plane_line, l1, c, p2);
            axis = -(plane_line.Direction());
            return true;
        }
    }

    return false;
}

class TangentialArc
{
public:
    gp_Pnt m_p0;  // start point
    gp_Vec m_v0;  // start direction
    gp_Pnt m_p1;  // end point
    gp_Pnt m_c;   // centre point
    gp_Dir m_a;   // axis
    bool m_is_a_line;
    TangentialArc(const gp_Pnt& p0, const gp_Vec& v0, const gp_Pnt& p1)
        : m_p0(p0)
        , m_v0(v0)
        , m_p1(p1)
    {
        // calculate a tangential arc that goes through p0 and p1, with a direction of v0 at p0
        m_is_a_line = !Part::tangentialArc(m_p0, m_v0, m_p1, m_c, m_a);
    }
    bool isRadiusEqual(const gp_Pnt& p, double tolerance) const
    {
        if (m_is_a_line) {
            return true;
        }

        double point_radius = gp_Vec(m_c.XYZ() - p.XYZ()).Magnitude();
        double diff = fabs(point_radius - radius());
        return diff <= tolerance;
    }
    double radius() const
    {
        double r0 = gp_Vec(m_p0.XYZ() - m_c.XYZ()).Magnitude();
        double r1 = gp_Vec(m_p1.XYZ() - m_c.XYZ()).Magnitude();
        double r = (r0 + r1) / 2;
        return r;
    }
    Geometry* makeArc() const
    {
        if (m_is_a_line) {
            GeomLineSegment* line = new GeomLineSegment();
            line->setPoints(
                Base::convertTo<Base::Vector3d>(m_p0),
                Base::convertTo<Base::Vector3d>(m_p1)
            );
            return line;
        }

        gp_Circ c(gp_Ax2(m_c, m_a), radius());
        GC_MakeArcOfCircle arc(c, m_p0, m_p1, true);
        GeomArcOfCircle* new_object = new GeomArcOfCircle();
        new_object->setHandle(arc.Value());
        return new_object;
    }
};

}  // namespace Part

namespace
{

// DEBUG-TEMP: counters for BIARCS_SAMPLE_LOG
long debugSamples = 0;     // DEBUG-TEMP
long debugCandidates = 0;  // DEBUG-TEMP

// Distance from p to an arc or line segment produced by toBiArcs (a trimmed circle or line)
double distanceToArcOrLine(const gp_Pnt& p, const Handle(Geom_TrimmedCurve) & segment)
{
    const double first = segment->FirstParameter();
    const double last = segment->LastParameter();

    if (Handle(Geom_Circle) circle = Handle(Geom_Circle)::DownCast(segment->BasisCurve())) {
        // The nearest point on the full circle is at p's angle; use it if that angle is on the arc
        const gp_Circ circ = circle->Circ();
        const double angle
            = ElCLib::InPeriod(ElCLib::Parameter(circ, p), first, first + 2 * std::numbers::pi);
        if (angle <= last) {
            return p.Distance(ElCLib::Value(angle, circ));
        }
        return std::min(p.Distance(segment->StartPoint()), p.Distance(segment->EndPoint()));
    }
    if (Handle(Geom_Line) line = Handle(Geom_Line)::DownCast(segment->BasisCurve())) {
        const gp_Lin lin = line->Lin();
        const double param = std::clamp(ElCLib::Parameter(lin, p), first, last);
        return p.Distance(ElCLib::Value(param, lin));
    }
    return std::numeric_limits<double>::infinity();
}

// Distance from p to the line segment [a, b]
double distanceToChord(const gp_Pnt& p, const gp_Pnt& a, const gp_Pnt& b)
{
    const gp_XYZ ab = b.XYZ() - a.XYZ();
    const double length2 = ab.SquareModulus();
    const double s = length2 > 0 ? std::clamp((p.XYZ() - a.XYZ()).Dot(ab) / length2, 0.0, 1.0) : 0.0;
    return p.Distance(gp_Pnt(a.XYZ() + ab * s));
}

// Largest distance from any point of the chord [a, b] to `segment` (an arc or line from toBiArcs)
double maxDistanceFromChord(const gp_Pnt& a, const gp_Pnt& b, const Handle(Geom_TrimmedCurve) & segment)
{
    Handle(Geom_Circle) circle = Handle(Geom_Circle)::DownCast(segment->BasisCurve());
    if (circle.IsNull()) {
        // Distance to a line segment only grows away from its closest point, so along [a, b] it
        // peaks at an end
        return std::max(distanceToArcOrLine(a, segment), distanceToArcOrLine(b, segment));
    }

    // Work in the arc's plane: the chord's coordinates there, and its height above the plane
    const gp_Circ circ = circle->Circ();
    const gp_XYZ c = circ.Location().XYZ();
    const gp_XYZ xAxis = circ.XAxis().Direction().XYZ();
    const gp_XYZ yAxis = circ.YAxis().Direction().XYZ();
    const gp_XYZ normal = circ.Axis().Direction().XYZ();
    const gp_XY a2((a.XYZ() - c).Dot(xAxis), (a.XYZ() - c).Dot(yAxis));
    const gp_XY b2((b.XYZ() - c).Dot(xAxis), (b.XYZ() - c).Dot(yAxis));
    const gp_XY d = b2 - a2;
    const double height
        = std::max(std::fabs((a.XYZ() - c).Dot(normal)), std::fabs((b.XYZ() - c).Dot(normal)));

    // Along the chord, the in-plane distance to the arc can only peak at: the chord's ends; where
    // the chord crosses the lines from the centre through the arc's end points or through the
    // middle of the arc's gap (where the nearest point of the arc switches between the circle and
    // an end point, or between the two end points); or the chord point closest to the centre.
    std::vector<double> params {0.0, 1.0};
    const double first = segment->FirstParameter();
    const double last = segment->LastParameter();
    for (double angle : {first, last, (first + last) / 2 + std::numbers::pi}) {
        const gp_XY direction(std::cos(angle), std::sin(angle));
        const double denominator = direction ^ d;
        if (std::fabs(denominator) > Precision::Intersection()) {
            params.push_back(-(direction ^ a2) / denominator);
        }
    }
    if (d.SquareModulus() > 0) {
        params.push_back(-(a2 * d) / d.SquareModulus());
    }

    double worst = 0;
    for (double s : params) {
        if (s >= 0 && s <= 1) {
            const gp_XY q = a2 + d * s;
            worst = std::max(
                worst,
                distanceToArcOrLine(gp_Pnt(c + xAxis * q.X() + yAxis * q.Y()), segment)
            );
        }
    }
    // The real distance is at most the in-plane distance plus the height above the plane
    return worst + height;
}

// Check that the biarc (or line) is within tolerance of the curve on [t_start, t_end].
//
// This check is done by first approximating the curve with chords, and then checking the chords
// against the biarc/line approximation. The available tolerance is split between the two steps of
// approximation.
bool isWithinTolerance(
    const Handle(Geom_BSplineCurve) & curve,
    double t_start,
    double t_end,
    std::initializer_list<Handle(Geom_TrimmedCurve)> biarc,
    double tolerance
)
{
    // chordTolerance: how far the curve may be from a chord.
    // biarcTolerance: how far a chord may be from the biarc.
    constexpr double chordFraction = 0.1;
    const double chordTolerance = chordFraction * tolerance;
    const double biarcTolerance = tolerance - chordTolerance;

    ++debugCandidates;  // DEBUG-TEMP

    // Helper for fast elimination of poor approximations
    auto nearBiArc = [&](const gp_Pnt& p) {
        return std::ranges::any_of(biarc, [&](const Handle(Geom_TrimmedCurve) & segment) {
            return distanceToArcOrLine(p, segment) <= tolerance;
        });
    };

    // Compute the boundary between the biarc's two curves, for later use with chords that cross
    // that boundary.
    const auto arc1 = *biarc.begin();
    const auto arc2 = biarc.size() == 2 ? *std::next(biarc.begin()) : Handle(Geom_TrimmedCurve)();
    gp_Pnt boundary;
    gp_Vec direction;
    arc1->D1(arc1->LastParameter(), boundary, direction);

    // Break the curve into pieces that can be approximated accurately by chords
    Handle(Geom_BSplineCurve) wholeCurve = Handle(Geom_BSplineCurve)::DownCast(curve->Copy());
    wholeCurve->Segment(t_start, t_end);
    std::deque<Handle(Geom_BSplineCurve)> pieces {wholeCurve};

    while (!pieces.empty()) {
        const Handle(Geom_BSplineCurve) piece = pieces.front();
        pieces.pop_front();
        ++debugSamples;  // DEBUG-TEMP

        // Try approximating the full piece as a single chord
        const TColgp_Array1OfPnt& poles = piece->Poles();
        const gp_Pnt a = poles(poles.Lower());
        const gp_Pnt b = poles(poles.Upper());

        // Attempt quick rejection: even if the chord isn't a good fit, its endpoints are exactly
        // correct. Reject the biarc if either endpoint is far from the biarc
        if (!nearBiArc(a) || !nearBiArc(b)) {
            return false;
        }

        // Compute an upper bound on the chord error: the piece always lies within the convex hull
        // of its poles, so the chord error can be at most the distance of one of these poles to
        // the chord.
        double deviation = 0;
        for (int i = poles.Lower() + 1; i < poles.Upper(); i++) {
            deviation = std::max(deviation, distanceToChord(poles(i), a, b));
        }

        // If the chord is not within tolerance, split the piece and try again
        if (deviation > chordTolerance) {
            const double first = piece->FirstParameter();
            const double last = piece->LastParameter();
            const double mid = (first + last) / 2;
            Handle(Geom_BSplineCurve) left = Handle(Geom_BSplineCurve)::DownCast(piece->Copy());
            Handle(Geom_BSplineCurve) right = Handle(Geom_BSplineCurve)::DownCast(piece->Copy());
            left->Segment(first, mid);
            right->Segment(mid, last);
            pieces.push_back(left);
            pieces.push_back(right);
        }
        else {
            // The chord is within tolerance; check it against the biarc
            if (arc2.IsNull()) {
                // Only one curve
                if (maxDistanceFromChord(a, b, arc1) > biarcTolerance) {
                    return false;
                }
            }
            else {
                // Two curves: check the chord against the closer curve, or split it if needed
                const double side1 = -gp_Vec(boundary, a).Dot(direction);
                const double side2 = -gp_Vec(boundary, b).Dot(direction);
                if (side1 >= 0 && side2 >= 0) {
                    // The chord matches arc1
                    if (maxDistanceFromChord(a, b, arc1) > biarcTolerance) {
                        return false;
                    }
                }
                else if (side1 <= 0 && side2 <= 0) {
                    // The chord matches arc2
                    if (maxDistanceFromChord(a, b, arc2) > biarcTolerance) {
                        return false;
                    }
                }
                else {
                    // The chord crosses the boundary; split it
                    const gp_Pnt split(a.XYZ() + (b.XYZ() - a.XYZ()) * (side1 / (side1 - side2)));
                    if (maxDistanceFromChord(a, split, side1 > 0 ? arc1 : arc2) > biarcTolerance
                        || maxDistanceFromChord(split, b, side2 > 0 ? arc1 : arc2) > biarcTolerance) {
                        return false;
                    }
                }
            }
        }
    }

    // Every piece passed: the whole span is within tolerance of the biarc
    return true;
}

}  // namespace

void BSplineCurveBiArcs::createArcs(
    double tolerance,
    std::list<Geometry*>& new_spans,
    const gp_Pnt& p_start,
    const gp_Vec& v_start,
    double t_start,
    double t_end,
    gp_Pnt& p_end,
    gp_Vec& v_end
) const
{
    this->myCurve->D1(t_end, p_end, v_end);

    const Handle(Geom_BSplineCurve) bspline = Handle(Geom_BSplineCurve)::DownCast(this->myCurve);

    auto makeLine = [&]() {
        Part::GeomLineSegment* line = new Part::GeomLineSegment();
        line->setPoints(
            Base::convertTo<Base::Vector3d>(p_start),
            Base::convertTo<Base::Vector3d>(p_end)
        );
        return line;
    };

    gp_Pnt p1, p2, p3;

    Type can_do_spline_whole
        = calculateBiArcPoints(t_start, p_start, v_start, t_end, p_end, v_end, p1, p2, p3);

    Geometry* arc_object1 = nullptr;
    Geometry* arc_object2 = nullptr;
    Geometry* line_object = nullptr;

    if (can_do_spline_whole == Type::SingleArc) {
        Part::TangentialArc arc1(p_start, v_start, p2);
        Part::TangentialArc arc2(p2, gp_Vec(p3.XYZ() - p2.XYZ()), p_end);

        arc_object1 = arc1.makeArc();
        arc_object2 = arc2.makeArc();
        if (!isWithinTolerance(
                bspline,
                t_start,
                t_end,
                {Handle(Geom_TrimmedCurve)::DownCast(arc_object1->handle()),
                 Handle(Geom_TrimmedCurve)::DownCast(arc_object2->handle())},
                tolerance
            )) {
            delete arc_object1;
            delete arc_object2;
            can_do_spline_whole = Type::SplitCurve;
        }
    }
    else if (can_do_spline_whole == Type::SingleLine) {
        line_object = makeLine();
        if (!isWithinTolerance(
                bspline,
                t_start,
                t_end,
                {Handle(Geom_TrimmedCurve)::DownCast(line_object->handle())},
                tolerance
            )) {
            delete line_object;
            can_do_spline_whole = Type::SplitCurve;
        }
    }

    if (can_do_spline_whole == Type::SingleArc) {
        new_spans.push_back(arc_object1);
        new_spans.push_back(arc_object2);
    }
    else if (can_do_spline_whole == Type::SplitCurve) {
        double t_middle = t_start + ((t_end - t_start) * 0.5);
        gp_Pnt p_middle;
        gp_Vec v_middle;
        createArcs(tolerance, new_spans, p_start, v_start, t_start, t_middle, p_middle, v_middle);  // recursive
        gp_Pnt new_p_end;
        gp_Vec new_v_end;
        createArcs(tolerance, new_spans, p_middle, v_middle, t_middle, t_end, new_p_end, new_v_end);
    }
    else {
        // calculate_biarc_points failed, use the (validated) line
        new_spans.push_back(line_object);
    }
}

BSplineCurveBiArcs::Type BSplineCurveBiArcs::calculateBiArcPoints(
    double t_start,
    const gp_Pnt& p0,
    gp_Vec v_start,
    double t_end,
    const gp_Pnt& p4,
    gp_Vec v_end,
    gp_Pnt& p1,
    gp_Pnt& p2,
    gp_Pnt& p3
) const
{
    if (v_start.Magnitude() < Precision::Intersection()) {
        v_start = gp_Vec(p0, p1);
    }
    if (v_end.Magnitude() < Precision::Intersection()) {
        v_end = gp_Vec(p3, p4);
    }

    v_start.Normalize();
    v_end.Normalize();

    gp_Vec v = p0.XYZ() - p4.XYZ();

    double a = 2 * (v_start * v_end - 1);
    double c = v * v;
    double b = (v * 2) * (v_start + v_end);
    if (fabs(a) < Precision::Intersection()) {
        // Check the tangent of a value between t_start and t_end
        double t_mid = 0.9 * t_start + 0.1 * t_end;
        gp_Pnt p_mid;
        gp_Vec v_mid;
        this->myCurve->D1(t_mid, p_mid, v_mid);
        v_mid.Normalize();
        double a = 2 * (v_start * v_mid - 1);
        if (fabs(a) >= Precision::Intersection()) {
            return Type::SplitCurve;
        }
        return Type::SingleLine;
    }


    double d = b * b - 4 * a * c;
    if (d < 0.0) {
        return Type::SingleLine;
    }

    double sd = sqrt(d);
    double e1 = (-b - sd) / (2.0 * a);
    double e2 = (-b + sd) / (2.0 * a);
    if (e1 > 0 && e2 > 0) {
        return Type::SingleLine;
    }

    double e = e1;
    if (e2 > e) {
        e = e2;
    }
    if (e < 0) {
        return Type::SingleLine;
    }

    p1 = p0.XYZ() + v_start.XYZ() * e;
    p3 = p4.XYZ() - v_end.XYZ() * e;
    p2 = p1.XYZ() * 0.5 + p3.XYZ() * 0.5;


    return Type::SingleArc;
}

BSplineCurveBiArcs::BSplineCurveBiArcs(const Handle(Geom_Curve) & c)
{
    // Work on an exact, non-periodic B-spline version of the curve (conics become rational
    // B-splines), so isWithinTolerance can work with its poles
    Handle(Geom_BSplineCurve) bspline = GeomConvert::CurveToBSplineCurve(c);
    if (bspline->IsPeriodic()) {
        bspline = Handle(Geom_BSplineCurve)::DownCast(bspline->Copy());
        bspline->SetNotPeriodic();
    }
    myCurve = bspline;
}

std::list<Geometry*> BSplineCurveBiArcs::toBiArcs(double tolerance) const
{
    debugSamples = 0;     // DEBUG-TEMP
    debugCandidates = 0;  // DEBUG-TEMP

    gp_Pnt p_start;
    gp_Vec v_start;
    gp_Pnt p_end;
    gp_Vec v_end;
    this->myCurve->D0(this->myCurve->FirstParameter(), p_start);
    this->myCurve->D0(this->myCurve->LastParameter(), p_end);

    std::list<Geometry*> list;

    // the spline is closed
    if (p_start.Distance(p_end) < Precision::Intersection()) {
        double midParameter = (this->myCurve->FirstParameter() + this->myCurve->LastParameter())
            / 2.0;
        this->myCurve->D1(this->myCurve->FirstParameter(), p_start, v_start);
        createArcs(
            tolerance,
            list,
            p_start,
            v_start,
            this->myCurve->FirstParameter(),
            midParameter,
            p_end,
            v_end
        );
        this->myCurve->D1(midParameter, p_start, v_start);
        createArcs(
            tolerance,
            list,
            p_start,
            v_start,
            midParameter,
            this->myCurve->LastParameter(),
            p_end,
            v_end
        );
    }
    else {
        this->myCurve->D1(this->myCurve->FirstParameter(), p_start, v_start);
        createArcs(
            tolerance,
            list,
            p_start,
            v_start,
            this->myCurve->FirstParameter(),
            this->myCurve->LastParameter(),
            p_end,
            v_end
        );
    }

    if (const char* path = std::getenv("BIARCS_SAMPLE_LOG")) {            // DEBUG-TEMP
        if (FILE* f = std::fopen(path, "a")) {                            // DEBUG-TEMP
            std::fprintf(f, "%ld %ld\n", debugSamples, debugCandidates);  // DEBUG-TEMP
            std::fclose(f);                                               // DEBUG-TEMP
        }  // DEBUG-TEMP
    }  // DEBUG-TEMP
    return list;
}
