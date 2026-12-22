// SPDX-License-Identifier: LGPL-2.1-or-later

#include <gtest/gtest.h>
#include <algorithm>
#include <memory>
#include <string>
#include <string_view>

#include "src/App/InitApplication.h"

#include <App/Application.h>
#include <App/Document.h>
#include <App/DocumentObjectGroup.h>
#include <App/GeoFeatureGroupExtension.h>
#include <App/Part.h>

#include <Mod/PartDesign/App/Body.h>
#include <Mod/PartDesign/App/Feature.h>
#include <Mod/PartDesign/App/FeatureBoolean.h>
#include <Mod/PartDesign/App/FeaturePad.h>
#include <Mod/Sketcher/App/SketchObject.h>

// NOLINTBEGIN(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)

class GeoFeatureGroupTest: public ::testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        tests::initApplication();
    }

    void SetUp() override
    {
        _docName = App::GetApplication().getUniqueDocumentName("GeoTest");
        _doc = App::GetApplication().newDocument(_docName.c_str(), "testUser");
    }

    void TearDown() override
    {
        App::GetApplication().closeDocument(_docName.c_str());
    }

    App::Document* _doc = nullptr;
    std::string _docName;
};

void createRectangle(Sketcher::SketchObject* sketch, double width, double height)
{
    auto line1 = std::make_unique<Part::GeomLineSegment>();
    line1->setPoints(Base::Vector3d(0, 0, 0), Base::Vector3d(width, 0, 0));
    sketch->addGeometry(line1.release(), false);

    auto line2 = std::make_unique<Part::GeomLineSegment>();
    line2->setPoints(Base::Vector3d(width, 0, 0), Base::Vector3d(width, height, 0));
    sketch->addGeometry(line2.release(), false);

    auto line3 = std::make_unique<Part::GeomLineSegment>();
    line3->setPoints(Base::Vector3d(width, height, 0), Base::Vector3d(0, height, 0));
    sketch->addGeometry(line3.release(), false);

    auto line4 = std::make_unique<Part::GeomLineSegment>();
    line4->setPoints(Base::Vector3d(0, height, 0), Base::Vector3d(0, 0, 0));
    sketch->addGeometry(line4.release(), false);

    auto createConstraint = [](Sketcher::ConstraintType type,
                               int geo1,
                               Sketcher::PointPos pos1,
                               int geo2,
                               Sketcher::PointPos pos2) {
        auto c = std::make_unique<Sketcher::Constraint>();

        c->Type = type;

        c->setGeoId(0, geo1);
        c->setPosId(0, pos1);
        c->setGeoId(1, geo2);
        c->setPosId(1, pos2);

        return c;
    };

    sketch->addConstraint(createConstraint(
                              Sketcher::ConstraintType::Coincident,
                              0,
                              Sketcher::PointPos::end,
                              1,
                              Sketcher::PointPos::start
    )
                              .release());

    sketch->addConstraint(createConstraint(
                              Sketcher::ConstraintType::Coincident,
                              1,
                              Sketcher::PointPos::end,
                              2,
                              Sketcher::PointPos::start
    )
                              .release());

    sketch->addConstraint(createConstraint(
                              Sketcher::ConstraintType::Coincident,
                              2,
                              Sketcher::PointPos::end,
                              3,
                              Sketcher::PointPos::start
    )
                              .release());

    sketch->addConstraint(createConstraint(
                              Sketcher::ConstraintType::Coincident,
                              3,
                              Sketcher::PointPos::end,
                              0,
                              Sketcher::PointPos::start
    )
                              .release());
}

PartDesign::Body* addPaddedBody(
    App::Document* doc,
    const std::string& name,
    double width,
    double height
)
{
    auto* body = doc->addObject<PartDesign::Body>(name.c_str());
    const std::string sketchName = name + "Sketch";
    auto* sketch = doc->addObject<Sketcher::SketchObject>(sketchName.c_str());
    body->addObject(sketch);
    createRectangle(sketch, width, height);
    const std::string padName = name + "Pad";
    auto* pad = doc->addObject<PartDesign::Pad>(padName.c_str());
    body->addObject(pad);
    pad->Profile.setValue(sketch);
    pad->Length.setValue(10.0);
    return body;
}

PartDesign::Boolean* addBoolean(
    App::Document* doc,
    PartDesign::Body* resultBody,
    const std::string& name,
    const std::vector<App::DocumentObject*>& tools
)
{
    auto* boolOp = doc->addObject<PartDesign::Boolean>(name.c_str());
    resultBody->addObject(boolOp);
    boolOp->Type.setValue("Fuse");
    boolOp->setObjects(tools);
    return boolOp;
}

void removeBodyFromDocument(PartDesign::Body* body)
{
    const std::string name = body->getNameInDocument();
    body->removeObjectsFromDocument();
    body->getDocument()->removeObject(name.c_str());
}

bool containsObject(const std::vector<App::DocumentObject*>& objects, std::string_view name)
{
    return std::ranges::any_of(objects, [name](const App::DocumentObject* obj) {
        return obj && obj->getNameInDocument()
            && std::string_view(obj->getNameInDocument()) == name;
    });
}

TEST_F(GeoFeatureGroupTest, testDocumentObjectGroupAcceptsBoolean)
{
    auto group = _doc->addObject<App::DocumentObjectGroup>("Group");

    auto body1 = _doc->addObject<PartDesign::Body>("Body10x10");
    group->addObject(body1);

    auto sketch1 = _doc->addObject<Sketcher::SketchObject>("Sketch1");
    body1->addObject(sketch1);
    createRectangle(sketch1, 10.0, 10.0);

    auto pad1 = _doc->addObject<PartDesign::Pad>("Pad10");
    body1->addObject(pad1);
    pad1->Profile.setValue(sketch1);
    pad1->Length.setValue(10.0);
    body1->Group.setValue({sketch1, pad1});

    auto body2 = _doc->addObject<PartDesign::Body>("Body10x20");
    group->addObject(body2);

    auto sketch2 = _doc->addObject<Sketcher::SketchObject>("Sketch2");
    body2->addObject(sketch2);
    createRectangle(sketch2, 10.0, 20.0);

    auto pad2 = _doc->addObject<PartDesign::Pad>("Pad20");
    body2->addObject(pad2);
    pad2->Profile.setValue(sketch2);
    pad2->Length.setValue(20.0);  // 20 in height difference
    body2->Group.setValue({sketch2, pad2});

    auto boolOp = _doc->addObject<PartDesign::Boolean>("BooleanOp");
    body1->addObject(boolOp);

    boolOp->Type.setValue("Fuse");

    boolOp->Group.setValue({body2});
    _doc->recompute();

    std::vector<App::Property*> list;
    group->getPropertyList(list);
    for (App::Property* prop : list) {
        EXPECT_TRUE(App::GeoFeatureGroupExtension::isLinkValid(prop));
    }
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyWithBooleanKeepsToolBodies)
{
    auto resultBody = _doc->addObject<PartDesign::Body>("ResultBody");
    auto resultSketch = _doc->addObject<Sketcher::SketchObject>("ResultSketch");
    resultBody->addObject(resultSketch);
    createRectangle(resultSketch, 10.0, 10.0);
    auto resultPad = _doc->addObject<PartDesign::Pad>("ResultPad");
    resultBody->addObject(resultPad);
    resultPad->Profile.setValue(resultSketch);
    resultPad->Length.setValue(10.0);

    auto toolBody1 = _doc->addObject<PartDesign::Body>("ToolBody1");
    auto toolSketch1 = _doc->addObject<Sketcher::SketchObject>("ToolSketch1");
    toolBody1->addObject(toolSketch1);
    createRectangle(toolSketch1, 10.0, 20.0);
    auto toolPad1 = _doc->addObject<PartDesign::Pad>("ToolPad1");
    toolBody1->addObject(toolPad1);
    toolPad1->Profile.setValue(toolSketch1);
    toolPad1->Length.setValue(10.0);

    auto toolBody2 = _doc->addObject<PartDesign::Body>("ToolBody2");
    auto toolSketch2 = _doc->addObject<Sketcher::SketchObject>("ToolSketch2");
    toolBody2->addObject(toolSketch2);
    createRectangle(toolSketch2, 20.0, 10.0);
    auto toolPad2 = _doc->addObject<PartDesign::Pad>("ToolPad2");
    toolBody2->addObject(toolPad2);
    toolPad2->Profile.setValue(toolSketch2);
    toolPad2->Length.setValue(10.0);

    auto boolOp = _doc->addObject<PartDesign::Boolean>("BooleanOp");
    resultBody->addObject(boolOp);
    boolOp->Type.setValue("Fuse");
    boolOp->setObjects({toolBody1, toolBody2});
    _doc->recompute();

    ASSERT_TRUE(resultBody->hasObject(boolOp));
    ASSERT_EQ(boolOp->Group.getValues().size(), 2u);

    boolOp->removeObjectsFromDocument();

    EXPECT_NE(_doc->getObject("ToolBody1"), nullptr);
    EXPECT_NE(_doc->getObject("ToolSketch1"), nullptr);
    EXPECT_NE(_doc->getObject("ToolPad1"), nullptr);
    EXPECT_NE(_doc->getObject("ToolBody2"), nullptr);
    EXPECT_NE(_doc->getObject("ToolSketch2"), nullptr);
    EXPECT_NE(_doc->getObject("ToolPad2"), nullptr);

    const std::string resultName = resultBody->getNameInDocument();
    resultBody->removeObjectsFromDocument();
    _doc->removeObject(resultName.c_str());

    EXPECT_EQ(_doc->getObject(resultName.c_str()), nullptr);
    EXPECT_EQ(_doc->getObject("BooleanOp"), nullptr);
    EXPECT_EQ(_doc->getObject("ResultSketch"), nullptr);
    EXPECT_EQ(_doc->getObject("ResultPad"), nullptr);

    auto survivingToolBody1 = _doc->getObject("ToolBody1");
    ASSERT_NE(survivingToolBody1, nullptr);
    EXPECT_TRUE(survivingToolBody1->isDerivedFrom<PartDesign::Body>());
    EXPECT_NE(_doc->getObject("ToolSketch1"), nullptr);
    EXPECT_NE(_doc->getObject("ToolPad1"), nullptr);
    EXPECT_NE(_doc->getObject("ToolBody2"), nullptr);
    EXPECT_NE(_doc->getObject("ToolSketch2"), nullptr);
    EXPECT_NE(_doc->getObject("ToolPad2"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyWithChainedBooleansKeepsNestedTools)
{
    auto tool1 = addPaddedBody(_doc, "ChainTool1", 10.0, 10.0);
    auto tool2 = addPaddedBody(_doc, "ChainTool2", 20.0, 10.0);
    auto innerBody = addPaddedBody(_doc, "ChainInner", 10.0, 10.0);
    auto innerBool = addBoolean(_doc, innerBody, "ChainInnerBool", {tool1, tool2});
    auto outerBody = addPaddedBody(_doc, "ChainOuter", 10.0, 10.0);
    auto outerBool = addBoolean(_doc, outerBody, "ChainOuterBool", {innerBody, tool1});
    _doc->recompute();

    ASSERT_TRUE(innerBody->hasObject(innerBool));
    ASSERT_TRUE(outerBody->hasObject(outerBool));
    ASSERT_EQ(outerBool->Group.getValues().size(), 2u);

    removeBodyFromDocument(outerBody);

    EXPECT_EQ(_doc->getObject("ChainOuter"), nullptr);
    EXPECT_EQ(_doc->getObject("ChainOuterBool"), nullptr);
    EXPECT_NE(_doc->getObject("ChainInner"), nullptr);
    EXPECT_NE(_doc->getObject("ChainInnerBool"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool1"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool2"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool1Pad"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool2Pad"), nullptr);

    removeBodyFromDocument(innerBody);

    EXPECT_EQ(_doc->getObject("ChainInner"), nullptr);
    EXPECT_EQ(_doc->getObject("ChainInnerBool"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool1"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool2"), nullptr);
    _doc->recompute();
    EXPECT_NE(_doc->getObject("ChainTool1Pad"), nullptr);
    EXPECT_NE(_doc->getObject("ChainTool2Pad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyWithMultipleAndEmptyBooleans)
{
    auto result = addPaddedBody(_doc, "MultiResult", 10.0, 10.0);
    auto tool = addPaddedBody(_doc, "MultiTool", 10.0, 20.0);
    auto boolOp = addBoolean(_doc, result, "MultiBool", {tool});
    auto emptyBool = addBoolean(
        _doc,
        result,
        "MultiEmptyBool",
        std::vector<App::DocumentObject*> {}
    );
    _doc->recompute();

    ASSERT_EQ(boolOp->Group.getValues().size(), 1u);
    ASSERT_TRUE(emptyBool->Group.getValues().empty());

    removeBodyFromDocument(result);

    EXPECT_EQ(_doc->getObject("MultiResult"), nullptr);
    EXPECT_EQ(_doc->getObject("MultiResultSketch"), nullptr);
    EXPECT_EQ(_doc->getObject("MultiResultPad"), nullptr);
    EXPECT_EQ(_doc->getObject("MultiBool"), nullptr);
    EXPECT_EQ(_doc->getObject("MultiEmptyBool"), nullptr);
    EXPECT_NE(_doc->getObject("MultiTool"), nullptr);
    EXPECT_NE(_doc->getObject("MultiToolSketch"), nullptr);
    EXPECT_NE(_doc->getObject("MultiToolPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyWithBooleanUndoRedo)
{
    auto result = addPaddedBody(_doc, "UndoResult", 10.0, 10.0);
    auto tool1 = addPaddedBody(_doc, "UndoTool1", 10.0, 10.0);
    auto tool2 = addPaddedBody(_doc, "UndoTool2", 20.0, 10.0);
    auto boolOp = addBoolean(_doc, result, "UndoBool", {tool1, tool2});
    _doc->recompute();

    const std::string resultName = result->getNameInDocument();
    const std::string boolName = boolOp->getNameInDocument();

    _doc->openTransaction("Delete result body");
    removeBodyFromDocument(result);
    _doc->commitTransaction();

    EXPECT_EQ(_doc->getObject(resultName.c_str()), nullptr);
    EXPECT_EQ(_doc->getObject(boolName.c_str()), nullptr);
    EXPECT_NE(_doc->getObject("UndoTool1"), nullptr);
    EXPECT_NE(_doc->getObject("UndoTool2"), nullptr);

    ASSERT_TRUE(_doc->undo());
    EXPECT_NE(_doc->getObject(resultName.c_str()), nullptr);
    auto* restoredResult = _doc->getObject(resultName.c_str());
    ASSERT_TRUE(restoredResult->isDerivedFrom<PartDesign::Body>());

    auto* restoredBool = _doc->getObject(boolName.c_str());
    ASSERT_NE(restoredBool, nullptr);
    ASSERT_TRUE(restoredBool->isDerivedFrom<PartDesign::Boolean>());
    const auto& restoredTools = static_cast<PartDesign::Boolean*>(restoredBool)->Group.getValues();
    ASSERT_EQ(restoredTools.size(), 2u);
    EXPECT_NE(std::ranges::find(restoredTools, _doc->getObject("UndoTool1")), restoredTools.end());
    EXPECT_NE(std::ranges::find(restoredTools, _doc->getObject("UndoTool2")), restoredTools.end());
    EXPECT_NE(_doc->getObject("UndoTool1"), nullptr);
    EXPECT_NE(_doc->getObject("UndoTool2"), nullptr);

    ASSERT_TRUE(_doc->redo());
    EXPECT_EQ(_doc->getObject(resultName.c_str()), nullptr);
    EXPECT_EQ(_doc->getObject(boolName.c_str()), nullptr);
    EXPECT_NE(_doc->getObject("UndoTool1"), nullptr);
    EXPECT_NE(_doc->getObject("UndoTool2"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBooleanFeatureAndExplicitToolBody)
{
    auto result = addPaddedBody(_doc, "DirectResult", 10.0, 10.0);
    auto tool1 = addPaddedBody(_doc, "DirectTool1", 10.0, 10.0);
    auto tool2 = addPaddedBody(_doc, "DirectTool2", 20.0, 10.0);
    auto boolOp = addBoolean(_doc, result, "DirectBool", {tool1, tool2});
    _doc->recompute();

    const std::string boolName = boolOp->getNameInDocument();
    _doc->removeObject(boolName.c_str());

    EXPECT_EQ(_doc->getObject(boolName.c_str()), nullptr);
    EXPECT_NE(_doc->getObject("DirectResult"), nullptr);
    EXPECT_NE(_doc->getObject("DirectResultPad"), nullptr);
    EXPECT_NE(_doc->getObject("DirectTool1"), nullptr);
    EXPECT_NE(_doc->getObject("DirectTool1Pad"), nullptr);
    EXPECT_NE(_doc->getObject("DirectTool2"), nullptr);
    EXPECT_NE(_doc->getObject("DirectTool2Pad"), nullptr);

    removeBodyFromDocument(tool1);

    EXPECT_EQ(_doc->getObject("DirectTool1"), nullptr);
    EXPECT_EQ(_doc->getObject("DirectTool1Sketch"), nullptr);
    EXPECT_EQ(_doc->getObject("DirectTool1Pad"), nullptr);
    EXPECT_NE(_doc->getObject("DirectTool2"), nullptr);
    EXPECT_NE(_doc->getObject("DirectTool2Pad"), nullptr);
    EXPECT_NE(_doc->getObject("DirectResult"), nullptr);
    EXPECT_NE(_doc->getObject("DirectResultPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testGetAllChildrenSkipsBooleanToolReferences)
{
    auto group = _doc->addObject<App::DocumentObjectGroup>("ToolRefGroup");
    auto result = addPaddedBody(_doc, "GroupResult", 10.0, 10.0);
    group->addObject(result);
    auto tool = addPaddedBody(_doc, "GroupTool", 10.0, 20.0);
    auto boolOp = addBoolean(_doc, result, "GroupBool", {tool});
    _doc->recompute();

    auto children = group->getAllChildren();
    EXPECT_TRUE(containsObject(children, "GroupResult"));
    EXPECT_TRUE(boolOp->getAllChildren().empty());
    EXPECT_FALSE(containsObject(children, "GroupTool"));
    EXPECT_FALSE(containsObject(children, "GroupToolSketch"));
    EXPECT_FALSE(containsObject(children, "GroupToolPad"));

    group->removeObjectsFromDocument();
    _doc->removeObject("ToolRefGroup");

    EXPECT_EQ(_doc->getObject("ToolRefGroup"), nullptr);
    EXPECT_EQ(_doc->getObject("GroupResult"), nullptr);
    EXPECT_EQ(_doc->getObject("GroupResultSketch"), nullptr);
    EXPECT_EQ(_doc->getObject("GroupResultPad"), nullptr);
    EXPECT_EQ(_doc->getObject("GroupBool"), nullptr);
    EXPECT_NE(_doc->getObject("GroupTool"), nullptr);
    EXPECT_NE(_doc->getObject("GroupToolSketch"), nullptr);
    EXPECT_NE(_doc->getObject("GroupToolPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyInsidePartPreservesExternalTools)
{
    auto part = _doc->addObject<App::Part>("HoldingPart");
    auto result = addPaddedBody(_doc, "PartResult", 10.0, 10.0);
    part->addObject(result);
    auto tool = addPaddedBody(_doc, "PartTool", 10.0, 20.0);
    auto boolOp = addBoolean(_doc, result, "PartBool", {tool});
    _doc->recompute();

    auto partChildren = part->getAllChildren();
    EXPECT_TRUE(containsObject(partChildren, "PartResult"));
    EXPECT_FALSE(containsObject(partChildren, "PartTool"));
    EXPECT_FALSE(containsObject(partChildren, "PartToolSketch"));
    EXPECT_FALSE(containsObject(partChildren, "PartToolPad"));

    removeBodyFromDocument(result);

    EXPECT_NE(_doc->getObject("HoldingPart"), nullptr);
    EXPECT_EQ(_doc->getObject("PartResult"), nullptr);
    EXPECT_EQ(_doc->getObject("PartBool"), nullptr);
    EXPECT_NE(_doc->getObject("PartTool"), nullptr);
    EXPECT_NE(_doc->getObject("PartToolSketch"), nullptr);
    EXPECT_NE(_doc->getObject("PartToolPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemovePartContentsWithBooleanPreservesExternalTools)
{
    auto part = _doc->addObject<App::Part>("RecursivePart");
    auto result = addPaddedBody(_doc, "RecursiveResult", 10.0, 10.0);
    part->addObject(result);
    auto tool = addPaddedBody(_doc, "RecursiveTool", 10.0, 20.0);
    addBoolean(_doc, result, "RecursiveBool", {tool});
    _doc->recompute();

    part->removeObjectsFromDocument();
    _doc->removeObject("RecursivePart");

    EXPECT_EQ(_doc->getObject("RecursivePart"), nullptr);
    EXPECT_EQ(_doc->getObject("RecursiveResult"), nullptr);
    EXPECT_EQ(_doc->getObject("RecursiveResultSketch"), nullptr);
    EXPECT_EQ(_doc->getObject("RecursiveResultPad"), nullptr);
    EXPECT_EQ(_doc->getObject("RecursiveBool"), nullptr);
    EXPECT_NE(_doc->getObject("RecursiveTool"), nullptr);
    EXPECT_NE(_doc->getObject("RecursiveToolSketch"), nullptr);
    EXPECT_NE(_doc->getObject("RecursiveToolPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemovePartContentsWithOwnedBooleanTools)
{
    auto part = _doc->addObject<App::Part>("OwnedPart");
    auto result = addPaddedBody(_doc, "OwnedResult", 10.0, 10.0);
    part->addObject(result);
    auto tool = addPaddedBody(_doc, "OwnedTool", 10.0, 20.0);
    part->addObject(tool);
    addBoolean(_doc, result, "OwnedBool", {tool});
    _doc->recompute();

    part->removeObjectsFromDocument();
    _doc->removeObject("OwnedPart");

    EXPECT_EQ(_doc->getObject("OwnedPart"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedResult"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedResultSketch"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedResultPad"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedBool"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedTool"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedToolSketch"), nullptr);
    EXPECT_EQ(_doc->getObject("OwnedToolPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyWithSharedToolBetweenBooleans)
{
    auto tool = addPaddedBody(_doc, "SharedTool", 10.0, 20.0);
    auto resultA = addPaddedBody(_doc, "SharedResultA", 10.0, 10.0);
    auto boolA = addBoolean(_doc, resultA, "SharedBoolA", {tool});
    auto resultB = addPaddedBody(_doc, "SharedResultB", 20.0, 10.0);
    auto boolB = addBoolean(_doc, resultB, "SharedBoolB", {tool});
    _doc->recompute();

    removeBodyFromDocument(resultA);

    EXPECT_EQ(_doc->getObject("SharedResultA"), nullptr);
    EXPECT_EQ(_doc->getObject("SharedBoolA"), nullptr);
    EXPECT_NE(_doc->getObject("SharedResultB"), nullptr);
    auto* survivingBoolB = _doc->getObject("SharedBoolB");
    ASSERT_NE(survivingBoolB, nullptr);
    ASSERT_TRUE(survivingBoolB->isDerivedFrom<PartDesign::Boolean>());
    const auto& survivingTools
        = static_cast<PartDesign::Boolean*>(survivingBoolB)->Group.getValues();
    ASSERT_EQ(survivingTools.size(), 1u);
    EXPECT_EQ(survivingTools.front(), _doc->getObject("SharedTool"));

    bool hasError = false;
    _doc->recompute({}, false, &hasError);
    EXPECT_FALSE(hasError);
    auto* survivingToolPad = _doc->getObject("SharedToolPad");
    ASSERT_NE(survivingToolPad, nullptr);
    ASSERT_TRUE(survivingToolPad->isDerivedFrom<PartDesign::Pad>());
    EXPECT_FALSE(static_cast<PartDesign::Pad*>(survivingToolPad)->Shape.getShape().isNull());

    removeBodyFromDocument(resultB);

    EXPECT_EQ(_doc->getObject("SharedResultB"), nullptr);
    EXPECT_EQ(_doc->getObject("SharedBoolB"), nullptr);
    EXPECT_NE(_doc->getObject("SharedTool"), nullptr);
    EXPECT_NE(_doc->getObject("SharedToolSketch"), nullptr);
    EXPECT_NE(_doc->getObject("SharedToolPad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testRemoveBodyAndToolInSameTransaction)
{
    auto result = addPaddedBody(_doc, "CombinedResult", 10.0, 10.0);
    auto tool1 = addPaddedBody(_doc, "CombinedTool1", 10.0, 20.0);
    auto tool2 = addPaddedBody(_doc, "CombinedTool2", 20.0, 10.0);
    addBoolean(_doc, result, "CombinedBool", {tool1, tool2});
    _doc->recompute();

    _doc->openTransaction("Delete result and one tool");
    removeBodyFromDocument(result);
    removeBodyFromDocument(tool1);
    _doc->commitTransaction();

    EXPECT_EQ(_doc->getObject("CombinedResult"), nullptr);
    EXPECT_EQ(_doc->getObject("CombinedBool"), nullptr);
    EXPECT_EQ(_doc->getObject("CombinedTool1"), nullptr);
    EXPECT_EQ(_doc->getObject("CombinedTool1Sketch"), nullptr);
    EXPECT_EQ(_doc->getObject("CombinedTool1Pad"), nullptr);
    EXPECT_NE(_doc->getObject("CombinedTool2"), nullptr);
    EXPECT_NE(_doc->getObject("CombinedTool2Sketch"), nullptr);
    EXPECT_NE(_doc->getObject("CombinedTool2Pad"), nullptr);
}

TEST_F(GeoFeatureGroupTest, testIsLinkValidCrossFailure)
{
    auto body1 = _doc->addObject<PartDesign::Body>("Body1");
    auto body2 = _doc->addObject<PartDesign::Body>("Body2");

    auto feature = _doc->addObject<PartDesign::Feature>("Feature");
    body2->addObject(feature);

    App::PropertyLink linkProp;
    linkProp.setContainer(body1);
    linkProp.setValue(feature);

    bool valid = App::GeoFeatureGroupExtension::isLinkValid(&linkProp);
    EXPECT_FALSE(valid);
}

// NOLINTEND(readability-magic-numbers,cppcoreguidelines-avoid-magic-numbers)
