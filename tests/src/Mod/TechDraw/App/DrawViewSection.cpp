// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <algorithm>
#include <limits>
#include <string>
#include <utility>
#include <vector>

#include <BRepBuilderAPI_MakePolygon.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <gp_Pnt.hxx>

#include <src/App/InitApplication.h>
#include <App/Document.h>
#include <Base/Interpreter.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/TechDraw/App/DrawComplexSection.h>
#include <Mod/TechDraw/App/DrawViewSection.h>
#include <Mod/TechDraw/App/Geometry.h>

class TestDrawViewSection: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
        Base::Interpreter().loadModule("TechDraw");
    }

    void SetUp() override
    {
        _docName = App::GetApplication().getUniqueDocumentName("test");
        _doc = App::GetApplication().newDocument(_docName.c_str(), "testUser");
    }

    void TearDown() override
    {
        App::GetApplication().closeDocument(_docName.c_str());
    }

    App::Document* document() const
    {
        return _doc;
    }

private:
    std::string _docName;
    App::Document* _doc {};
};

// The section line is placed where the user clicked, which is generally not the
// centre of the cut. The view must report the section origin where the drawn
// geometry actually puts it, so that placement aligns it with the section line.
TEST_F(TestDrawViewSection, sectionOriginInViewMatchesGeometry)
{
    constexpr double scale = 2.0;
    auto* box = document()->addObject<Part::Feature>("Box");
    box->Shape.setValue(BRepPrimAPI_MakeBox(100.0, 100.0, 100.0).Solid());

    auto* base = document()->addObject<TechDraw::DrawViewPart>("View");
    base->overrideKeepUpdated(true);
    base->Source.setValues({box});
    base->Direction.setValue(0.0, 0.0, 1.0);
    base->XDirection.setValue(1.0, 0.0, 0.0);

    auto* section = document()->addObject<TechDraw::DrawViewSection>("Section");
    section->overrideKeepUpdated(true);
    section->ScaleType.setValue("Custom");
    section->Scale.setValue(scale);
    section->BaseView.setValue(base);
    section->Source.setValues({box});
    section->SectionNormal.setValue(0.0, -1.0, 0.0);
    section->XDirection.setValue(1.0, 0.0, 0.0);
    // Off centre in both directions of the section view: the cut centroid is
    // at x = 50, z = 50.
    section->SectionOrigin.setValue(20.0, 50.0, 30.0);
    document()->recompute();

    const auto vertices = section->getVertexGeometry();
    ASSERT_FALSE(vertices.empty());
    double xMin = std::numeric_limits<double>::max();
    double xMax = std::numeric_limits<double>::lowest();
    double yMin = std::numeric_limits<double>::max();
    double yMax = std::numeric_limits<double>::lowest();
    for (const auto& vertex : vertices) {
        // Geometry is stored with Y inverted.
        xMin = std::min(xMin, vertex->x());
        xMax = std::max(xMax, vertex->x());
        yMin = std::min(yMin, -vertex->y());
        yMax = std::max(yMax, -vertex->y());
    }

    // The section looks along -Y with X to the right, so Z is up.
    const Base::Vector3d origin = section->getSectionOriginInView() * scale;
    constexpr double tolerance = 1.0e-6;
    EXPECT_NEAR(xMin, origin.x - 20.0 * scale, tolerance);
    EXPECT_NEAR(xMax, origin.x + 80.0 * scale, tolerance);
    EXPECT_NEAR(yMin, origin.y - 30.0 * scale, tolerance);
    EXPECT_NEAR(yMax, origin.y + 70.0 * scale, tolerance);
}

// With the GUI up the cut runs in a worker thread and the view waits for it. A
// section plane which leaves nothing of the source gives an empty cut. It has to
// end the wait like any other cut: the Section View task waits for the result,
// and a view that still waits is not recomputed.
TEST_F(TestDrawViewSection, emptyCutEndsWaitingForCut)
{
    auto* box = document()->addObject<Part::Feature>("Box");
    box->Shape.setValue(BRepPrimAPI_MakeBox(10.0, 10.0, 10.0).Solid());

    auto* base = document()->addObject<TechDraw::DrawViewPart>("View");
    base->overrideKeepUpdated(true);
    base->Source.setValues({box});
    base->Direction.setValue(0.0, 0.0, 1.0);
    base->XDirection.setValue(1.0, 0.0, 0.0);

    auto* section = document()->addObject<TechDraw::DrawViewSection>("Section");
    section->overrideKeepUpdated(true);
    section->ScaleType.setValue("Custom");
    section->Scale.setValue(1.0);
    section->BaseView.setValue(base);
    section->Source.setValues({box});
    section->SectionNormal.setValue(1.0, 0.0, 0.0);
    section->XDirection.setValue(0.0, 1.0, 0.0);
    // The plane misses the box, which lies entirely on the side that is cut away.
    section->SectionOrigin.setValue(-5.0, 5.0, 5.0);
    document()->recompute();
    ASSERT_FALSE(section->hasGeometry());

    // The tests run without the GUI, where the cut is made synchronously. Replay
    // what sectionExec() does around a cut that runs in a worker thread.
    section->waitingForCut(true);
    section->makeSectionCut(box->Shape.getValue());
    section->onSectionCutFinished();

    EXPECT_FALSE(section->waitingForCut());
    EXPECT_FALSE(section->waitingForResult());
}

// The base view draws the line of a complex section, with its arrows, whenever it
// is painted. That happens before the section has been computed for the first
// time: both are new and the document recomputes the base view first. The arrow
// directions follow from the profile alone, so the section has to give them at
// any time, and the same ones as once it is computed.
TEST_F(TestDrawViewSection, complexSectionArrowDirsBeforeFirstRecompute)
{
    auto* box = document()->addObject<Part::Feature>("Box");
    box->Shape.setValue(BRepPrimAPI_MakeBox(100.0, 100.0, 10.0).Solid());

    auto* base = document()->addObject<TechDraw::DrawViewPart>("View");
    base->overrideKeepUpdated(true);
    base->Source.setValues({box});
    base->Direction.setValue(0.0, 0.0, 1.0);
    base->XDirection.setValue(1.0, 0.0, 0.0);
    document()->recompute();

    // A profile of one segment and one of three: the tool is closed differently.
    const std::vector<std::vector<gp_Pnt>> profiles {
        {gp_Pnt(-20.0, 50.0, 5.0), gp_Pnt(120.0, 50.0, 5.0)},
        {gp_Pnt(-20.0, 30.0, 5.0),
         gp_Pnt(40.0, 30.0, 5.0),
         gp_Pnt(60.0, 70.0, 5.0),
         gp_Pnt(120.0, 70.0, 5.0)},
    };
    for (const auto& points : profiles) {
        SCOPED_TRACE(testing::Message() << "profile of " << points.size() - 1 << " segment(s)");
        BRepBuilderAPI_MakePolygon polygon;
        for (const auto& point : points) {
            polygon.Add(point);
        }
        auto* profile = document()->addObject<Part::Feature>("Profile");
        profile->Shape.setValue(polygon.Wire());

        auto* section = document()->addObject<TechDraw::DrawComplexSection>("ComplexSection");
        section->overrideKeepUpdated(true);
        section->ScaleType.setValue("Custom");
        section->Scale.setValue(1.0);
        section->BaseView.setValue(base);
        section->Source.setValues({box});
        section->CuttingToolWireObject.setValue(profile);
        section->Direction.setValue(0.0, -1.0, 0.0);
        section->SectionNormal.setValue(0.0, -1.0, 0.0);
        section->XDirection.setValue(1.0, 0.0, 0.0);
        section->SectionOrigin.setValue(50.0, 50.0, 5.0);

        std::pair<Base::Vector3d, Base::Vector3d> before;
        ASSERT_NO_THROW(before = section->sectionLineArrowDirs());

        document()->recompute();
        ASSERT_TRUE(section->hasGeometry());
        const std::pair<Base::Vector3d, Base::Vector3d> after = section->sectionLineArrowDirs();

        constexpr double tolerance = 1.0e-6;
        EXPECT_NEAR(after.first.Length(), 1.0, tolerance);
        EXPECT_NEAR(after.second.Length(), 1.0, tolerance);
        EXPECT_TRUE(before.first.IsEqual(after.first, tolerance));
        EXPECT_TRUE(before.second.IsEqual(after.second, tolerance));
    }
}
