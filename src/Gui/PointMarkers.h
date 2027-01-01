// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <variant>
#include <vector>

#include <Inventor/SbColor.h>
#include <QPointer>

#include <Base/Vector3D.h>
#include <FCGlobal.h>

namespace Gui
{
class So3DAnnotation;
class View3DInventorViewer;

/// Non-pickable markers in scene coordinates, scoped to one viewer and edit session.
class GuiExport PointMarkers
{
public:
    struct Cube
    {
        float edgePixels;
    };

    struct Marker
    {
        Base::Vector3d position;
        SbColor color;
        std::variant<int, Cube> symbol;
    };

    explicit PointMarkers(View3DInventorViewer* viewer);
    ~PointMarkers();
    PointMarkers(const PointMarkers&) = delete;
    PointMarkers& operator=(const PointMarkers&) = delete;

    void setMarkers(const std::vector<Marker>& markers);

private:
    QPointer<View3DInventorViewer> viewer;
    So3DAnnotation* root;
};

}  // namespace Gui
