// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <vector>

#include <Inventor/SbColor.h>
#include <QPointer>

#include <Base/Vector3D.h>
#include <FCGlobal.h>

class SoAnnotation;

namespace Gui
{
class View3DInventorViewer;

/// Non-pickable markers in scene coordinates, scoped to one viewer and edit session.
class GuiExport PointMarkers
{
public:
    struct Marker
    {
        Base::Vector3d position;
        SbColor color;
        int symbol;
    };

    explicit PointMarkers(View3DInventorViewer* viewer);
    ~PointMarkers();
    PointMarkers(const PointMarkers&) = delete;
    PointMarkers& operator=(const PointMarkers&) = delete;

    void setMarkers(const std::vector<Marker>& markers);

private:
    QPointer<View3DInventorViewer> viewer;
    SoAnnotation* root;
};

}  // namespace Gui
