// SPDX-License-Identifier: LGPL-2.1-or-later

/******************************************************************************
 *   Copyright (c) 2012 Jan Rheinländer <jrheinlaender@users.sourceforge.net> *
 *                                                                            *
 *   This file is part of the FreeCAD CAx development system.                 *
 *                                                                            *
 *   This library is free software; you can redistribute it and/or            *
 *   modify it under the terms of the GNU Library General Public              *
 *   License as published by the Free Software Foundation; either             *
 *   version 2 of the License, or (at your option) any later version.         *
 *                                                                            *
 *   This library  is distributed in the hope that it will be useful,         *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            *
 *   GNU Library General Public License for more details.                     *
 *                                                                            *
 *   You should have received a copy of the GNU Library General Public        *
 *   License along with this library; see the file COPYING.LIB. If not,       *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,            *
 *   Suite 330, Boston, MA  02111-1307, USA                                   *
 *                                                                            *
 ******************************************************************************/


#include <format>
#include <Bnd_Box.hxx>
#include <BRep_Tool.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <TopExp_Explorer.hxx>
#include <TopoDS.hxx>
#include <QMenu>


#include <App/Document.h>
#include <Base/Console.h>
#include <Base/Tools.h>
#include <Gui/Application.h>
#include <Gui/View3DInventor.h>
#include <Gui/View3DInventorViewer.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/Part/App/Tools.h>
#include <Mod/PartDesign/App/FeatureMultiTransform.h>
#include <Mod/PartDesign/App/FeatureTransformed.h>

#include "ViewProviderTransformed.h"
#include "TaskTransformedParameters.h"

#include <BRep_Builder.hxx>
#include <Inventor/nodes/SoTransform.h>

using namespace PartDesignGui;

PROPERTY_SOURCE(PartDesignGui::ViewProviderTransformed, PartDesignGui::ViewProvider)

const std::string& ViewProviderTransformed::featureName() const
{
    static const std::string name = "undefined";
    return name;
}

std::string ViewProviderTransformed::featureIcon() const
{
    return std::format("PartDesign_{}", featureName());
}

void ViewProviderTransformed::setupContextMenu(QMenu* menu, QObject* receiver, const char* member)
{
    QString text = QString::fromStdString(getObject()->Label.getStrValue());
    addDefaultAction(menu, QObject::tr("Edit %1").arg(text));

    ViewProvider::setupContextMenu(menu, receiver, member);
}

Gui::ViewProvider* ViewProviderTransformed::startEditing(int ModNum)
{
    auto* pcTransformed = getObject<PartDesign::Transformed>();

    if (!pcTransformed->Originals.getSize()) {
        for (auto obj : pcTransformed->getInList()) {
            if (!obj->isDerivedFrom<PartDesign::MultiTransform>()) {
                continue;
            }

            if (auto vp = Gui::Application::Instance->getViewProvider(obj)) {
                return vp->startEditing(ModNum);
            }

            return nullptr;
        }
    }

    return ViewProvider::startEditing(ModNum);
}

bool ViewProviderTransformed::setEdit(int ModNum)
{
    recomputeFeature(false);

    return ViewProvider::setEdit(ModNum);
}

void ViewProviderTransformed::attachPreview()
{}

void ViewProviderTransformed::updatePreview()
{
    if (pcObject->getDocument()->testStatus(App::Document::Restoring)) {
        return;
    }

    try {
        if (auto feature = getObject<PartDesign::Transformed>()) {
            auto originals = feature->getOriginals();
            auto transforms = feature->getTransformations(originals);

            if (transforms.empty()) {
                return;
            }

            Gui::coinRemoveAllChildren(pcPreviewRoot);

            int index = 0;
            for (const auto& transform : transforms) {
                if (feature->isTransformationSuppressed(index)) {
                    ++index;
                    continue;
                }

                Base::Matrix4D transformMatrix;
                Part::TopoShape::convertToMatrix(transform, transformMatrix);

                auto sep = new SoSeparator;

                auto transformNode = new SoTransform;
                transformNode->setMatrix(convert(transformMatrix));

                sep->addChild(transformNode);
                sep->addChild(pcPreviewShape);

                pcPreviewRoot->addChild(sep);
                ++index;
            }
        }
    }
    catch (const Base::ValueError&) {
        // no-op - ignore misconfigured objects
    }
    catch (const Base::Exception& e) {
        e.reportException();
    }

    ViewProvider::updatePreview();
}

void ViewProviderTransformed::updateOverlay()
{
    auto* pcTransformed = getObject<PartDesign::Transformed>();
    // Children must not texture anything themselves; the MultiTransform textures the
    // combined copies instead.
    if (!pcTransformed || pcTransformed->isMultiTransformChild()) {
        m_threadExtension.clear();
        return;
    }

    std::vector<ThreadedBore> bores;
    try {
        bores = collectTransformedBores(pcTransformed);
    }
    catch (const Base::Exception&) {
        bores.clear();
    }

    m_threadExtension.update(pcTransformed, bores, getOverlayMaterial());
}

bool ViewProviderTransformed::onDelete(const std::vector<std::string>& subNames)
{
    // Release the thread overlay while this view provider (and its feature) is still
    // alive, so the copies' texture disappears promptly rather than lingering until the
    // view provider is finally destroyed (e.g. across an undo transaction).
    m_threadExtension.clear();
    return PartDesignGui::ViewProvider::onDelete(subNames);
}

std::vector<ThreadedBore> ViewProviderTransformed::collectTransformedBores(
    PartDesign::Transformed* pcTransformed
)
{
    std::vector<ThreadedBore> result;

    const std::vector<App::DocumentObject*> originals = pcTransformed->getOriginals();
    if (originals.empty()) {
        return result;
    }

    // Collect each original's bores first. If none of the originals reports threaded
    // bores, skip the transformation computation entirely; refreshOverlays runs on every
    // recompute and most bodies have patterns without threaded holes.
    std::vector<std::vector<ThreadedBore>> originalBores(originals.size());
    bool anyBores = false;
    for (size_t o = 0; o < originals.size(); ++o) {
        // Query through the neutral base-class hook, independent of the feature type.
        auto* vp = dynamic_cast<PartDesignGui::ViewProvider*>(
            Gui::Application::Instance->getViewProvider(originals[o])
        );
        if (!vp) {
            continue;
        }
        originalBores[o] = vp->getThreadedBores();
        anyBores = anyBores || !originalBores[o].empty();
    }
    if (!anyBores) {
        return result;
    }

    std::vector<gp_Trsf> transformations;
    try {
        const std::list<gp_Trsf> tList = pcTransformed->getTransformations(originals);
        transformations.assign(tList.begin(), tList.end());
    }
    catch (const Base::Exception&) {
        // Misconfigured transformation; there is nothing to texture.
        return result;
    }
    if (transformations.empty()) {
        return result;
    }

    // Skip the original feature.
    const int originalIndex = pcTransformed->getOriginalTransformationIndex();

    // The support shape's location, used to bring each original into the pattern's frame
    // exactly as execute() does. Defaults to identity when there is no support.
    gp_Trsf trsfInv;
    try {
        if (Part::Feature* supportFeature = pcTransformed->getBaseObject()) {
            trsfInv = supportFeature->Shape.getValue().Location().Transformation().Inverted();
        }
    }
    catch (const Base::Exception&) {
        // leave identity
    }

    for (size_t o = 0; o < originals.size(); ++o) {
        if (originalBores[o].empty()) {
            continue;
        }

        // Bring the original's bores into the pattern's frame, as execute() does.
        gp_Trsf holeLocation;
        if (auto* partFeature = dynamic_cast<Part::Feature*>(originals[o])) {
            holeLocation = partFeature->getLocation().Transformation();
        }
        const gp_Trsf trsf = trsfInv.Multiplied(holeLocation);

        for (size_t i = 0; i < transformations.size(); ++i) {
            const int index = static_cast<int>(i);
            if (index == originalIndex || pcTransformed->isTransformationSuppressed(index)) {
                continue;
            }
            // total = T_i * trsf, as execute() applies them.
            const gp_Trsf total = transformations[i].Multiplied(trsf);
            for (auto& bore : originalBores[o]) {
                ThreadedBore copy = bore;
                copy.origin = bore.origin.Transformed(total);
                copy.axis = bore.axis.Transformed(total);
                result.push_back(std::move(copy));
            }
        }
    }

    return result;
}

void ViewProviderTransformed::handleTransformedResult(PartDesign::Transformed* pcTransformed)
{
    unsigned rejected = 0;

    TopoDS_Shape cShape = pcTransformed->rejected;
    TopExp_Explorer xp;
    xp.Init(cShape, TopAbs_SOLID);
    for (; xp.More(); xp.Next()) {
        rejected++;
    }

    if (rejected > 0) {
        if (rejected == 1) {
            Base::Console().translatedUserWarning(
                "ViewProviderTransformed",
                "One transformed shape does not intersect the support"
            );
        }
        else {
            Base::Console().translatedUserWarning(
                "ViewProviderTransformed",
                "{} transformed shapes do not intersect the support",
                rejected
            );
        }
    }

    auto error = pcTransformed->getDocument()->getErrorDescription(pcTransformed);
    if (error) {
        Base::Console().translatedUserError("ViewProviderTransformed", "{}", error);
    }
}

void ViewProviderTransformed::recomputeFeature(bool recompute)
{
    auto* pcTransformed = getObject<PartDesign::Transformed>();

    if (recompute || pcTransformed->isError() || pcTransformed->mustExecute()) {
        pcTransformed->recomputeFeature(true);
    }

    updatePreview();

    handleTransformedResult(pcTransformed);
}


Gui::View3DInventorViewer* ViewProviderTransformed::getViewer()
{
    Gui::MDIView* view = getActiveView();
    if (!view) {
        return nullptr;
    }

    return dynamic_cast<Gui::View3DInventor*>(view)->getViewer();
}
