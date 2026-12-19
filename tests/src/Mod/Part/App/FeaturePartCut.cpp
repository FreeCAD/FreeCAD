// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>

#include <memory>
#include <string>

#include <BRep_Tool.hxx>
#include <QScopeGuard>
#include <QTemporaryDir>
#include <TopoDS.hxx>

#include <App/Expression.h>
#include <App/ObjectIdentifier.h>
#include <App/PropertyLinks.h>
#include <App/VarSet.h>
#include <Base/Precision.h>

#include "Mod/Part/App/FeaturePartCut.h"
#include <src/App/InitApplication.h>

#include "PartTestHelpers.h"

class FeaturePartCutTest: public ::testing::Test, public PartTestHelpers::PartTestHelperClass
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
    }

    void SetUp() override
    {
        createTestDoc();
        _cut = _doc->addObject<Part::Cut>();
    }

    void TearDown() override
    {}

    Part::Cut* _cut = nullptr;  // NOLINT Can't be private in a test framework
};

TEST_F(FeaturePartCutTest, testIntersecting)
{
    // Arrange
    _cut->Base.setValue(_boxes[0]);
    _cut->Tool.setValue(_boxes[1]);

    // Act
    _cut->execute();
    Part::TopoShape ts = _cut->Shape.getValue();
    double volume = PartTestHelpers::getVolume(ts.getShape());
    Base::BoundBox3d bb = ts.getBoundBox();

    // Assert
    EXPECT_DOUBLE_EQ(volume, 3.0);
    // double check using bounds:
    EXPECT_DOUBLE_EQ(bb.MinX, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinY, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinZ, 0.0);
    EXPECT_DOUBLE_EQ(bb.MaxX, 1.0);
    EXPECT_DOUBLE_EQ(bb.MaxY, 1.0);
    EXPECT_DOUBLE_EQ(bb.MaxZ, 3.0);
}

TEST_F(FeaturePartCutTest, testNonIntersecting)
{
    // Arrange
    _cut->Base.setValue(_boxes[0]);
    _cut->Tool.setValue(_boxes[2]);

    // Act
    _cut->execute();
    Part::TopoShape ts = _cut->Shape.getValue();
    double volume = PartTestHelpers::getVolume(ts.getShape());
    Base::BoundBox3d bb = ts.getBoundBox();

    // Assert
    EXPECT_DOUBLE_EQ(volume, 6.0);
    // double check using bounds:
    EXPECT_DOUBLE_EQ(bb.MinX, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinY, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinZ, 0.0);
    EXPECT_DOUBLE_EQ(bb.MaxX, 1.0);
    EXPECT_DOUBLE_EQ(bb.MaxY, 2.0);
    EXPECT_DOUBLE_EQ(bb.MaxZ, 3.0);
}

TEST_F(FeaturePartCutTest, testTouching)
{
    // Arrange
    _cut->Base.setValue(_boxes[0]);
    _cut->Tool.setValue(_boxes[3]);

    // Act
    _cut->execute();
    Part::TopoShape ts = _cut->Shape.getValue();
    double volume = PartTestHelpers::getVolume(ts.getShape());
    Base::BoundBox3d bb = ts.getBoundBox();

    // Assert
    EXPECT_DOUBLE_EQ(volume, 6.0);
    // double check using bounds:
    EXPECT_DOUBLE_EQ(bb.MinX, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinY, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinZ, 0.0);
    EXPECT_DOUBLE_EQ(bb.MaxX, 1.0);
    EXPECT_DOUBLE_EQ(bb.MaxY, 2.0);
    EXPECT_DOUBLE_EQ(bb.MaxZ, 3.0);
}

TEST_F(FeaturePartCutTest, testAlmostTouching)
{
    // Arrange
    _cut->Base.setValue(_boxes[0]);
    _cut->Tool.setValue(_boxes[4]);

    // Act
    _cut->execute();
    Part::TopoShape ts = _cut->Shape.getValue();
    double volume = PartTestHelpers::getVolume(ts.getShape());
    Base::BoundBox3d bb = ts.getBoundBox();

    // Assert
    EXPECT_DOUBLE_EQ(volume, 6.0);
    // double check using bounds:
    EXPECT_DOUBLE_EQ(bb.MinX, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinY, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinZ, 0.0);
    EXPECT_DOUBLE_EQ(bb.MaxX, 1.0);
    EXPECT_DOUBLE_EQ(bb.MaxY, 2.0);
    EXPECT_DOUBLE_EQ(bb.MaxZ, 3.0);
}

TEST_F(FeaturePartCutTest, testBarelyIntersecting)
{
    // Arrange
    _cut->Base.setValue(_boxes[0]);
    _cut->Tool.setValue(_boxes[5]);  // NOLINT magic number

    // Act
    _cut->execute();
    Part::TopoShape ts = _cut->Shape.getValue();
    double volume = PartTestHelpers::getVolume(ts.getShape());
    double target = 6 - PartTestHelpers::minimalDistance * 3;  // NOLINT 3 dimensions in a Volume
    Base::BoundBox3d bb = ts.getBoundBox();

    // Assert
    // Using FLOAT, not DOUBLE here so test library comparison is of reasonable precision 1e07
    // rather than 1e15 See
    // https://google.github.io/googletest/reference/assertions.html#floating-point
    EXPECT_FLOAT_EQ(volume, target);
    // double check using bounds:
    EXPECT_DOUBLE_EQ(bb.MinX, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinY, 0.0);
    EXPECT_DOUBLE_EQ(bb.MinZ, 0.0);
    EXPECT_DOUBLE_EQ(bb.MaxX, 1.0);
    EXPECT_DOUBLE_EQ(bb.MaxY, 2.0 - PartTestHelpers::minimalDistance);
    EXPECT_DOUBLE_EQ(bb.MaxZ, 3.0);
}

TEST_F(FeaturePartCutTest, testMustExecute)
{
    // Assert initially we don't need to execute
    EXPECT_FALSE(_cut->mustExecute());
    // Act to change one property
    _cut->Base.setValue(_boxes[0]);
    // Assert we still can't execute
    EXPECT_FALSE(_cut->mustExecute());
    // Act to complete the properties we need
    _cut->Tool.setValue(_boxes[1]);
    // Assert that we now must execute
    EXPECT_TRUE(_cut->mustExecute());
    // Act to execute
    _doc->recompute();
    // Assert we don't need to execute anymore
    EXPECT_FALSE(_cut->mustExecute());
}

TEST_F(FeaturePartCutTest, testGetProviderName)
{
    // Act
    _cut->execute();
    const char* name = _cut->getViewProviderName();
    // Assert
    EXPECT_STREQ(name, "PartGui::ViewProviderBoolean");
}

TEST_F(FeaturePartCutTest, testMapping)
{

    // Arrange
    _cut->Base.setValue(_boxes[0]);
    _cut->Tool.setValue(_boxes[1]);
    // Act
    _cut->execute();
    const Part::TopoShape& ts1 = _cut->Shape.getShape();
    // Assert
    EXPECT_EQ(ts1.getElementMap().size(), 26);
}

TEST(PartCutExpressionTest, restoredExpressionFollowsVertexThroughCut)
{
    tests::initApplication();
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());
    const auto filename = directory.filePath(QStringLiteral("VertexExpression.FCStd")).toStdString();

    auto& app = App::GetApplication();
    auto* doc = app.newDocument("VertexExpression");
    const auto closeDocument = qScopeGuard([&] {
        if (doc) {
            app.closeDocument(doc);
        }
    });
    ASSERT_NE(doc, nullptr);

    constexpr double blockSize = 100.0;
    constexpr double toolSize = 50.0;
    constexpr double toolInset = 25.0;
    constexpr double toolOverlap = 30.0;
    auto* block = doc->addObject<Part::Box>("Block");
    block->Length.setValue(blockSize);
    block->Width.setValue(blockSize);
    block->Height.setValue(blockSize);
    auto* tool = doc->addObject<Part::Box>("Tool");
    tool->Length.setValue(toolSize);
    tool->Width.setValue(toolSize);
    tool->Height.setValue(toolSize);
    tool->Placement.setValue(
        Base::Placement(Base::Vector3d(2 * blockSize, toolInset, toolInset), Base::Rotation())
    );

    auto* cut = doc->addObject<Part::Cut>("Cut");
    cut->Base.setValue(block);
    cut->Tool.setValue(tool);
    doc->recompute();

    // Locate the corner by position because its vertex number can change after the cut.
    const gp_Pnt corner(blockSize, 0.0, blockSize);
    const auto& shape = cut->Shape.getShape();
    const auto vertexCount = shape.countSubShapes(TopAbs_VERTEX);
    std::string vertex;
    for (unsigned long index = 1; index <= vertexCount; ++index) {
        const auto candidate = shape.getSubShape(TopAbs_VERTEX, static_cast<int>(index));
        if (BRep_Tool::Pnt(TopoDS::Vertex(candidate)).IsEqual(corner, Base::Precision::Confusion())) {
            vertex = "Vertex" + std::to_string(index);
            break;
        }
    }
    ASSERT_FALSE(vertex.empty());
    auto* measure = doc->addObject<App::VarSet>("Measure");
    measure->addDynamicProperty("App::PropertyFloat", "CornerZ");
    const auto property = App::ObjectIdentifier::parse(measure, "CornerZ");
    measure->setExpression(
        property,
        std::shared_ptr<App::Expression>(
            App::Expression::parse(measure, "Cut.<<" + vertex + ">>._shape.Point.z")
        )
    );
    doc->recompute();
    ASSERT_TRUE(doc->saveAs(filename.c_str()));
    ASSERT_TRUE(app.closeDocument(doc));
    doc = nullptr;

    doc = app.openDocument(filename.c_str());
    ASSERT_NE(doc, nullptr);
    auto* restoredMeasure = doc->getObject("Measure");
    auto* restoredTool = freecad_cast<Part::Box*>(doc->getObject("Tool"));
    auto* restoredCut = freecad_cast<Part::Cut*>(doc->getObject("Cut"));
    ASSERT_NE(restoredMeasure, nullptr);
    ASSERT_NE(restoredTool, nullptr);
    ASSERT_NE(restoredCut, nullptr);
    const auto* value = freecad_cast<App::PropertyFloat*>(
        restoredMeasure->getPropertyByName("CornerZ")
    );
    ASSERT_NE(value, nullptr);
    ASSERT_DOUBLE_EQ(value->getValue(), corner.Z());

    const auto& references = App::PropertyLinkBase::getElementReferences(restoredCut);
    EXPECT_TRUE(references.contains(&restoredMeasure->ExpressionEngine));

    // Move the tool into the block so the boolean operation changes its topology.
    restoredTool->Placement.setValue(
        Base::Placement(Base::Vector3d(blockSize - toolOverlap, toolInset, toolInset), Base::Rotation())
    );
    doc->recompute();
    ASSERT_GT(restoredCut->Shape.getShape().countSubShapes(TopAbs_VERTEX), vertexCount);
    EXPECT_DOUBLE_EQ(value->getValue(), corner.Z());
}

// See FeaturePartCommon.cpp for a history test.  It would be exactly the same and redundant here.
