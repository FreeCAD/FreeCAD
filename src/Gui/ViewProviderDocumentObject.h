/***************************************************************************
 *   Copyright (c) 2004 Jürgen Riegel <juergen.riegel@web.de>              *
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

#include <Inventor/SoType.h>

#include "ViewProvider.h"
#include <App/DocumentObject.h>

class SbColor;
class SoMaterial;
class SoDrawStyle;
class SoNode;
class SoType;

namespace App
{
class DocumentObject;
class Material;
}  // namespace App


namespace Gui
{

class MDIView;
class Document;

class GuiExport ViewProviderDocumentObject: public ViewProvider
{
    PROPERTY_HEADER_WITH_OVERRIDE(Gui::ViewProviderDocumentObject);

public:
    /// constructor.
    ViewProviderDocumentObject();

    /// destructor.
    ~ViewProviderDocumentObject() override;

    // Display properties
    App::PropertyEnumeration DisplayMode;
    App::PropertyBool Visibility;
    App::PropertyBool ShowInTree;
    App::PropertyEnumeration OnTopWhenSelected;
    App::PropertyEnumeration SelectionStyle;

    /// Default reference for direct API calls: follow model containers, not linked occurrences.
    /// Tree clicks and callers editing a particular link must supply that occurrence explicitly.
    App::SubObjectT getDefaultEditReference() const;

    virtual void attach(App::DocumentObject* pcObject);
    virtual void reattach(App::DocumentObject*);
    void update(const App::Property*) override;
    /// Set the active mode, i.e. the first item of the 'Display' property.
    void setActiveMode();
    /// Hide the object in the view
    void hide() override;
    /// Show the object in the view
    void show() override;
    /// Is called by the tree if the user double clicks on the object. It returns the string
    /// for the transaction that will be shown in the undo/redo dialog.
    /// If null is returned then no transaction will be opened.
    const char* getTransactionText() const override;

    bool canDropObjectEx(
        App::DocumentObject*,
        App::DocumentObject*,
        const char*,
        const std::vector<std::string>&
    ) const override;

    int replaceObject(App::DocumentObject*, App::DocumentObject*) override;

    bool showInTree() const override;

    QString getToolTip() const override;

    /// Get a list of TaskBoxes associated with this object
    void getTaskViewContent(std::vector<Gui::TaskView::TaskContent*>&) const override;

    /// Run a redraw
    void updateView();
    /// Get the object of this ViewProvider object
    App::DocumentObject* getObject() const
    {
        return pcObject;
    }
    /// Get the object of this ViewProvider object as specified type
    template<class T>
    T* getObject() const
    {
        return freecad_cast<T*>(pcObject);
    }
    /// Asks the view provider if the given object can be deleted.
    bool canDelete(App::DocumentObject* obj) const override;
    /// Ask the view provider if it accepts object deletions while in edit
    virtual bool acceptDeletionsInEdit()
    {
        return false;
    }
    /// Get the GUI document to this ViewProvider object
    Gui::Document* getDocument() const;
    /// Get the python wrapper for that ViewProvider
    PyObject* getPyObject() override;

    /// return a hit element given the picked point which contains the full node path
    bool getElementPicked(const SoPickedPoint*, std::string& subname) const override;
    /// return the coin node detail and path to the node of the subname
    bool getDetailPath(const char* subname, SoFullPath* pPath, bool append, SoDetail*& det) const override;

    /**
     * @brief On-top preview node showing only this object's own contribution.
     *
     * Used for tree preselection of a hidden object, where showing the whole
     * object would be misleading (a PartDesign feature, for instance, previews
     * just the material it adds or removes when possible).
     *
     * @param[in] subname The preselected sub-element, empty for the whole object.
     * @param[in] highlightColor The preselection color of the calling viewer.
     * Passed in because it is a per-view setting that only %Gui knows, while the
     * node type carrying it is known only to the implementation.
     * @return A newly created node with a reference count of zero, which the
     * caller takes ownership of and must attach to the scene graph; or nullptr
     * to fall back to the generic whole-object path.
     */
    virtual SoNode* getPreselectionPreview(const char* subname, const SbColor& highlightColor);

    /* Force update visual
     *
     * These method exists because some view provider skips visual update when
     * hidden (e.g. PartGui::ViewProviderPartExt). Call this function to force
     * visual update.
     */
    //@{
    virtual void forceUpdate(bool enable = true)
    {
        (void)enable;
    }
    virtual bool isUpdateForced() const
    {
        return false;
    }
    //@}

    /** @name Restoring view provider from document load */
    //@{
    virtual void startRestoring();
    virtual void finishRestoring();
    //@}

    /** @name Tree rank */
    //@{
    int getTreeRank() const
    {
        return treeRank;
    }
    void setTreeRank(int value)
    {
        treeRank = value;
    }
    //@}

    bool removeDynamicProperty(const char* prop) override;

    App::Property* addDynamicProperty(
        std::string_view type,
        const char* name = nullptr,
        const char* group = nullptr,
        const char* doc = nullptr,
        short attr = 0,
        bool ro = false,
        bool hidden = false
    ) override;

    /** Return the linked view object
     *
     * This function is mainly used for GUI navigation (e.g.
     * StdCmdLinkSelectLinked).
     *
     * @param subname: output as the subname referencing the linked object
     * @param recursive: whether to follow the link recursively
     *
     * @return Returns the linked view provider. If none, it shall return
     * itself.
     */
    virtual ViewProviderDocumentObject* getLinkedViewProvider(
        std::string* subname = nullptr,
        bool recursive = false
    ) const;

    std::string getFullName() const override;

    /** Allow this class to be used as an override for the original view provider of the given object
     *
     * @sa App::DocumentObject::getViewProviderNameOverride()
     */
    virtual bool allowOverride(const App::DocumentObject&) const
    {
        return false;
    }

    void setShowable(bool enable);
    bool isShowable() const;

    /** Start the edit mode with ViewProvider::Default */
    void startDefaultEditMode();

protected:
    Base::BoundBox3d _getBoundingBox(
        const char* subname = 0,
        const Base::Matrix4D* mat = 0,
        bool transform = true,
        const View3DInventorViewer* viewer = 0,
        int depth = 0
    ) const override;

    /*! Get the active mdi view of the document this view provider is part of.
      @note The returned mdi view doesn't need to be a 3d view but can be e.g.
      an image view, an SVG view or something else.
     */
    Gui::MDIView* getActiveView() const;
    /*! Get the mdi view of the document this view provider is part of and
      that is in editing mode.
      @note In case there is no mdi view in editing mode 0 is returned.
      If a value different to 0 is returned it is guaranteed to be a 3d view.
     */
    Gui::MDIView* getEditingView() const;
    /*! Get any mdi view of the document this view provider is part of.
      In case there is an mdi view in editing mode that contains this
      view provider that mdi view is returned. Otherwise any other
      3d view that contains this view provider is returned.
      If a value different to 0 is returned it is guaranteed to be a 3d view.
     */
    Gui::MDIView* getInventorView() const;
    /*! Get the mdi view of the document that contains the given \a node.
     */
    Gui::MDIView* getViewOfNode(SoNode* node) const;
    /// get called before the value is changed
    void onBeforeChange(const App::Property* prop) override;
    /// Gets called by the container whenever a property has been changed
    void onChanged(const App::Property* prop) override;
    /** Searches in all view providers that are attached to an object that
     * is part of the same document as the object this view provider is
     * attached to for an front root of \a type.
     * Before calling this function this view provider has to be attached
     * to an object. The method returns after the first front root node
     * matches. If no front root node matches, 0 is returned.
     */
    SoNode* findFrontRootOfType(const SoType& type) const;

    /** @name Transaction handling
     */
    //@{
    bool isAttachedToDocument() const override;
    const char* detachFromDocument() override;

    /// get called when a property status has changed
    void onPropertyStatusChanged(const App::Property& prop, unsigned long oldStatus) override;

    //@}

    void setModeSwitch() override;

    /** Adds a menu item and bind it with \ref startDefaultEditMode().  */
    void addDefaultAction(QMenu*, const QString&);

protected:
    App::DocumentObject* pcObject {nullptr};
    Gui::Document* pcDocument {nullptr};

private:
    bool _Showable = true;
    int treeRank = -1;

    std::vector<const char*> aDisplayEnumsArray;
    std::vector<std::string> aDisplayModesArray;

    friend class Document;
};


}  // namespace Gui
