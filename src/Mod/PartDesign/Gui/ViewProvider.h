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


#pragma once

#include <App/DocumentObject.h>
#include <Gui/ViewProviderFeaturePython.h>
#include <Gui/ViewProviderSuppressibleExtension.h>
#include <Mod/Part/Gui/ViewProvider.h>
#include <Mod/Part/Gui/ViewProviderAttachExtension.h>
#include <Mod/Part/Gui/ViewProviderPreviewExtension.h>
#include <Mod/PartDesign/App/Feature.h>

#include "ViewProviderBody.h"


namespace PartDesignGui
{

class TaskDlgFeatureParameters;

/**
 * A common base class for all part design features view providers
 */
class PartDesignGuiExport ViewProvider: public PartGui::ViewProviderPart,
                                        Gui::ViewProviderSuppressibleExtension,
                                        PartGui::ViewProviderAttachExtension,
                                        public PartGui::ViewProviderPreviewExtension
{
    using inherited = PartGui::ViewProviderPart;
    PROPERTY_HEADER_WITH_OVERRIDE(PartDesignGui::ViewProvider);

public:
    /// constructor
    ViewProvider();
    /// destructor
    ~ViewProvider() override;

    void beforeDelete() override;
    void attach(App::DocumentObject* pcObject) override;

    bool doubleClicked() override;
    void onChanged(const App::Property* prop) override;

    Gui::ViewProvider* startEditing(int ModNum) override;

    void setTipIcon(bool onoff);

    // body mode means that the object is part of a body and that the body is used to set the
    // visual properties, not the features. Hence setting body mode to true will hide most
    // viewprovider properties.
    void setBodyMode(bool bodymode);

    // makes this viewprovider visible in the scene graph without changing any properties,
    // not the visibility one and also not the display mode. This can be used to show the
    // shape of this viewprovider from other viewproviders without doing anything to the
    // document and properties.
    void makeTemporaryVisible(bool);

    // Returns the ViewProvider of the body the feature belongs to, or NULL, if not in a body
    ViewProviderBody* getBodyViewProvider();

    void toggleVisibility() override;

    /// Shows the previous feature instead of this one, or the other way round
    void showPreviousFeature(bool);

    void showPreview(bool enable) override;

    PyObject* getPyObject() override;

    QIcon mergeColorfulOverlayIcons(const QIcon& orig) const override;

    /// Default implementation is a no-op; derived classes override if needed.
    /// Called on recompute and when any feature in the Body changes visibility.
    /// Serves as the entry point for ViewProviders that apply visual overlays
    /// (e.g. textures, highlights, thread visualization).
    virtual void updateOverlay() {};

    /// Recomputes the feature and its preview after a parameter has changed. A call made while this
    /// is running, i.e. from an event handled by a progress update, returns immediately and the
    /// running call starts over, so that the result always belongs to the current parameters.
    /// If neither the feature nor its preview is shown, this is postponed until one of them is.
    void recomputeFeatureAndPreview();

    /// Remembers that the feature has to be recomputed before it is shown or accepted
    void postponeRecompute();
    /// Returns true if the feature does not match its parameters because of a postponed recompute
    bool isRecomputePostponed() const;

protected:
    void setupContextMenu(QMenu* menu, QObject* receiver, const char* member) override;
    bool setEdit(int ModNum) override;
    void unsetEdit(int ModNum) override;
    void updateData(const App::Property* prop) override;

    void attachPreview() override;
    void updatePreview() override;
    virtual void updatePreviewColor();

    virtual void makeChildrenVisible();
    bool onDelete(const std::vector<std::string>&) override;

    /**
     * Returns a newly create dialog for the part to be placed in the task view
     * Must be reimplemented in subclasses.
     */
    virtual TaskDlgFeatureParameters* getEditDialog();

    /// Recomputes the feature without its preview shape
    virtual void recomputeEditedFeature();

    std::string oldWb;
    ViewProvider* previouslyShownViewProvider {nullptr};

    bool isSetTipIcon {false};

private:
    Gui::CoinPtr<PartGui::SoPreviewShape> pcToolPreview;
    bool isRecomputingFeature {false};
    bool isRecomputeRequested {false};
    bool hasPostponedRecompute {false};

    void recomputePostponedFeature();
    void recomputeUntilUpToDate();
};

using ViewProviderPython = Gui::ViewProviderFeaturePythonT<ViewProvider>;

}  // namespace PartDesignGui
