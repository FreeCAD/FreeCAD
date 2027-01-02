// SPDX-License-Identifier: LGPL-2.1-or-later

#include <FCConfig.h>
#include <Python.h>
#include <emscripten/bind.h>
#include <nlohmann/json.hpp>
#include <BRepGProp.hxx>
#include <GProp_GProps.hxx>
#include <OSD_ThreadPool.hxx>

#include <App/Application.h>
#include <App/CommandLine.h>
#include <App/Document.h>
#include <App/ProcessArguments.h>
#include <Base/Interpreter.h>
#include <Mod/Part/App/FeaturePartBox.h>
#include <Mod/PartDesign/App/Body.h>
#include <Mod/PartDesign/App/FeatureFillet.h>

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" PyObject* PyInit_Materials();
extern "C" PyObject* PyInit_Part();
extern "C" PyObject* PyInit_Sketcher();
extern "C" PyObject* PyInit__PartDesign();

namespace
{
using Json = nlohmann::json;
constexpr const char* documentName = "WebDemo";

App::Document& document()
{
    return *App::GetApplication().getDocument(documentName);
}

void reset()
{
    if (App::GetApplication().getDocument(documentName)) {
        App::GetApplication().closeDocument(documentName);
    }
    App::GetApplication().newDocument(documentName);
}

Json displayState()
{
    auto& doc = document();
    auto* feature = dynamic_cast<Part::Feature*>(doc.getObject("Fillet"));
    if (!feature) {
        feature = dynamic_cast<Part::Feature*>(doc.getObject("Cube"));
    }
    Json state = {{"ok", true}, {"hasCube", feature != nullptr}, {"filleted", doc.getObject("Fillet") != nullptr},
                  {"positions", Json::array()}, {"edges", Json::array()}, {"triangles", 0}, {"volume", 0}};
    if (!feature) {
        return state;
    }
    const auto& shape = feature->Shape.getShape();
    if (feature->isError() || shape.isNull() || !shape.isValid()) {
        throw std::runtime_error("Recompute did not produce a valid shape");
    }
    std::vector<Base::Vector3d> vertices;
    std::vector<Data::ComplexGeoData::Facet> facets;
    shape.getFaces(vertices, facets, 0.1);
    for (const auto& facet : facets) {
        for (auto index : {facet.I1, facet.I2, facet.I3}) {
            const auto& point = vertices.at(index);
            for (double coordinate : {point.x, point.y, point.z}) {
                state["positions"].push_back(coordinate);
            }
        }
    }
    std::vector<Data::ComplexGeoData::Line> lines;
    vertices.clear();
    shape.getLines(vertices, lines, 0.1);
    for (const auto& line : lines) {
        for (auto index : {line.I1, line.I2}) {
            const auto& point = vertices.at(index);
            for (double coordinate : {point.x, point.y, point.z}) {
                state["edges"].push_back(coordinate);
            }
        }
    }
    GProp_GProps properties;
    BRepGProp::VolumeProperties(shape.getShape(), properties);
    state["volume"] = properties.Mass();
    state["triangles"] = facets.size();
    return state;
}

void addCube()
{
    auto& doc = document();
    if (doc.getObject("Cube")) {
        return;
    }
    auto* cube = doc.addObject<Part::Box>("Cube");
    cube->Length.setValue(20);
    cube->Width.setValue(20);
    cube->Height.setValue(20);
}

void fillet(double radius)
{
    auto& doc = document();
    auto* cube = dynamic_cast<Part::Box*>(doc.getObject("Cube"));
    if (!cube) {
        return;
    }
    auto* feature = dynamic_cast<PartDesign::Fillet*>(doc.getObject("Fillet"));
    if (!feature) {
        auto* body = doc.addObject<PartDesign::Body>("Body");
        body->BaseFeature.setValue(cube);
        auto* base = body->Tip.getValue();
        feature = doc.addObject<PartDesign::Fillet>("Fillet");
        body->addObject(feature);
        feature->Base.setValue(base, std::vector<std::string>{"Edge1"});
        feature->UseAllEdges.setValue(true);
    }
    feature->Radius.setValue(radius);
}

std::string command(const std::string& action, double radius)
{
    Base::PyGILStateLocker lock;
    if (action == "reset") {
        reset();
    }
    else if (action == "cube") {
        addCube();
    }
    else if (action == "fillet") {
        fillet(radius);
    }
    else if (action != "state") {
        throw std::runtime_error("Unknown demo operation");
    }
    bool failed = false;
    document().recompute({}, false, &failed);
    if (failed) {
        throw std::runtime_error("FreeCAD could not recompute the operation");
    }
    return displayState().dump();
}
}  // namespace

EMSCRIPTEN_BINDINGS(freecad_demo)
{
    emscripten::function("command", &command);
}

int main()
{
    OSD_ThreadPool::DefaultPool(4);

    // Initialize workbenches
    for (const auto& [name, initialize] : std::vector<std::pair<const char*, PyObject* (*)()>>{
             {"Materials", PyInit_Materials}, {"Part", PyInit_Part},
             {"Sketcher", PyInit_Sketcher}, {"_PartDesign", PyInit__PartDesign}}) {
        if (PyImport_AppendInittab(name, initialize) != 0) {
            throw std::runtime_error("Could not register a builtin workbench");
        }
    }
    
    // Init app config
    auto& config = App::Application::Config();
    config["ExeName"] = "FreeCAD";
    config["ExeVendor"] = "FreeCAD";
    config["AppDataSkipVendor"] = "true";
    config["RunMode"] = "Exit";
    config["LoggingConsole"] = "1";
    App::ProcessArguments arguments(std::vector<std::string>{"/freecad/bin/FreeCADWebDemo"});
    App::StartupOptions options;
    options.pythonPaths = std::vector<std::string>{"/freecad/Ext", "/freecad/Mod"};
    App::Application::init(options, arguments);
    Base::Interpreter().runString("import Materials, Part, Sketcher, _PartDesign");
    Base::PyGILStateLocker lock;
    reset();
    
    return 0;
}
