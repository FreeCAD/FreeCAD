// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 FreeCAD Project Association
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#pragma once

#include <list>
#include <sstream>
#include <utility>
#include <vector>

#include <Base/BoundBox.h>
#include <Base/Console.h>
#include <Gui/Command.h>
#include <Gui/CommandT.h>

#include <Mod/Part/App/Geometry.h>
#include <Mod/Sketcher/App/SketchObject.h>

#include "DrawSketchHandler.h"
#include "Utils.h"
#include "ViewProviderSketch.h"

namespace SketcherGui
{

class DrawSketchHandlerPaste: public DrawSketchHandler
{
    Q_DECLARE_TR_FUNCTIONS(SketcherGui::DrawSketchHandlerPaste)

public:
    DrawSketchHandlerPaste(std::vector<int> geometryIds, int transactionId)
        : geometryIds(std::move(geometryIds))
    {
        currentTransactionID = transactionId;
        movedElements.reserve(this->geometryIds.size());
        for (int geoId : this->geometryIds) {
            movedElements.emplace_back(geoId, Sketcher::PointPos::none);
        }
    }

    DrawSketchHandlerPaste(const DrawSketchHandlerPaste&) = delete;
    DrawSketchHandlerPaste(DrawSketchHandlerPaste&&) = delete;
    DrawSketchHandlerPaste& operator=(const DrawSketchHandlerPaste&) = delete;
    DrawSketchHandlerPaste& operator=(DrawSketchHandlerPaste&&) = delete;

    ~DrawSketchHandlerPaste() override = default;

    void mouseMove(SnapManager::SnapHandle snapHandle) override
    {
        if (!isPasteTransactionOpen()) {
            pasteTransactionLost = true;
            quit();
            return;
        }

        Base::Vector2d onSketchPos = snapHandle.compute();
        Base::Vector3d translation(onSketchPos.x - center.x, onSketchPos.y - center.y, 0.0);

        if (getSketchObject()->moveGeometriesTemporary(movedElements, translation, true)
            == GCS::SolveStatus::Success) {
            sketchgui->draw(true, false);
        }
    }

    bool pressButton(Base::Vector2d onSketchPos) override
    {
        if (!isPasteTransactionOpen()) {
            pasteTransactionLost = true;
            quit();
            return false;
        }

        Base::Vector3d translation(onSketchPos.x - center.x, onSketchPos.y - center.y, 0.0);

        std::stringstream command;
        command << "moveGeometries([";
        for (size_t i = 0; i < geometryIds.size(); ++i) {
            if (i > 0) {
                command << ", ";
            }
            command << "(" << geometryIds[i] << ", " << static_cast<int>(Sketcher::PointPos::none)
                    << ")";
        }
        command << "], App.Vector(" << translation.x << ", " << translation.y << ", 0), True)";

        try {
            Gui::cmdAppObjectArgs(sketchgui->getObject(), command.str().c_str());
        }
        catch (const Base::Exception& e) {
            abortCommand();
            Base::Console().developerError("DrawSketchHandlerPaste", "Paste: {}\n", e.what());
            quit();
            return false;
        }

        placed = true;
        commitCommand();
        tryAutoRecomputeIfNotSolve(getSketchObject());
        sketchgui->draw(false, false);
        quit();
        return true;
    }

    bool releaseButton(Base::Vector2d onSketchPos) override
    {
        Q_UNUSED(onSketchPos);
        return true;
    }

    std::list<Gui::InputHint> getToolHints() const override
    {
        using enum Gui::InputHint::UserInput;

        return {
            {tr("%1 place pasted geometry", "Sketcher Paste: hint"), {MouseLeft}},
            {tr("%1 cancel", "Sketcher Paste: hint"), {KeyEscape}},
        };
    }

private:
    void activated() override
    {
        center = getGeometryBoundBoxCenter();
        getSketchObject()->initTemporaryMove(movedElements);
    }

    void deactivated() override
    {
        if (!placed && !pasteTransactionLost) {
            getSketchObject()->solve(true);
            sketchgui->draw(false, false);
        }
    }

    bool isPasteTransactionOpen()
    {
        return getSketchObject()->getDocument()->getBookedTransactionID() == currentTransactionID;
    }

    std::string getToolName() const override
    {
        return "DSH_Paste";
    }

    QString getCrosshairCursorSVGName() const override
    {
        return QStringLiteral("Sketcher_Pointer_Create_Translate");
    }

    Base::Vector2d getGeometryBoundBoxCenter()
    {
        Base::BoundBox3d boundingBox;
        for (int geoId : geometryIds) {
            if (const Part::Geometry* geometry = getSketchObject()->getGeometry(geoId)) {
                boundingBox.Add(geometry->getBoundBox());
            }
        }

        const Base::Vector3d boundBoxCenter = boundingBox.GetCenter();
        return {boundBoxCenter.x, boundBoxCenter.y};
    }

    std::vector<int> geometryIds;
    std::vector<Sketcher::GeoElementId> movedElements;
    Base::Vector2d center;
    bool placed {false};
    bool pasteTransactionLost {false};
};

}  // namespace SketcherGui
