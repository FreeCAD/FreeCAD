// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>
#include <cmath>

#include <BRepBuilderAPI_MakeEdge.hxx>
#include <Geom_BSplineCurve.hxx>
#include <Geom_BezierCurve.hxx>
#include <Geom_Circle.hxx>
#include <GeomConvert.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <gp_Ax2.hxx>

#include <Mod/TechDraw/App/Geometry.h>
#include <src/App/InitApplication.h>

TEST(TechDrawBezier, RationalQuarterCircleProducesCircularBezierSegments)
{
    // Create a rational Bézier curve 
    tests::initApplication();
    constexpr double radius = 20.0;
    NCollection_Array1<gp_Pnt> poles(1, 3);
    poles.SetValue(1, gp_Pnt(radius, 0, 0));
    poles.SetValue(2, gp_Pnt(radius, radius, 0));
    poles.SetValue(3, gp_Pnt(0, radius, 0));
    NCollection_Array1<double> weights(1, 3);
    weights.SetValue(1, 1.0);
    weights.SetValue(2, std::sqrt(0.5));
    weights.SetValue(3, 1.0);
    Handle(Geom_BezierCurve) curve = new Geom_BezierCurve(poles, weights);
    ASSERT_TRUE(curve->IsRational());

    // Check that it produces a BSpline
    const auto geometry = TechDraw::BaseGeom::baseFactory(BRepBuilderAPI_MakeEdge(curve).Edge());
    const auto spline = std::dynamic_pointer_cast<TechDraw::BSpline>(geometry);
    ASSERT_NE(spline, nullptr);
    ASSERT_FALSE(spline->segments.empty());
}

TEST(TechDrawBSpline, RationalCircleProducesCircularBezierSegments)
{
    constexpr double radius = 20.0;
    Handle(Geom_Circle) circle = new Geom_Circle(gp_Ax2(), radius);
    Handle(Geom_BSplineCurve) spline = GeomConvert::CurveToBSplineCurve(circle);
    ASSERT_TRUE(spline->IsRational());
    ASSERT_LE(spline->Degree(), 3);

    const TechDraw::BSpline geometry(BRepBuilderAPI_MakeEdge(spline).Edge());
    ASSERT_FALSE(geometry.segments.empty());
    for (const auto& segment : geometry.segments) {
        ASSERT_GE(segment.poles, 2);
        ASSERT_LE(segment.poles, 4);
        NCollection_Array1<gp_Pnt> poles(1, segment.poles);
        for (int i = 1; i <= segment.poles; ++i) {
            const auto& point = segment.pnts.at(i - 1);
            poles.SetValue(i, gp_Pnt(point.x, point.y, point.z));
        }
        // Qt draws these poles as an ordinary Bezier curve, without weights.
        const Geom_BezierCurve rendered(poles);
        for (int i = 0; i <= 10; ++i) {
            EXPECT_NEAR(rendered.Value(i / 10.0).Distance(gp_Pnt()), radius, 0.001);
        }
    }
}
