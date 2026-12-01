// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2013 Jan Rheinländer                                    *
 *                                   <jrheinlaender@users.sourceforge.net> *
 *   Copyright (c) 2025 Kacper Donat <kacper@kadet.net>                    *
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

#include <QMenu>

#include <algorithm>
#include <set>

#include "ViewProviderBoolean.h"
#include "ViewProviderBody.h"

#include "StyleParameters.h"
#include "TaskBooleanParameters.h"

#include <Base/ServiceProvider.h>
#include <Mod/PartDesign/App/FeatureBoolean.h>
#include <App/GeoFeatureGroupExtension.h>
#include <App/GroupExtension.h>
#include <Gui/Application.h>
#include <Gui/Document.h>
#include <Gui/MDIView.h>
#include <Gui/Utilities.h>
#include <Gui/ViewProviderDocumentObject.h>


using namespace PartDesignGui;

PROPERTY_SOURCE(PartDesignGui::ViewProviderBoolean, PartDesignGui::ViewProvider)

const char* PartDesignGui::ViewProviderBoolean::DisplayEnum[] = {"Result", "Tools", nullptr};

static Part::TopoShape getBooleanPreviewShape(
    const PartDesign::Boolean* boolean,
    const App::DocumentObject* object
)
{
    if (!boolean || !object) {
        return {};
    }

    if (boolean->UseLegacyBodyPlacement.getValue()) {
        return Part::Feature::getTopoShape(
            object,
            Part::ShapeOption::ResolveLink | Part::ShapeOption::Transform
        );
    }

    return boolean->getTopoShapeInLocalCoordinates(object);
}

static bool referencesObject(
    const App::DocumentObject* object,
    const App::DocumentObject* target,
    std::set<const App::DocumentObject*>& visited
)
{
    if (!object || !target || !visited.insert(object).second) {
        return false;
    }
    if (object == target) {
        return true;
    }

    auto* group = object->getExtensionByType<App::GroupExtension>(/*no_except=*/true);
    if (!group) {
        return false;
    }

    return std::ranges::any_of(group->Group.getValues(), [target, &visited](const auto* child) {
        return referencesObject(child, target, visited);
    });
}

static bool referencesObject(const App::DocumentObject* object, const App::DocumentObject* target)
{
    std::set<const App::DocumentObject*> visited;
    return referencesObject(object, target, visited);
}


ViewProviderBoolean::ViewProviderBoolean()
    : pcToolsDisplay(new SoGroup)
    , pcToolsPreview(new SoGroup)
    , pcBasePreviewToggle(new SoToggleSwitch)
{
    sPixmap = "PartDesign_Boolean.svg";

    addDisplayMaskMode(pcToolsDisplay, "BooleanTools");

    ADD_PROPERTY(Display, ((long)0));
    Display.setEnums(DisplayEnum);
}

ViewProviderBoolean::~ViewProviderBoolean() = default;

void ViewProviderBoolean::attach(App::DocumentObject* pcObject)
{
    ViewProvider::attach(pcObject);
    _bodyActivationConn = getDocument()->signalActivatedViewProvider.connect(
        [this](const Gui::ViewProviderDocumentObject* vp, const char* name) {
            onBodyActivated(vp, name);
        }
    );
}

const char* ViewProviderBoolean::getConfiguredDisplayMode()
{
    if (Display.getValue() != 0) {
        return "BooleanTools";
    }

    if (auto bodyViewProvider = getBodyViewProvider()) {
        return bodyViewProvider->DisplayMode.getValueAsString();
    }

    return getDefaultDisplayMode();
}

static void setTemporaryVisible(Gui::ViewProvider* vp, bool visible)
{
    // This is scene-graph-only visibility and must not mutate App Visibility.
    if (visible) {
        vp->Gui::ViewProvider::show();
    }
    else {
        vp->Gui::ViewProvider::hide();
    }
}

void ViewProviderBoolean::exposeViewProvider(App::DocumentObject* object)
{
    if (auto* vp = Gui::Application::Instance->getViewProvider(object)) {
        const int mode = vp->getActualMode();
        const bool wasVisible = vp->Gui::ViewProvider::isShow();
        vp->setDisplayMaskMode("Group");
        if (!wasVisible || mode != vp->getActualMode()) {
            _exposedProviders.push_back(
                {App::DocumentObjectWeakPtrT(object), mode, wasVisible, object->Visibility.getValue()}
            );
            setTemporaryVisible(vp, true);
        }
    }
}

void ViewProviderBoolean::restoreActiveBodyExposure()
{
    for (auto it = _exposedProviders.rbegin(); it != _exposedProviders.rend(); ++it) {
        if (auto* object = it->object.get<App::DocumentObject>()) {
            if (auto* vp = Gui::Application::Instance->getViewProvider(object)) {
                vp->setDefaultMode(it->mode);
                const bool visible = object->Visibility.getValue();
                setTemporaryVisible(vp, visible == it->visibilityProperty ? it->wasVisible : visible);
            }
        }
    }
    _exposedProviders.clear();
    _activeBody.reset();
    _activeMember.reset();
}

void ViewProviderBoolean::syncActiveBodyVisibility()
{
    auto* activeView = getDocument()->getActiveView();
    auto* activeBody = activeView ? activeView->getActiveObject<App::DocumentObject*>(PDBODYKEY)
                                  : nullptr;
    auto* activeBodyVP = activeBody
        ? Gui::Application::Instance->getViewProvider<Gui::ViewProviderDocumentObject>(activeBody)
        : nullptr;
    onBodyActivated(activeBodyVP, PDBODYKEY);
}

void ViewProviderBoolean::onBodyActivated(const Gui::ViewProviderDocumentObject* vp, const char* name)
{
    if (strcmp(name, PDBODYKEY) != 0) {
        return;
    }

    auto* feature = getObject<PartDesign::Boolean>();
    if (!feature) {
        return;
    }

    App::DocumentObject* activatedBody = vp ? vp->getObject() : nullptr;
    App::DocumentObject* matchingMember = nullptr;
    if (activatedBody) {
        for (auto* member : feature->Group.getValues()) {
            if (referencesObject(member, activatedBody)) {
                matchingMember = member;
                break;
            }
        }
    }

    if (activatedBody == _activeBody.get<App::DocumentObject>()
        && matchingMember == _activeMember.get<App::DocumentObject>()) {
        return;
    }

    restoreActiveBodyExposure();
    if (!matchingMember) {
        return;
    }

    _activeBody = activatedBody;
    _activeMember = matchingMember;
    std::set<App::DocumentObject*> groups;
    for (auto* group = App::GeoFeatureGroupExtension::getGroupOfObject(activatedBody);
         group && groups.insert(group).second;
         group = App::GeoFeatureGroupExtension::getGroupOfObject(group)) {
        exposeViewProvider(group);
    }

    if (!groups.contains(matchingMember)) {
        exposeViewProvider(matchingMember);
    }
}

void ViewProviderBoolean::setupContextMenu(QMenu* menu, QObject* receiver, const char* member)
{
    addDefaultAction(menu, QObject::tr("Edit Boolean"));

    ViewProvider::setupContextMenu(menu, receiver, member);
}

bool ViewProviderBoolean::onDelete(const std::vector<std::string>& s)
{
    auto* feature = getObject<PartDesign::Boolean>();

    restoreActiveBodyExposure();

    // if abort command deleted the object the bodies are visible again
    for (auto* tool : feature->Group.getValues()) {
        Gui::Application::Instance->showViewProvider(tool);
    }

    return ViewProvider::onDelete(s);
}

void ViewProviderBoolean::beforeDelete()
{
    restoreActiveBodyExposure();
    ViewProvider::beforeDelete();
}

const char* ViewProviderBoolean::getDefaultDisplayMode() const
{
    return "Flat Lines";
}

void ViewProviderBoolean::onChanged(const App::Property* prop)
{

    ViewProvider::onChanged(prop);

    if (prop == &Display) {
        updateToolsDisplay();
        setDisplayMode(getConfiguredDisplayMode());
    }

    if (prop == &Visibility) {
        updateBasePreviewVisibility();
    }
}

void ViewProviderBoolean::updateData(const App::Property* prop)
{
    auto feature = getObject<PartDesign::Boolean>();

    if (prop == &feature->Type) {
        const auto* styleParameterManager
            = Base::provideService<Gui::StyleParameters::ParameterManager>();
        const auto type = feature->Type.getValueAsString();

        const std::map<std::string_view, Gui::StyleParameters::ParameterDefinition<Base::Color>> lookup {
            {"Cut", StyleParameters::PreviewSubtractiveColor},
            {"Common", StyleParameters::PreviewCommonColor},
            {"Fuse", StyleParameters::PreviewAdditiveColor},
        };

        if (lookup.contains(type)) {
            PreviewColor.setValue(styleParameterManager->resolve(lookup.at(type)));
        }

        updateBasePreviewVisibility();
    }

    ViewProvider::updateData(prop);
    updateToolsDisplay();

    if (prop == &feature->Group) {
        syncActiveBodyVisibility();
    }
}

void ViewProviderBoolean::attachPreview()
{
    ViewProvider::attachPreview();

    pcPreviewRoot->addChild(this->pcToolsPreview);
    pcPreviewRoot->addChild(this->pcBasePreviewToggle);
}

void ViewProviderBoolean::updatePreview()
{
    const auto* styleParameterManager = Base::provideService<Gui::StyleParameters::ParameterManager>();

    const double toolOpacity = styleParameterManager->resolve(StyleParameters::PreviewToolOpacity).value;
    const double toolTransparency = 1.0 - toolOpacity;

    auto boolean = getObject<PartDesign::Boolean>();

    if (!boolean) {
        return;
    }

    const auto addToolPreview = [this, toolTransparency, boolean](App::DocumentObject* tool) {
        const auto feature = freecad_cast<Part::Feature*>(tool);

        if (!feature) {
            return;
        }

        Part::TopoShape toolShape = getBooleanPreviewShape(boolean, feature);
        if (toolShape.isNull()) {
            return;
        }

        auto pcToolPreview = new PartGui::SoPreviewShape;
        updatePreviewShape(toolShape, pcToolPreview);

        pcToolPreview->transparency.setValue(static_cast<float>(toolTransparency));
        pcToolPreview->color.connectFrom(&pcPreviewShape->color);
        pcToolPreview->lineWidth.connectFrom(&pcPreviewShape->lineWidth);

        pcToolsPreview->addChild(pcToolPreview);
    };

    const auto addBaseShapePreview = [this, toolTransparency, boolean]() {
        auto baseFeature = dynamic_cast<PartDesign::Feature*>(boolean->BaseFeature.getValue());
        if (!baseFeature) {
            return;
        }

        auto baseFeatureViewProvider = freecad_cast<ViewProvider*>(
            Gui::Application::Instance->getViewProvider(baseFeature)
        );
        if (!baseFeatureViewProvider) {
            return;
        }

        Part::TopoShape baseShape = getBooleanPreviewShape(boolean, baseFeature);
        if (baseShape.isNull()) {
            return;
        }

        auto pcBaseShapePreview = new PartGui::SoPreviewShape;
        updatePreviewShape(baseShape, pcBaseShapePreview);

        pcBaseShapePreview->transparency.setValue(static_cast<float>(toolTransparency));
        pcBaseShapePreview->color.setValue(
            baseFeatureViewProvider->ShapeAppearance.getDiffuseColor().asValue<SbColor>()
        );
        pcBaseShapePreview->lineWidth.connectFrom(&pcPreviewShape->lineWidth);

        pcBasePreviewToggle->addChild(pcBaseShapePreview);
    };

    try {
        const auto& tools = boolean->Group.getValues();

        if (tools.empty()) {
            return;
        }

        Gui::coinRemoveAllChildren(pcToolsPreview);
        Gui::coinRemoveAllChildren(pcBasePreviewToggle);

        addBaseShapePreview();
        std::ranges::for_each(tools, addToolPreview);
    }
    catch (const Base::Exception& e) {
        e.reportException();
    }

    ViewProvider::updatePreview();
}

void ViewProviderBoolean::updateToolsDisplay()
{
    auto boolean = getObject<PartDesign::Boolean>();
    if (!boolean) {
        return;
    }

    Gui::coinRemoveAllChildren(pcToolsDisplay);

    const auto addTool = [this, boolean](App::DocumentObject* tool) {
        auto* feature = freecad_cast<Part::Feature*>(tool);
        if (!feature) {
            return;
        }

        auto shape = getBooleanPreviewShape(boolean, feature);
        if (shape.isNull()) {
            return;
        }

        auto* preview = new PartGui::SoPreviewShape;
        updatePreviewShape(shape, preview);
        preview->color.connectFrom(&pcPreviewShape->color);
        preview->lineWidth.connectFrom(&pcPreviewShape->lineWidth);
        preview->transparency.setValue(0.0F);
        pcToolsDisplay->addChild(preview);
    };

    std::ranges::for_each(boolean->Group.getValues(), addTool);
}

TaskDlgFeatureParameters* ViewProviderBoolean::getEditDialog()
{
    return new TaskDlgBooleanParameters(this);
}

void ViewProviderBoolean::updateBasePreviewVisibility()
{
    auto feature = getObject<PartDesign::Boolean>();

    // enable base preview for Common operation only and when the final result is shown
    pcBasePreviewToggle->on = strcmp(feature->Type.getValueAsString(), "Common") == 0
        && Visibility.getValue();
}
