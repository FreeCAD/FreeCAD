// SPDX-License-Identifier: LGPL-2.1-or-later
/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2025 Kacper Donat <kacper@kadet.net>                     *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

#pragma once

#include "SoBrepEdgeSet.h"
#include "SoBrepFaceSet.h"
#include "SoBrepPointSet.h"
#include "SoFCShapeObject.h"

#include <QCoreApplication>

#include <Inventor/nodes/SoSubNode.h>
#include <Inventor/nodes/SoMatrixTransform.h>
#include <Inventor/fields/SoSFColor.h>
#include <Inventor/fields/SoSFFloat.h>
#include <Inventor/fields/SoSFMatrix.h>

#include <App/PropertyStandard.h>
#include <Gui/ViewProvider.h>

#include <Gui/ViewProviderExtension.h>
#include <Gui/ViewProviderExtensionPython.h>
#include <Mod/Part/App/TopoShape.h>
#include <Mod/Part/PartGlobal.h>

namespace PartGui
{

class PartGuiExport SoPreviewShape: public SoFCShape
{
    using inherited = SoFCShape;
    SO_NODE_HEADER(SoPreviewShape);

public:
    static constexpr float defaultTransparency = 0.8F;
    static constexpr float defaultLineWidth = 2.0F;
    static const SbColor defaultColor;

    SoPreviewShape();
    static void initClass();

    SoSFColor color;
    SoSFFloat transparency;
    SoSFFloat lineWidth;
    SoSFMatrix transform;

private:
    SoMatrixTransform* pcTransform;
};

class PartGuiExport ViewProviderPreviewExtension: public Gui::ViewProviderExtension
{
    Q_DECLARE_TR_FUNCTIONS(PartGui::ViewProviderPreviewExtension)
    EXTENSION_PROPERTY_HEADER_WITH_OVERRIDE(Gui::ViewProviderPreviewExtension);

public:
    App::PropertyColor PreviewColor;

    ViewProviderPreviewExtension();

    /// Returns shape that should be used as the preview
    virtual Part::TopoShape getPreviewShape();

    void extensionAttach(App::DocumentObject*) override;
    void extensionBeforeDelete() override;

    PyObject* getExtensionPyObject() override;

    /// Returns whatever preview is enabled or not
    bool isPreviewEnabled() const
    {
        return _isPreviewEnabled;
    }
    /// Switches preview on or off
    virtual void showPreview(bool enable);

    /// Returns whether changes of the object update the preview automatically
    bool arePreviewUpdatesBlocked() const
    {
        return _arePreviewUpdatesBlocked;
    }
    /// Keeps the shown preview when the object changes. The caller has to update it afterwards.
    void blockPreviewUpdates(bool block)
    {
        _arePreviewUpdatesBlocked = block;
    }

    /// Root of the preview scene graph; may be restructured freely by subclasses
    /// and by Python hooks.
    SoSeparator* getPreviewRootNode() const
    {
        return pcPreviewRoot;
    }

    /// The node the default implementation feeds with getPreviewShape()
    SoPreviewShape* getPreviewShapeNode() const
    {
        return pcPreviewShape;
    }

    /// updates preview
    virtual void updatePreview();
    /// updates geometry of the preview shape
    void updatePreviewShape(Part::TopoShape shape, SoPreviewShape* preview);

protected:
    void extensionOnChanged(const App::Property* prop) override;
    void extensionUpdateData(const App::Property* prop) override;

    /// attaches preview to the scene graph
    virtual void attachPreview();

    Gui::CoinPtr<SoSeparator> pcPreviewRoot;
    Gui::CoinPtr<SoPreviewShape> pcPreviewShape;

private:
    bool _isPreviewEnabled {false};
    bool _arePreviewUpdatesBlocked {false};
};

/**
 * Routes the preview scene graph hooks to the Python proxy.
 *
 * attachPreview and updatePreview augment the C++ result - the base runs first,
 * then the proxy hook. getPreviewShape replaces it when the proxy returns a shape.
 */
template<typename ExtensionT>
class ViewProviderPreviewExtensionPythonT: public ExtensionT
{
public:
    ViewProviderPreviewExtensionPythonT() = default;
    ~ViewProviderPreviewExtensionPythonT() override = default;

    Part::TopoShape getPreviewShape() override;
    void updatePreview() override;

protected:
    void attachPreview() override;
};

using ViewProviderPreviewExtensionPython
    = Gui::ViewProviderExtensionPythonT<ViewProviderPreviewExtensionPythonT<ViewProviderPreviewExtension>>;

}  // namespace PartGui
