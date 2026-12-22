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

#include <cmath>
#include <list>
#include <set>
#include <sstream>
#include <utility>
#include <vector>

#include <QCursor>
#include <QPoint>
#include <QWidget>

#include <Base/BoundBox.h>
#include <Base/Console.h>
#include <Gui/Application.h>
#include <Gui/Command.h>
#include <Gui/CommandT.h>
#include <Gui/Document.h>
#include <Gui/View3DInventor.h>
#include <Gui/View3DInventorViewer.h>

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

        // The pasted copy is under the pointer, so it must not attract its own snap.
        snapHandle.ignoredGeoIds = &geometryIds;
        Base::Vector2d onSketchPos = snapHandle.compute();
        Base::Vector3d translation(onSketchPos.x - center.x, onSketchPos.y - center.y, 0.0);

        if (getSketchObject()->moveGeometriesTemporary(movedElements, translation, true)
            == GCS::SolveStatus::Success) {
            lastTranslation = translation;
            hasPreview = true;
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

        // Place the copy where it was last shown. The position handed in may come from the
        // preselection of the click, which can differ from the preview.
        Base::Vector3d translation = hasPreview
            ? lastTranslation
            : Base::Vector3d(onSketchPos.x - center.x, onSketchPos.y - center.y, 0.0);

        std::stringstream command;
        command << "moveGeometries([";
        for (size_t i = 0; i < movedElements.size(); ++i) {
            if (i > 0) {
                command << ", ";
            }
            command << "(" << movedElements[i].GeoId << ", "
                    << static_cast<int>(movedElements[i].Pos) << ")";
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
        return {
            {tr("%1 place pasted geometry", "Sketcher Paste: hint"), {{Gui::MouseInput::MouseLeft}}},
            {tr("%1 cancel", "Sketcher Paste: hint"), {{Qt::Key_Escape}}},
        };
    }

private:
    void activated() override
    {
        center = getGeometryBoundBoxCenter();
        collectMovedElements();
        getSketchObject()->initTemporaryMove(movedElements);
        previewAtPointer();
    }

    /// Choose what the solver has to move for each pasted element. Moving a circle or an arc as a
    /// whole holds its centre only weakly, so it can end up away from the rest of the copy. Moving
    /// the centre, and the end points of an arc, places it exactly. A point only moves by its start.
    /// The axis of a parabola follows the parabola; moving it as well can stop the solver early.
    void collectMovedElements()
    {
        std::set<int> parabolaAxes;
        for (const Sketcher::Constraint* constraint : getSketchObject()->Constraints.getValues()) {
            if (constraint->Type == Sketcher::InternalAlignment
                && constraint->AlignmentType == Sketcher::ParabolaFocalAxis) {
                parabolaAxes.insert(constraint->First);
            }
        }

        movedElements.clear();
        for (int geoId : geometryIds) {
            if (parabolaAxes.contains(geoId)) {
                continue;
            }
            const Part::Geometry* geometry = getSketchObject()->getGeometry(geoId);
            if (geometry && Sketcher::isPoint(*geometry)) {
                movedElements.emplace_back(geoId, Sketcher::PointPos::start);
            }
            else if (geometry && Sketcher::isCircle(*geometry)) {
                movedElements.emplace_back(geoId, Sketcher::PointPos::mid);
            }
            else if (
                geometry
                && (Sketcher::isArcOfCircle(*geometry) || Sketcher::isArcOfEllipse(*geometry)
                    || Sketcher::isArcOfHyperbola(*geometry) || Sketcher::isArcOfParabola(*geometry))
            ) {
                movedElements.emplace_back(geoId, Sketcher::PointPos::mid);
                movedElements.emplace_back(geoId, Sketcher::PointPos::start);
                movedElements.emplace_back(geoId, Sketcher::PointPos::end);
            }
            else {
                movedElements.emplace_back(geoId, Sketcher::PointPos::none);
            }
        }
    }

    /// Show the copy at the pointer right away, as if the pointer had just moved. Nothing is
    /// done if the pointer is outside the 3D view; the copy then follows once it enters.
    void previewAtPointer()
    {
        Gui::Document* guiDocument = Gui::Application::Instance->activeDocument();
        auto* view = guiDocument ? qobject_cast<Gui::View3DInventor*>(guiDocument->getActiveView())
                                 : nullptr;
        if (!view) {
            return;
        }

        Gui::View3DInventorViewer* viewer = view->getViewer();
        QWidget* glWidget = viewer->getGLWidget();
        const QPoint pointer = glWidget->mapFromGlobal(QCursor::pos());
        if (!glWidget->rect().contains(pointer)) {
            return;
        }

        // Viewer coordinates: device pixels, origin at the bottom left
        const qreal scale = glWidget->devicePixelRatioF();
        const SbVec2s cursorPos(
            static_cast<short>(std::lround(pointer.x() * scale)),
            static_cast<short>(std::lround((glWidget->height() - pointer.y() - 1) * scale))
        );
        sketchgui->mouseMove(cursorPos, viewer);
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
    Base::Vector3d lastTranslation;
    bool hasPreview {false};
    bool placed {false};
    bool pasteTransactionLost {false};
};

}  // namespace SketcherGui
