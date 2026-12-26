// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2011 Juergen Riegel <FreeCAD@juergen-riegel.net>        *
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

#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>

#include <App/DocumentObject.h>
#include <App/Property.h>
#include <Base/Converter.h>
#include <Base/Placement.h>
#include <Base/Tools.h>
#include <Mod/Part/App/Tools.h>
#include <Mod/PartDesign/App/FeatureHole.h>

#include "TaskHoleParameters.h"
#include "ViewProviderHole.h"

using namespace PartDesignGui;

PROPERTY_SOURCE(PartDesignGui::ViewProviderHole, PartDesignGui::ViewProvider)


ViewProviderHole::ViewProviderHole()
{
    sPixmap = "PartDesign_Hole.svg";
}

ViewProviderHole::~ViewProviderHole() = default;

bool ViewProviderHole::onDelete(const std::vector<std::string>& arg)
{
    m_threadExtension.clear();
    return PartDesignGui::ViewProvider::onDelete(arg);
}

std::vector<App::DocumentObject*> ViewProviderHole::claimChildren() const
{
    std::vector<App::DocumentObject*> temp;

    if (App::DocumentObject* profile = getObject<PartDesign::Hole>()->Profile.getValue();
        profile && !profile->isDerivedFrom<PartDesign::Feature>()) {
        temp.push_back(profile);
    }

    return temp;
}

void ViewProviderHole::setupContextMenu(QMenu* menu, QObject* receiver, const char* member)
{
    addDefaultAction(menu, QObject::tr("Edit Hole"));
    PartDesignGui::ViewProvider::setupContextMenu(menu, receiver, member);
}

TaskDlgFeatureParameters* ViewProviderHole::getEditDialog()
{
    return new TaskDlgHoleParameters(this);
}

void ViewProviderHole::updateData(const App::Property* prop)
{
    PartDesignGui::ViewProvider::updateData(prop);

    auto* pcHole = getObject<PartDesign::Hole>();
    if (!pcHole || !prop) {
        return;
    }

    if (prop == &pcHole->Threaded || prop == &pcHole->CosmeticThread || prop == &pcHole->ModelThread) {
        if (pcHole->getParents().empty()) {
            return;
        }
        // CosmeticThread does not trigger a recompute, so refresh all body overlays.
        if (auto* bodyVp = getBodyViewProvider()) {
            bodyVp->refreshOverlays();
        }
        else {
            updateOverlay();
        }
        return;
    }
    if (prop == &pcHole->ThreadDepth || prop == &pcHole->ThreadDepthType) {
        // Move the end-clip plane in place; a full recompute rebuilds the rest.
        if (!pcHole->isRecomputing()) {
            const std::string threadDepthType = pcHole->ThreadDepthType.getValueAsString();
            m_threadExtension.updateClipPlanes(
                pcHole->ThreadDepth.getValue(),
                threadDepthType != "Hole Depth"
            );
        }
        return;
    }
    if (prop == &pcHole->ThreadDirection) {
        m_threadExtension.updateTextureDirection(pcHole->ThreadDirection.getValue() != 0);
        return;
    }
}

std::vector<ThreadedBore> ViewProviderHole::getThreadedBores() const
{
    auto* pcHole = getObject<PartDesign::Hole>();
    if (!pcHole) {
        return {};
    }
    // No cosmetic thread texture applies in these cases.
    if (pcHole->Suppressed.getValue() || !pcHole->Threaded.getValue()
        || !pcHole->CosmeticThread.getValue() || pcHole->ModelThread.getValue()) {
        return {};
    }

    auto holeNormalOpt = getHoleNormal(pcHole);
    if (!holeNormalOpt.has_value()) {
        return {};
    }
    const gp_Dir axis = *holeNormalOpt;

    const std::vector<gp_Pnt> locations = pcHole->getHoleLocations();
    if (locations.empty()) {
        return {};
    }

    // Guard against an invalid thread configuration before reading the pitch.
    const int threadType = pcHole->ThreadType.getValue();
    const int threadSize = pcHole->ThreadSize.getValue();
    if (threadType < 0 || threadSize < 0) {
        return {};
    }
    const double pitch = pcHole->getThreadPitch();
    if (pitch == 0.0) {
        return {};
    }

    const bool tapered = pcHole->Tapered.getValue();
    const double threadDepth = pcHole->ThreadDepth.getValue();
    const std::string threadDepthType = pcHole->ThreadDepthType.getValueAsString();
    const bool clipAtThreadDepth = threadDepthType != "Hole Depth";

    std::vector<ThreadedBore> bores;
    bores.reserve(locations.size());
    for (const auto& location : locations) {
        ThreadedBore bore;
        bore.origin = location;
        bore.axis = axis;
        bore.radius = pcHole->Diameter.getValue() / 2.0;
        bore.pitch = pitch;
        bore.tapered = tapered;
        // Face matching uses the complement of the tapered angle, UV unwrapping half of it.
        bore.faceMatchSemiAngle = tapered ? Base::toRadians(90 - pcHole->TaperedAngle.getValue())
                                          : 0.0;
        bore.uvSemiAngle = tapered ? Base::toRadians(pcHole->TaperedAngle.getValue() * 0.5) : 0.0;
        // ThreadDirection: 0 = Right (flips the texture U axis), 1 = Left.
        bore.leftHanded = pcHole->ThreadDirection.getValue() != 0;
        bore.threadDepth = threadDepth;
        bore.clipAtThreadDepth = clipAtThreadDepth;
        bore.phaseKey = pcHole->getNameInDocument();
        bores.push_back(bore);
    }
    return bores;
}

void ViewProviderHole::updateOverlay()
{
    auto* pcHole = getObject<PartDesign::Hole>();
    if (!pcHole) {
        m_threadExtension.clear();
        return;
    }
    m_threadExtension.update(pcHole, getThreadedBores(), getOverlayMaterial());
}

std::optional<gp_Dir> ViewProviderHole::getHoleNormal(const PartDesign::Hole* pcHole) const
{
    if (!pcHole) {
        return std::nullopt;
    }

    Base::Vector3d normal;
    try {
        normal = pcHole->guessNormalDirection(pcHole->getProfileShape());
    }
    catch (const Base::Exception&) {
        // The profile shape may not be available yet (e.g. mid-restore); skip texturing.
        return std::nullopt;
    }

    // Reject if direction is mathematically zero (invalid for gp_Dir)
    if (normal.IsNull()) {
        return std::nullopt;
    }

    // The hole is drilled along the profile normal, or against it when reversed.
    if (pcHole->Reversed.getValue()) {
        normal *= -1.0;
    }

    return Base::convertTo<gp_Dir>(normal);
}
