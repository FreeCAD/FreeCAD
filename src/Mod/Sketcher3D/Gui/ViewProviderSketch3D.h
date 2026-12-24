// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 Yash Suthar <yashsuthar983@gmail.com>              *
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


#pragma once

#include <QCoreApplication>
#include <QElapsedTimer>

#include <Base/Vector3D.h>
#include <fastsignals/signal.h>
#include <Mod/Part/App/TopoShape.h>
#include <Mod/Part/Gui/ViewProvider.h>
#include <Mod/Part/Gui/ViewProviderAttachExtension.h>
#include <Mod/Sketcher3D/App/Constraint3D.h>
#include <Mod/Sketcher3D/App/GeoEnum3D.h>
#include <Mod/Sketcher3D/Sketcher3DGlobal.h>

class QMenu;
class SbVec2s;
class SbVec3f;
class SoCoordinate3;
class SoMaterial;
class SoNormal;
class SoSeparator;
class SoScale;
class SoSwitch;
class SoTransform;
class SoTranslation;

namespace Gui
{
class SoFCPlacementIndicatorKit;
}

namespace PartGui
{
class SoBrepFaceSet;
class SoBrepEdgeSet;
class SoBrepPointSet;
}  // namespace PartGui

namespace Sketcher3D
{
class GeomReferencePlane3D;
class Sketch3DObject;
}  // namespace Sketcher3D

namespace Sketcher3DGui
{

class DrawSketchHandler3D;
class EditModeConstraintCoinManager3D;
class SnapManager3D;
class Sketcher3DToolWidget;
class TaskSketcher3DTool;

using Color3f = std::array<float, 3>;

constexpr float kPlaneTransparency = 0.88F;
constexpr int kPlaneQuadVertexCount = 4;
constexpr float kSnapMarkerRadius = 0.6F;

constexpr Color3f kPlaneOverlayColor {0.25F, 0.45F, 0.90F};
constexpr Color3f kSnapMarkerDiffuseColor {1.0F, 0.55F, 0.0F};
constexpr Color3f kSnapMarkerEmissiveColor {0.6F, 0.3F, 0.0F};
constexpr Color3f kReferenceColor {0.0F, 0.0F, 0.86F};

class Sketcher3DGuiExport ViewProviderSketch3D: public PartGui::ViewProviderPart,
                                                public PartGui::ViewProviderAttachExtension
{
    Q_DECLARE_TR_FUNCTIONS(Sketcher3DGui::ViewProviderSketch3D)
    PROPERTY_HEADER_WITH_OVERRIDE(Sketcher3DGui::ViewProviderSketch3D);

public:
    ViewProviderSketch3D();
    ~ViewProviderSketch3D() override;

    struct ActivePlaneFrame
    {
        Base::Vector3d origin;
        Base::Vector3d xAxis;
        Base::Vector3d yAxis;
        Base::Vector3d normal;
        bool isUserPlane = false;
        int geoId = -1;
    };

    const ActivePlaneFrame& getActivePlaneFrame() const
    {
        return activeFrame;
    }

    /// move the workplane anchor point.
    void setPlaneBase(const Base::Vector3d& base);
    /// Cardinal label plane for new dimensions.
    Sketcher3D::CardinalPlane activeLabelPlane() const;

    /// when Constraints changes.
    fastsignals::signal<void()> signalConstraintsChanged;
    /// when Shape / ReferenceShape changes.
    fastsignals::signal<void()> signalElementsChanged;

    void updateData(const App::Property* prop) override;
    bool getElementPicked(const SoPickedPoint* pp, std::string& subname) const override;
    bool getDetailPath(const char* subname, SoFullPath* pPath, bool append, SoDetail*& det) const override;

    Sketcher3D::Sketch3DObject* getSketch3DObject() const;
    void setupContextMenu(QMenu* menu, QObject* receiver, const char* member) override;

    void editConstraintDatum(int index);
    void setPreviewConstraint(const Sketcher3D::Constraint3D* preview);
    bool placeLabelAtCursor(
        Sketcher3D::Constraint3D& c,
        const SbVec2s& cursorPos,
        const Gui::View3DInventorViewer* viewer
    ) const;

    static std::string constraintSubName(int index);
    static int constraintIndexFromSubName(const std::string& subname);

    bool onDelete(const std::vector<std::string>& subList) override;
    const char* getTransactionText() const override
    {
        return nullptr;
    }

    /// Install a creation tool. Purges any previously active handler.
    void activateHandler(std::unique_ptr<DrawSketchHandler3D> handler);
    /// Tear down the active handler.
    void purgeHandler();

    void setToolPanel(TaskSketcher3DTool* panel)
    {
        toolPanel = panel;
    }
    void setHandlerToolWidget(std::unique_ptr<Sketcher3DToolWidget> widget);
    void clearHandlerToolWidget();
    Sketcher3DToolWidget* handlerToolWidget() const;

    // Event forwarding from the viewer while in edit mode.
    bool mouseButtonPressed(
        int button,
        bool pressed,
        const SbVec2s& cursorPos,
        const Gui::View3DInventorViewer* viewer
    ) override;
    bool mouseMove(const SbVec2s& cursorPos, Gui::View3DInventorViewer* viewer) override;
    bool keyPressed(bool pressed, int key) override;

    const Sketcher3D::GeoElementId3D& getPreselection() const
    {
        return preselection;
    }

protected:
    bool setEdit(int ModNum) override;
    void unsetEdit(int ModNum) override;
    void setEditViewer(Gui::View3DInventorViewer* viewer, int ModNum) override;
    void unsetEditViewer(Gui::View3DInventorViewer* viewer) override;

private:
    // ---------------Workplane overlay----------------------------------------

    void cyclePlane();
    void setActiveBasePlane(Sketcher3D::CardinalPlane p);
    void setActiveUserPlane(int geoId);

    /// Project the cursor onto a sketch local plane.
    Base::Vector3d projectToPlane(
        const SbVec2s& cursorPx,
        const Gui::View3DInventorViewer* viewer,
        const Base::Vector3d& origin,
        const Base::Vector3d& normal
    ) const;
    /// Project screen space cursor onto the active sketch workplane.
    Base::Vector3d projectToSketchPlane(
        const SbVec2s& cursorPx,
        const Gui::View3DInventorViewer* viewer
    ) const;

    void ensurePlaneOverlay();
    void updatePlaneOverlay();
    void updateActivePlaneFrame();
    void updatePlaneOverlayTransform();
    void updatePlaneOverlaySize(const Base::Vector3d& cursorPos);
    const Sketcher3D::GeomReferencePlane3D* getActiveReferencePlane() const;

    // ---------------Snap overlay----------------------------------------------

    std::string getPickedSubName(
        const SbVec2s& cursorPx,
        const Gui::View3DInventorViewer* viewer,
        SbVec3f* pickedPoint = nullptr
    ) const;

    void updatePreselection(const SbVec2s& cursorPos, const Gui::View3DInventorViewer* viewer);
    void selectPicked(const SbVec2s& cursorPos, const Gui::View3DInventorViewer* viewer);

    bool isLabelDoubleClick(int index);
    void beginLabelDrag();
    void endLabelDrag();
    void commitLabelDrag();
    void resetLabelInteraction();
    Base::Vector3d snapPosition(const Base::Vector3d& raw);

    void ensureSnapMarker();
    void hideSnapMarker();
    void showSnapMarker(const Base::Vector3d& pos);

    // ---------------Reference overlay-----------------------

    void ensureReferenceGeometry();
    void updateReferenceGeometry();
    void updateReferencePlanes();
    bool isEditingSketch3D() const;
    bool tryActivatePickedPlane(const std::string& subName);

    // Workplane overlay nodes
    ActivePlaneFrame activeFrame;
    Sketcher3D::CardinalPlane activeBasePlane {Sketcher3D::CardinalPlane::XY};
    int activeUserPlaneGeoId {-1};
    Base::Vector3d planeBase {0.0, 0.0, 0.0};
    SoSeparator* planeOverlay {nullptr};
    SoTranslation* planeOverlayOrigin {nullptr};
    SoTransform* planeOverlayTransform {nullptr};
    SoScale* planeOverlayScale {nullptr};
    Gui::SoFCPlacementIndicatorKit* spaceHandleTriad {nullptr};

    // Reference geometry overlay nodes
    SoSeparator* referenceGeometryRoot {nullptr};
    SoSwitch* referenceGeometrySwitch {nullptr};
    Part::TopoShape lastRenderedRefShape;
    /// Coin face part index -> reference-plane GeoId (geometry order).
    std::vector<int> planeGeoIds;
    SoCoordinate3* referenceCoords {nullptr};
    SoNormal* referenceNormals {nullptr};
    SoCoordinate3* referenceFaceCoords {nullptr};
    SoNormal* referenceFaceNormals {nullptr};
    SoMaterial* referenceFaceMaterial {nullptr};
    PartGui::SoBrepFaceSet* referenceFaceset {nullptr};
    PartGui::SoBrepEdgeSet* referenceLineset {nullptr};
    PartGui::SoBrepPointSet* referencePointset {nullptr};

    // Snap overlay nodes
    std::unique_ptr<SnapManager3D> snapManager;
    SoSeparator* snapMarker {nullptr};
    SoSwitch* snapMarkerSwitch {nullptr};
    SoTranslation* snapMarkerXf {nullptr};
    Sketcher3D::GeoElementId3D preselection {};

    std::unique_ptr<DrawSketchHandler3D> handler;
    TaskSketcher3DTool* toolPanel {nullptr};

    /// Constraint overlay (edit mode only).
    std::unique_ptr<EditModeConstraintCoinManager3D> constraintCoinManager;

    /// for double clicl ,sadly needed timer.
    QElapsedTimer labelClickTimer;
    int lastClickedLabel {-1};
    struct LabelDrag
    {
        int index {-1};
        bool active {false};
        SbVec2s start;
        Sketcher3D::Constraint3D moved;
    };
    LabelDrag labelDrag;

    /// Workbench name from before setEdit.same as partdesign
    std::string oldWb;
};

}  // namespace Sketcher3DGui
