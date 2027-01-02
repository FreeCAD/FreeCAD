// SPDX-License-Identifier: LGPL-2.1-or-later
/***************************************************************************
 *   Copyright (c) 2004 Werner Mayer <wmayer[at]users.sourceforge.net>     *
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

#include <algorithm>
#include <utility>
#include <boost/algorithm/string/predicate.hpp>
#include <QApplication>
#include <QAccessible>
#include <QClipboard>
#include <QCompleter>
#include <QInputDialog>
#include <QHeaderView>
#include <QMenu>
#include <QPainter>
#include <QActionGroup>
#include <QDialog>
#include <QDialogButtonBox>
#include <QTextBrowser>

#include <App/Application.h>
#include <App/Document.h>
#include <Base/Console.h>
#include <Base/Tools.h>
#include <Gui/Command.h>
#include <Gui/Document.h>

#include "Document.h"
#include "Tree.h"
#include "PropertyEditor.h"
#include "Dialogs/DlgAddProperty.h"
#include "Dialogs/DlgDocumentObject.h"
#include "MainWindow.h"
#include "PropertyItemDelegate.h"
#include "PropertyModel.h"
#include "PropertyView.h"
#include "ViewProviderDocumentObject.h"


FC_LOG_LEVEL_INIT("PropertyView", true, true)

using namespace Gui::PropertyEditor;

namespace
{
void refreshAccessibleTree(QTreeView* view)
{
    if (!QAccessible::isActive()) {
        return;
    }
    QAccessibleTableModelChangeEvent event(view, QAccessibleTableModelChangeEvent::ModelReset);
    QAccessible::updateAccessibility(&event);
}
}  // namespace

PropertyEditor::PropertyEditor(QWidget* parent)
    : QTreeView(parent)
    , expansionMode(ExpansionMode::DefaultExpand)
    , autoupdate(false)
    , committing(false)
    , delaybuild(false)
    , binding(false)
    , checkDocument(false)
    , dragInProgress(false)
{
    propertyModel = new PropertyModel(this);
    setModel(propertyModel);

    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);

    delegate = new PropertyItemDelegate(this);
    delegate->setItemEditorFactory(new PropertyItemEditorFactory);
    setItemDelegate(delegate);
    connect(
        delegate,
        &PropertyItemDelegate::editorCreated,
        this,
        [this](QWidget* editor, const QModelIndex& index) {
            activeEditor = editor;
            editingIndex = index;
            openTransaction();
        }
    );
    setEditTriggers(QAbstractItemView::NoEditTriggers);

    setAlternatingRowColors(true);
    setRootIsDecorated(false);
    setExpandsOnDoubleClick(false);

    this->_itemBackground.setColor(QColor(0, 0, 0, 0));

    this->setSelectionMode(QAbstractItemView::ExtendedSelection);

    // clang-format off
    connect(this, &QTreeView::activated, this, &PropertyEditor::onItemActivated);
    connect(this, &QTreeView::clicked, this, &PropertyEditor::onItemActivated);
    connect(this, &QTreeView::expanded, this, &PropertyEditor::onItemExpanded);
    connect(this, &QTreeView::collapsed, this, &PropertyEditor::onItemCollapsed);
    connect(propertyModel, &QAbstractItemModel::rowsMoved, this, &PropertyEditor::onRowsMoved);
    connect(propertyModel, &QAbstractItemModel::rowsRemoved, this, [this]() {
        if (!activeEditor) {
            closeTransaction();
        }
    });
    // clang-format on

    setHeaderHidden(true);
    viewport()->installEventFilter(this);
    viewport()->setMouseTracking(true);

    auto hGrp = App::GetApplication().GetParameterGroupByPath(
        "User parameter:BaseApp/Preferences/DockWindows/PropertyView"
    );
    int firstColumnSize = hGrp->GetInt("FirstColumnSize", 0);
    if (firstColumnSize != 0) {
        header()->resizeSection(0, firstColumnSize);
    }
}

PropertyEditor::~PropertyEditor()
{
    QItemEditorFactory* f = delegate->itemEditorFactory();
    delegate->setItemEditorFactory(nullptr);
    delete f;
}

void PropertyEditor::onItemExpanded(const QModelIndex& index)
{
    auto item = static_cast<PropertyItem*>(index.internalPointer());
    item->setExpanded(true);
    for (int i = 0, c = item->childCount(); i < c; ++i) {
        setExpanded(propertyModel->index(i, 0, index), item->child(i)->isExpanded());
    }
    refreshAccessibleTree(this);
}

void PropertyEditor::onItemCollapsed(const QModelIndex& index)
{
    auto item = static_cast<PropertyItem*>(index.internalPointer());
    item->setExpanded(false);
    refreshAccessibleTree(this);
}

void PropertyEditor::setAutomaticDocumentUpdate(bool v)
{
    autoupdate = v;
}

bool PropertyEditor::isAutomaticDocumentUpdate(bool) const
{
    return autoupdate;
}

QBrush PropertyEditor::groupBackground() const
{
    // unset (Classic): follow the system palette
    if (this->background.style() == Qt::NoBrush) {
        return QBrush(palette().color(QPalette::Dark));
    }
    return this->background;
}

void PropertyEditor::setGroupBackground(const QBrush& c)
{
    this->background = c;
}

QColor PropertyEditor::groupTextColor() const
{
    // unset (Classic): follow the system palette
    if (!this->groupColor.isValid()) {
        return palette().color(QPalette::BrightText);
    }
    return this->groupColor;
}

void PropertyEditor::setGroupTextColor(const QColor& c)
{
    this->groupColor = c;
}

QBrush PropertyEditor::itemBackground() const
{
    return this->_itemBackground;
}

void PropertyEditor::setItemBackground(const QBrush& c)
{
    this->_itemBackground = c;
}

void PropertyEditor::initViewItemOption(QStyleOptionViewItem* option) const
{
    QTreeView::initViewItemOption(option);
    option->showDecorationSelected = true;
}

bool PropertyEditor::event(QEvent* event)
{
    if (event->type() == QEvent::ShortcutOverride) {
        auto kevent = static_cast<QKeyEvent*>(event);
        Qt::KeyboardModifiers ShiftKeypadModifier = Qt::ShiftModifier | Qt::KeypadModifier;
        if (kevent->modifiers() == Qt::NoModifier || kevent->modifiers() == Qt::ShiftModifier
            || kevent->modifiers() == Qt::KeypadModifier
            || kevent->modifiers() == ShiftKeypadModifier) {
            switch (kevent->key()) {
                case Qt::Key_Delete:
                case Qt::Key_Home:
                case Qt::Key_End:
                case Qt::Key_Backspace:
                case Qt::Key_Left:
                case Qt::Key_Right:
                    kevent->accept();
                default:
                    break;
            }
        }
    }
    return QTreeView::event(event);
}

bool PropertyEditor::removeSelectedDynamicProperties()
{
    std::unordered_set<App::Property*> props = acquireSelectedProperties();
    if (props.empty()) {
        return false;
    }

    bool canRemove = std::ranges::all_of(props, [](auto prop) {
        return prop->testStatus(App::Property::PropDynamic)
            && !prop->testStatus(App::Property::LockDynamic);
    });
    if (!canRemove) {
        return false;
    }

    removeProperties(props);
    return true;
}

void PropertyEditor::keyPressEvent(QKeyEvent* event)
{
    if (state() == QAbstractItemView::EditingState) {
        QTreeView::keyPressEvent(event);
        return;
    }

    const auto key = event->key();
    const auto mods = event->modifiers();

    const bool allowedDeleteModifiers = mods == Qt::NoModifier || mods == Qt::KeypadModifier;

#ifdef Q_OS_MACOS
    const bool isDeleteKey = key == Qt::Key_Backspace || key == Qt::Key_Delete;
    const bool isEditKey = (mods == Qt::NoModifier)
        && (key == Qt::Key_Return || key == Qt::Key_Enter);
#else
    const bool isDeleteKey = key == Qt::Key_Delete;
    const bool isEditKey = (mods == Qt::NoModifier) && (key == Qt::Key_F2);
#endif

    if (allowedDeleteModifiers && isDeleteKey) {
        if (removeSelectedDynamicProperties()) {
            event->accept();
            return;
        }
    }
    else if (isEditKey) {
        event->accept();
        auto index = model() ? model()->buddy(currentIndex()) : QModelIndex();
        if (index.isValid()) {
            openEditor(index);
        }
        return;
    }

    QTreeView::keyPressEvent(event);
}

void PropertyEditor::commitData(QWidget* editor)
{
    if (!editor || editor != activeEditor) {
        return;
    }
    {
        Base::StateLocker guard(committing);
        QTreeView::commitData(editor);
    }
    if (!committing && delaybuild) {
        delaybuild = false;
        propertyModel->buildUp(PropertyModel::PropertyList());
    }
}

void PropertyEditor::editorDestroyed(QObject* editor)
{
    QTreeView::editorDestroyed(editor);
    if (!activeEditor) {
        editingIndex = QPersistentModelIndex();
        closeTransaction();
    }
}

void PropertyEditor::closeEditor()
{
    if (activeEditor) {
        closeEditor(activeEditor, QAbstractItemDelegate::NoHint);
    }
}

void PropertyEditor::openEditor(const QModelIndex& index)
{
    const QPersistentModelIndex valueIndex = model()->buddy(index);
    if (editingIndex == valueIndex && activeEditor) {
        activeEditor->setFocus();
        return;
    }

    closeEditor();
    if (!valueIndex.isValid()) {
        return;
    }
    setCurrentIndex(valueIndex);
    edit(valueIndex, QAbstractItemView::AllEditTriggers, nullptr);
}

void PropertyEditor::openTransaction()
{
    if (!editingIndex.isValid() || !autoupdate) {
        return;
    }

    auto item = static_cast<PropertyItem*>(editingIndex.internalPointer());
    auto items = item->getPropertyData();
    for (auto propItem = item->parent(); items.empty() && propItem; propItem = propItem->parent()) {
        items = propItem->getPropertyData();
    }
    if (items.empty()) {
        FC_LOG("editor no item");
        return;
    }
    auto prop = items[0];
    auto parent = prop->getContainer();
    auto obj = freecad_cast<App::DocumentObject*>(parent);
    if (!obj) {
        auto view = freecad_cast<ViewProviderDocumentObject*>(parent);
        if (view) {
            obj = view->getObject();
        }
    }
    if (!obj || !obj->getDocument()) {
        FC_LOG("invalid object");
        return;
    }
    if (obj->getDocument()->hasPendingTransaction()) {
        FC_LOG("pending transaction");
        return;
    }
    auto* document = obj->getDocument();
    std::ostringstream str;
    str << tr("Edit").toUtf8().constData() << ' ';
    for (auto prop : items) {
        if (prop->getContainer() != obj) {
            obj = nullptr;
            break;
        }
    }
    if (obj && obj->isAttachedToDocument()) {
        str << obj->getNameInDocument() << '.';
    }
    else {
        str << tr("property").toUtf8().constData() << ' ';
    }
    str << prop->getName();
    if (items.size() > 1) {
        str << "...";
    }
    transactionDocument = document;
    transactionID = document->setActiveTransaction(
        App::TransactionName {.name = str.str(), .temporary = false}
    );
    FC_LOG("editor transaction " << App::GetApplication().getTransactionName(transactionID));
}

void PropertyEditor::onItemActivated(const QModelIndex& index)
{
    if (!index.isValid()) {
        return;
    }
    if (auto* prop = static_cast<PropertyItem*>(index.internalPointer());
        prop && prop->isSeparator()) {

        // setExpanded() only works on column 0
        QModelIndex idxFirstColum = propertyModel->index(index.row(), 0, index.parent());
        setExpanded(idxFirstColum, !isExpanded(idxFirstColum));
        return;
    }

    if (index.column() != 1) {
        return;
    }
    openEditor(index);
}

void PropertyEditor::recomputeDocument(App::Document* doc)
{
    try {
        if (doc && !doc->isTransactionEmpty()) {
            // Between opening and committing a transaction a recompute
            // could already have been done
            if (doc->isTouched()) {
                doc->recompute();
            }
        }
    }
    // do not re-throw
    catch (const Base::Exception& e) {
        e.reportException();
    }
    catch (const std::exception& e) {
        Base::Console().error(
            "Unhandled std::exception caught in PropertyEditor::recomputeDocument.\n"
            "The error message is: {}\n",
            e.what()
        );
    }
    catch (...) {
        Base::Console().error(
            "Unhandled unknown exception caught in PropertyEditor::recomputeDocument.\n"
        );
    }
}

void PropertyEditor::closeTransaction()
{
    const int id = std::exchange(transactionID, 0);
    const auto document = std::exchange(transactionDocument, App::DocumentT());
    auto* doc = document.getDocument();
    if (!id || !doc || doc->getBookedTransactionID() != id) {
        return;
    }
    if (autoupdate) {
        recomputeDocument(doc);
    }
    doc = document.getDocument();
    if (doc && doc->getBookedTransactionID() == id) {
        doc->commitTransaction();
    }
}

void PropertyEditor::closeEditor(QWidget* editor, QAbstractItemDelegate::EndEditHint hint)
{
    const bool currentEditor = editor && editor == activeEditor;
    if (currentEditor) {
        activeEditor.clear();
        editingIndex = QPersistentModelIndex();
    }

    // Finish the transaction before Qt opens the next editor for Tab/Backtab.
    QTreeView::closeEditor(editor, QAbstractItemDelegate::NoHint);
    if (currentEditor) {
        closeTransaction();
    }
    QTreeView::closeEditor(nullptr, hint);
}

QModelIndex PropertyEditor::moveCursor(CursorAction action, Qt::KeyboardModifiers modifiers)
{
    if (action != MoveNext && action != MovePrevious) {
        return QTreeView::moveCursor(action, modifiers);
    }

    const bool next = action == MoveNext;
    auto index = currentIndex();
    const auto first = index;
    bool wrapped = false;
    do {
        index = next ? indexBelow(index) : indexAbove(index);
        if (!index.isValid()) {
            if (wrapped) {
                return QModelIndex();
            }
            wrapped = true;
            // once we reach the end of the properties list, we wrap around to the start
            index = QTreeView::moveCursor(next ? MoveHome : MoveEnd, modifiers);
        }
        if (!index.isValid()) {
            return QModelIndex();
        }
        index = model()->buddy(index);
        auto* item = static_cast<PropertyItem*>(index.internalPointer());
        // we exclude disabled & header entries from the tab order since interaction is impossible
        if (item && !item->isSeparator() && (index.flags() & Qt::ItemIsEditable)) {
            return index;
        }
    } while (index != first);

    return QModelIndex();
}

void PropertyEditor::reset()
{
    activeEditor.clear();
    editingIndex = QPersistentModelIndex();
    QTreeView::reset();

    closeTransaction();

    QModelIndex parent;
    int numRows = propertyModel->rowCount(parent);
    for (int i = 0; i < numRows; ++i) {
        QModelIndex index = propertyModel->index(i, 0, parent);
        auto item = static_cast<PropertyItem*>(index.internalPointer());
        if (item->childCount() == 0) {
            if (item->isSeparator()) {
                setRowHidden(i, parent, true);
            }
        }
        else {
            setEditorMode(index, 0, item->childCount() - 1);
        }
        if (item->isExpanded()) {
            setExpanded(index, true);
        }
    }
}

void PropertyEditor::onRowsMoved(const QModelIndex& parent, int start, int end, const QModelIndex& dst, int)
{
    if (parent != dst) {
        auto item = static_cast<PropertyItem*>(parent.internalPointer());
        if (item && item->isSeparator() && item->childCount() == 0) {
            setRowHidden(parent.row(), propertyModel->parent(parent), true);
        }
        item = static_cast<PropertyItem*>(dst.internalPointer());
        if (item && item->isSeparator() && item->childCount() == end - start + 1) {
            setRowHidden(dst.row(), propertyModel->parent(dst), false);
            setExpanded(dst, true);
        }
    }
}

void PropertyEditor::rowsInserted(const QModelIndex& parent, int start, int end)
{
    QTreeView::rowsInserted(parent, start, end);

    auto item = static_cast<PropertyItem*>(parent.internalPointer());
    if (item && item->isSeparator() && item->childCount() == end - start + 1) {
        setRowHidden(parent.row(), propertyModel->parent(parent), false);
        if (item->isExpanded()) {
            setExpanded(parent, true);
        }
    }

    for (int i = start; i < end; ++i) {
        QModelIndex index = propertyModel->index(i, 0, parent);
        auto child = static_cast<PropertyItem*>(index.internalPointer());
        if (child->isSeparator()) {
            // Set group header rows to span all columns
            setFirstColumnSpanned(i, parent, true);
        }
        if (child->isExpanded()) {
            setExpanded(index, true);
        }
    }

    if (parent.isValid()) {
        setEditorMode(parent, start, end);
    }
}

void PropertyEditor::rowsAboutToBeRemoved(const QModelIndex& parent, int start, int end)
{
    QModelIndex child = editingIndex;
    while (child.isValid() && child.parent() != parent) {
        child = child.parent();
    }
    if (child.isValid() && child.row() >= start && child.row() <= end) {
        activeEditor.clear();
        editingIndex = QPersistentModelIndex();
    }

    QTreeView::rowsAboutToBeRemoved(parent, start, end);

    auto item = static_cast<PropertyItem*>(parent.internalPointer());
    if (item && item->isSeparator() && item->childCount() == end - start + 1) {
        setRowHidden(parent.row(), propertyModel->parent(parent), true);
    }
}

void PropertyEditor::drawBranches(QPainter* painter, const QRect& rect, const QModelIndex& index) const
{
    QTreeView::drawBranches(painter, rect, index);

    auto property = static_cast<PropertyItem*>(index.internalPointer());

    if (property && property->isSeparator()) {
        painter->fillRect(rect, groupBackground());
    }
}

void Gui::PropertyEditor::PropertyEditor::drawRow(
    QPainter* painter,
    const QStyleOptionViewItem& options,
    const QModelIndex& index
) const
{
    // render background also for non alternate rows based on the `itemBackground` property.
    QBrush background = itemBackground();
    if (background.color().alpha() == 0) {
        // Classic resolves the overlay token to empty; keep rows opaque via the palette
        background = QBrush(palette().color(QPalette::Base));
    }
    painter->fillRect(options.rect, background);

    QTreeView::drawRow(painter, options, index);
}

void PropertyEditor::blockCollapseAll()
{
    blockCollapse = true;
}

void PropertyEditor::buildUp(PropertyModel::PropertyList&& props, bool _checkDocument)
{
    checkDocument = _checkDocument;

    if (committing) {
        Base::Console().warning(
            "While committing the data to the property the selection has changed.\n"
        );
        delaybuild = true;
        return;
    }

    // Do not close transaction here, because we are now doing incremental
    // update in PropertyModel::buildUp()
    //
    // closeTransaction();

    QModelIndex index = this->currentIndex();
    QStringList propertyPath = propertyModel->propertyPathFromIndex(index);
    if (!propertyPath.isEmpty()) {
        this->selectedProperty = propertyPath;
    }
    propertyModel->buildUp(props);
    viewport()->update();
    if (!this->selectedProperty.isEmpty()) {
        QModelIndex index = propertyModel->propertyIndexFromPath(this->selectedProperty);
        this->setCurrentIndex(index);
    }

    propList = std::move(props);
    propOwners.clear();
    for (auto& v : propList) {
        for (auto prop : v.second) {
            auto container = prop->getContainer();
            if (!container) {
                continue;
            }
            // Include document to get proper handling in PropertyView::slotDeleteDocument()
            if (checkDocument && container->isDerivedFrom<App::DocumentObject>()) {
                propOwners.insert(static_cast<App::DocumentObject*>(container)->getDocument());
            }
            propOwners.insert(container);
        }
    }

    switch (expansionMode) {
        case ExpansionMode::DefaultExpand:
            // take the current expansion state
            break;
        case ExpansionMode::AutoExpand:
            expandAll();
            break;
        case ExpansionMode::AutoCollapse:
            if (!blockCollapse) {
                collapseAll();
            }
            blockCollapse = false;
            break;
    }
}

void PropertyEditor::updateProperty(const App::Property& prop)
{
    // forward this to the model if the property is changed from outside
    if (!committing) {
        propertyModel->updateProperty(prop);
    }
    blockCollapseAll();
}

void PropertyEditor::setEditorMode(const QModelIndex& parent, int start, int end)
{
    int column = 1;
    for (int i = start; i <= end; i++) {
        QModelIndex item = propertyModel->index(i, column, parent);
        auto propItem = static_cast<PropertyItem*>(item.internalPointer());
        if (!PropertyView::showAll() && propItem && propItem->testStatus(App::Property::Hidden)) {
            setRowHidden(i, parent, true);
        }
    }
}

void PropertyEditor::removeProperty(const App::Property& prop)
{
    for (auto it = propList.begin(); it != propList.end(); ++it) {
        // find the given property in the list and remove it if it's there
        auto pos = std::ranges::find(it->second, &prop);
        if (pos != it->second.end()) {
            it->second.erase(pos);
            // if the last property of this name is removed then also remove the whole group
            if (it->second.empty()) {
                propList.erase(it);
            }
            propertyModel->removeProperty(prop);
            break;
        }
    }
    blockCollapseAll();
}

void PropertyEditor::renameProperty(const App::Property& prop)
{
    for (auto& it : propList) {
        // find the given property in the list and rename it if it's there
        auto pos = std::ranges::find(it.second, &prop);
        if (pos != it.second.end()) {
            propertyModel->renameProperty(prop);
            break;
        }
    }
    blockCollapseAll();
}

static bool movePossible(const App::SubObjectT& subObj, const App::Property* prop)
{
    App::DocumentObject* obj = subObj.getSubObject();
    if (obj == nullptr) {
        return false;
    }
    if (obj->getPropertyByName(prop->getName())) {
        FC_ERR(obj->getFullName() << " already has property " << prop->getName());
        return false;
    }
    return true;
}

static App::Document* propertyDocument(App::PropertyContainer* cont)
{
    if (auto* doc = freecad_cast<App::Document*>(cont)) {
        return doc;
    }
    if (auto* docObj = freecad_cast<App::DocumentObject*>(cont)) {
        return docObj->getDocument();
    }
    if (auto* vp = freecad_cast<Gui::ViewProviderDocumentObject*>(cont)) {
        return vp->getDocument()->getDocument();
    }
    return nullptr;
}

static void moveProperties(std::unordered_set<App::Property*>& props, QList<App::SubObjectT>& subObjects)
{
    if (subObjects.empty() || props.empty()) {
        return;
    }

    for (auto& prop : props) {
        if (std::ranges::any_of(subObjects, [&prop](const App::SubObjectT& subObj) {
                return !movePossible(subObj, prop);
            })) {
            return;
        }
    }

    int tid = 0;
    for (auto& prop : props) {
        auto* obj = freecad_cast<App::DocumentObject*>(prop->getContainer());
        if (!obj) {
            FC_ERR(
                "Cannot move property " << prop->getName()
                                        << " because its container is not a DocumentObject"
            );
            continue;
        }
        if (App::Document* doc = propertyDocument(prop->getContainer())) {
            tid = doc->openTransaction("Move Property");
        }
        obj->moveDynamicProperty(prop, subObjects[0].getObject());
    }
    App::GetApplication().commitTransaction(tid);
}

enum MenuAction
{
    MA_AutoCollapse,
    MA_AutoExpand,
    MA_ExpandToDefault,
    MA_DefaultExpand,
    MA_CollapseAll,
    MA_ExpandAll,
    MA_ShowHidden,
    MA_Expression,
    MA_RemoveProp,
    MA_RenameProp,
    MA_AddProp,
    MA_MoveProp,
    MA_EditPropTooltip,
    MA_EditPropGroup,
    MA_ShowPropUses,
    MA_Transient,
    MA_Output,
    MA_Input,
    MA_NoRecompute,
    MA_ReadOnly,
    MA_Hidden,
    MA_Touched,
    MA_EvalOnRestore,
    MA_CopyOnChange,
    MA_Copy,
};

void PropertyEditor::setFirstLevelExpanded(bool doExpand)
{
    if (!propertyModel) {
        return;
    }

    std::function<void(const QModelIndex&, bool)> setExpanded = [&](const QModelIndex& index,
                                                                    bool doExpand) {
        if (!index.isValid()) {
            return;
        }

        auto* item = static_cast<PropertyItem*>(index.internalPointer());
        if (!item || item->childCount() <= 0) {
            return;
        }

        if (doExpand) {
            expand(index);
        }
        else {
            collapse(index);
        }

        for (int row = 0; row < propertyModel->rowCount(index); ++row) {
            setExpanded(propertyModel->index(row, 0, index), false);
        }
    };

    const QModelIndex root = QModelIndex();
    for (int row = 0; row < propertyModel->rowCount(root); ++row) {
        setExpanded(propertyModel->index(row, 0, root), doExpand);
    }
}

void PropertyEditor::expandToDefault()
{
    setFirstLevelExpanded(true);
}

void PropertyEditor::collapseAll()
{
    setFirstLevelExpanded(false);
}

QMenu* PropertyEditor::setupExpansionSubmenu(QWidget* parent)
{
    auto* expandMenu = new QMenu(tr("Expand/Collapse Properties"), parent);

    QAction* expandToDefault = expandMenu->addAction(tr("Expand to Default"));
    expandToDefault->setData(QVariant(MA_ExpandToDefault));
    QAction* expandAll = expandMenu->addAction(tr("Expand All"));
    expandAll->setData(QVariant(MA_ExpandAll));
    QAction* collapseAll = expandMenu->addAction(tr("Collapse All"));
    collapseAll->setData(QVariant(MA_CollapseAll));

    auto* group = new QActionGroup(expandMenu);
    group->setExclusive(true);

    QAction* defaultExpand = expandMenu->addAction(tr("Default Expand"));
    defaultExpand->setData(QVariant(MA_DefaultExpand));

    QAction* autoExpand = expandMenu->addAction(tr("Auto Expand"));
    autoExpand->setData(QVariant(MA_AutoExpand));

    QAction* autoCollapse = expandMenu->addAction(tr("Auto Collapse"));
    autoCollapse->setData(QVariant(MA_AutoCollapse));

    for (QAction* action : {defaultExpand, autoExpand, autoCollapse}) {
        action->setCheckable(true);
        group->addAction(action);
    }

    switch (expansionMode) {
        case ExpansionMode::DefaultExpand:
            defaultExpand->setChecked(true);
            break;
        case ExpansionMode::AutoExpand:
            autoExpand->setChecked(true);
            break;
        case ExpansionMode::AutoCollapse:
            autoCollapse->setChecked(true);
            break;
    }

    return expandMenu;
}

static App::PropertyContainer* getSelectedPropertyContainer()
{
    auto sels = Gui::Selection().getSelection("*");
    if (sels.size() == 1) {
        return sels[0].pObject;
    }
    std::vector<Gui::Document*> docs = Gui::TreeWidget::getSelectedDocuments();
    if (docs.size() == 1) {
        return docs[0]->getDocument();
    }
    return nullptr;
}

std::unordered_set<App::Property*> PropertyEditor::acquireSelectedProperties() const
{
    std::unordered_set<App::Property*> props;
    const auto indexes = selectedIndexes();
    for (const auto& index : indexes) {
        auto item = static_cast<PropertyItem*>(index.internalPointer());
        if (item->isSeparator()) {
            continue;
        }
        for (auto parent = item; parent; parent = parent->parent()) {
            const auto& ps = parent->getPropertyData();
            if (!ps.empty()) {
                props.insert(ps.begin(), ps.end());
                break;
            }
        }
        if (index.column() > 0) {
            continue;
        }
    }
    return props;
}

void PropertyEditor::removeProperties(const std::unordered_set<App::Property*>& props)
{
    int tid = 0;
    for (auto prop : props) {
        try {
            if (App::Document* doc = propertyDocument(prop->getContainer())) {
                tid = doc->openTransaction("Remove property");
            }
            prop->getContainer()->removeDynamicProperty(prop->getName());
        }
        catch (Base::Exception& e) {
            App::GetApplication().abortTransaction(tid);
            e.reportException();
        }
    }
    App::GetApplication().commitTransaction(tid);
}

static inline std::string indent(int level)
{
    return std::string(2 * level, ' ');
}

void PropertyEditor::getPropUsesObj(
    int level,
    const App::DocumentObject* obj,
    const std::set<App::ObjectIdentifier>& ids,
    QString& content
) const
{
    content += indent(level);
    content += tr("object %1 (%2):\n")
                   .arg(QString::fromUtf8(obj->getNameInDocument()))
                   .arg(QString::fromUtf8(obj->Label.getValue()));


    for (const auto& id : ids) {
        content += indent(level + 1);
        content += tr("property %1\n").arg(QString::fromStdString(id.toString()));
    }
}

void PropertyEditor::getPropUsesDoc(
    int level,
    const App::Document* doc,
    const std::set<App::ObjectIdentifier>& ids,
    QString& content
) const
{
    content += indent(level);
    content += tr("document %1:\n").arg(QString::fromUtf8(doc->getName()));

    std::map<App::DocumentObject*, std::set<App::ObjectIdentifier>> objToIds;
    for (const auto& id : ids) {
        if (auto obj = id.getDocumentObject()) {
            objToIds[obj].insert(id);
        }
    }


    for (const auto& [obj, objIds] : objToIds) {
        getPropUsesObj(level + 1, obj, objIds, content);
    }
}

QString PropertyEditor::getPropUses(App::Property* prop) const
{
    QString content;

    std::set<App::ObjectIdentifier> uses = App::DocumentObject::getPropertyUses(prop);
    auto* obj = freecad_cast<App::DocumentObject*>(prop->getContainer());
    if (obj == nullptr) {
        return content;
    }

    content += tr("The property %1 in object %2 (%3) in document %4 is referenced by:")
                   .arg(QString::fromUtf8(prop->getName()))
                   .arg(QString::fromUtf8(obj->getNameInDocument()))
                   .arg(QString::fromUtf8(obj->Label.getValue()))
                   .arg(QString::fromUtf8(obj->getDocument()->getName()));
    content += "\n";

    std::map<App::Document*, std::set<App::ObjectIdentifier>> docToIds;
    for (const auto& id : uses) {
        if (auto doc = id.getDocument()) {
            docToIds[doc].insert(id);
        }
    }

    if (docToIds.empty()) {
        content += indent(1);
        content += tr("(No references found.)");
        return content;
    }

    for (const auto& [doc, objs] : docToIds) {
        getPropUsesDoc(1, doc, objs, content);
    }

    return content;
}

constexpr int WidthPropUsesDialog = 800;
constexpr int HeightPropUsesDialog = 600;

void PropertyEditor::reportPropUses(App::Property* prop) const
{
    auto* dialog = new QDialog(Gui::getMainWindow());
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setWindowTitle(tr("Property Uses"));
    dialog->resize(WidthPropUsesDialog, HeightPropUsesDialog);

    auto* layout = new QVBoxLayout(dialog);

    auto* textBrowser = new QTextBrowser(dialog);
    textBrowser->setReadOnly(true);
    textBrowser->setPlainText(getPropUses(prop));

    auto* buttonBox = new QDialogButtonBox(QDialogButtonBox::Close, dialog);
    QObject::connect(buttonBox, &QDialogButtonBox::rejected, dialog, &QDialog::close);

    layout->addWidget(textBrowser);
    layout->addWidget(buttonBox);
    dialog->setLayout(layout);
    dialog->show();
}

void PropertyEditor::contextMenuEvent(QContextMenuEvent*)
{
    QMenu menu;
    menu.setToolTipsVisible(true);
    auto contextIndex = currentIndex();

    std::unordered_set<App::Property*> props = acquireSelectedProperties();

    // copy value to clipboard
    if (props.size() == 1) {
        const QVariant valueToCopy = contextIndex.data(Qt::DisplayRole);
        if (valueToCopy.isValid()) {
            QAction* copyAction = menu.addAction(tr("Copy"));
            copyAction->setData(QVariant(MA_Copy));
            menu.addSeparator();
        }
    }

    // add property
    if (getSelectedPropertyContainer()) {
        menu.addAction(tr("Add Property"))->setData(QVariant(MA_AddProp));
    }

    // rename property group
    if (!props.empty() && std::all_of(props.begin(), props.end(), [](auto prop) {
            return prop->testStatus(App::Property::PropDynamic);
        })) {
        QAction* renameGroupAction = menu.addAction(tr("Rename Property Group"));
        renameGroupAction->setData(QVariant(MA_EditPropGroup));

        // Check if any property name starts with its group name
        bool hasGroupPrefix = std::any_of(props.begin(), props.end(), [](auto prop) {
            return boost::starts_with(prop->getName(), prop->getGroup());
        });

        if (hasGroupPrefix) {
            renameGroupAction->setEnabled(false);
            renameGroupAction
                ->setToolTip(tr("Cannot rename group: one or more properties have names that start with the group name"));
        }
    }

    // rename property
    if (props.size() == 1) {
        auto prop = *props.begin();
        if (prop->testStatus(App::Property::PropDynamic)
            && !prop->testStatus(App::Property::LockDynamic)) {
            menu.addAction(tr("Rename Property"))->setData(QVariant(MA_RenameProp));
            menu.addAction(tr("Edit Property Tooltip"))->setData(QVariant(MA_EditPropTooltip));
        }
    }

    // remove property
    bool canRemove = !props.empty();
    unsigned long propType = 0;
    unsigned long propStatus = 0xffffffff;
    for (auto prop : props) {
        propType |= prop->getType();
        propStatus &= prop->getStatus();
        if (!prop->testStatus(App::Property::PropDynamic)
            || prop->testStatus(App::Property::LockDynamic)) {
            canRemove = false;
        }
    }
    if (canRemove) {
        menu.addAction(tr("Delete Property"))->setData(QVariant(MA_RemoveProp));
    }

    // show property uses
    if (props.size() == 1 && App::DocumentObject::canPropBeReferenced(*props.begin())) {
        menu.addAction(tr("Property Uses"))->setData(QVariant(MA_ShowPropUses));
    }

    auto canBeMoved = [](const App::Property* prop) {
        auto* obj = freecad_cast<App::DocumentObject*>(prop->getContainer());
        return obj && prop->testStatus(App::Property::PropDynamic)
            && !prop->testStatus(App::Property::LockDynamic);
    };

    if (props.size() > 0 && std::ranges::all_of(props, canBeMoved)) {
        menu.addAction(tr("Move Property"))->setData(QVariant(MA_MoveProp));
    }

    // add a separator between adding/removing properties and the rest
    menu.addSeparator();

    QMenu* expandMenu = setupExpansionSubmenu(&menu);
    menu.addMenu(expandMenu);

    // show all
    QAction* showHidden = menu.addAction(tr("Show Hidden"));
    showHidden->setCheckable(true);
    showHidden->setChecked(PropertyView::showAll());
    showHidden->setData(QVariant(MA_ShowHidden));

    menu.addSeparator();

    // expression
    if (props.size() == 1) {
        auto item = static_cast<PropertyItem*>(contextIndex.internalPointer());
        auto prop = *props.begin();
        if (item->isBound() && !prop->isDerivedFrom<App::PropertyExpressionEngine>()
            && !prop->isReadOnly() && !prop->testStatus(App::Property::Immutable)
            && !(prop->getType() & App::Prop_ReadOnly)) {
            contextIndex = propertyModel->buddy(contextIndex);
            setCurrentIndex(contextIndex);
            // menu.addSeparator();
            menu.addAction(tr("Expression"))->setData(QVariant(MA_Expression));
        }
    }

    // the various flags
    if (!props.empty()) {
        menu.addSeparator();

        // the subMenu is allocated on the heap but managed by menu.
        auto subMenu = new QMenu(QStringLiteral("Status"), &menu);

        QAction* action;
        QString text;
#define _ACTION_SETUP(_name) \
    do { \
        text = tr(#_name); \
        action = subMenu->addAction(text); \
        action->setData(QVariant(MA_##_name)); \
        action->setCheckable(true); \
        if (propStatus & (1 << App::Property::_name)) \
            action->setChecked(true); \
    } while (0)
#define ACTION_SETUP(_name) \
    do { \
        _ACTION_SETUP(_name); \
        if (propType & App::Prop_##_name) { \
            action->setText(text + QStringLiteral(" *")); \
            action->setChecked(true); \
        } \
    } while (0)

        ACTION_SETUP(Hidden);
        ACTION_SETUP(Output);
        ACTION_SETUP(Input);
        ACTION_SETUP(NoRecompute);
        ACTION_SETUP(ReadOnly);
        ACTION_SETUP(Transient);
        _ACTION_SETUP(Touched);
        _ACTION_SETUP(EvalOnRestore);
        _ACTION_SETUP(CopyOnChange);

        menu.addMenu(subMenu);
    }

    auto action = menu.exec(QCursor::pos());
    if (!action) {
        return;
    }

    switch (action->data().toInt()) {
        case MA_ExpandToDefault:
            expandToDefault();
            return;
        case MA_CollapseAll:
            collapseAll();
            return;
        case MA_ExpandAll:
            expandAll();
            return;
        case MA_DefaultExpand:
            action->setChecked(true);
            expansionMode = ExpansionMode::DefaultExpand;
            return;
        case MA_AutoCollapse:
            action->setChecked(true);
            expansionMode = ExpansionMode::AutoCollapse;
            collapseAll();
            return;
        case MA_AutoExpand:
            action->setChecked(true);
            expansionMode = ExpansionMode::AutoExpand;
            expandAll();
            return;
        case MA_ShowHidden:
            PropertyView::setShowAll(action->isChecked());
            return;
        case MA_Copy: {
            const QVariant valueToCopy = contextIndex.data(Qt::DisplayRole);
            if (valueToCopy.isValid()) {
                auto* clipboard = QApplication::clipboard();
                clipboard->setText(valueToCopy.toString());
            }
            return;
        }
#define ACTION_CHECK(_name) \
    case MA_##_name: \
        for (auto prop : props) \
            prop->setStatus(App::Property::_name, action->isChecked()); \
        break
            ACTION_CHECK(Transient);
            ACTION_CHECK(ReadOnly);
            ACTION_CHECK(Output);
            ACTION_CHECK(Input);
            ACTION_CHECK(Hidden);
            ACTION_CHECK(EvalOnRestore);
            ACTION_CHECK(CopyOnChange);
        case MA_Touched:
            for (auto prop : props) {
                if (action->isChecked()) {
                    prop->touch();
                }
                else {
                    prop->purgeTouched();
                }
            }
            break;
        case MA_Expression:
            if (contextIndex == currentIndex()) {
                Base::FlagToggler<> flag(binding);
                closeEditor();
                openEditor(contextIndex);
            }
            break;
        case MA_AddProp: {
            App::PropertyContainer* container = getSelectedPropertyContainer();
            if (!container) {
                return;
            }
            int tid = 0;
            if (App::Document* doc = propertyDocument(container)) {
                tid = doc->openTransaction("Add property");
            }
            Gui::Dialog::DlgAddProperty dlg(Gui::getMainWindow(), container);
            dlg.exec();

            App::GetApplication().commitTransaction(tid);
            return;
        }
        case MA_EditPropTooltip: {
            if (props.size() != 1) {
                break;
            }

            App::Property* prop = *props.begin();
            if (!prop->testStatus(App::Property::PropDynamic)
                || prop->testStatus(App::Property::LockDynamic)) {
                break;
            }

            bool ok = false;
            const QString currentTooltip = QString::fromUtf8(prop->getDocumentation());
            QString newTooltip = QInputDialog::getMultiLineText(
                Gui::getMainWindow(),
                tr("Edit Property Tooltip"),
                tr("Tooltip"),
                currentTooltip,
                &ok
            );
            if (!ok || newTooltip == currentTooltip) {
                break;
            }

            prop->getContainer()
                ->changeDynamicProperty(prop, prop->getGroup(), newTooltip.toUtf8().constData());
            break;
        }
        case MA_RenameProp: {
            if (props.size() != 1) {
                break;
            }

            App::Property* prop = *props.begin();
            if (!prop->testStatus(App::Property::PropDynamic)
                || prop->testStatus(App::Property::LockDynamic)) {
                break;
            }
            int tid = 0;
            if (App::Document* doc = propertyDocument(prop->getContainer())) {
                tid = doc->openTransaction("Rename property");
            }
            const char* oldName = prop->getName();
            QString res = QInputDialog::getText(
                Gui::getMainWindow(),
                tr("Rename Property"),
                tr("Property name"),
                QLineEdit::Normal,
                QString::fromUtf8(oldName)
            );
            if (res.isEmpty()) {
                break;
            }

            std::string newName = res.toUtf8().constData();
            try {
                prop->getContainer()->renameDynamicProperty(prop, newName.c_str());
            }
            catch (Base::Exception& e) {
                App::GetApplication().abortTransaction(tid);
                e.reportException();
                break;
            }
            App::GetApplication().commitTransaction(tid);
            break;
        }
        case MA_EditPropGroup: {
            // This operation is not undoable yet.
            const char* groupName = (*props.begin())->getGroup();
            if (!groupName) {
                groupName = "Base";
            }

            QInputDialog dialog(Gui::getMainWindow());
            dialog.setInputMode(QInputDialog::TextInput);
            dialog.setWindowTitle(tr("Rename Property Group"));
            dialog.setLabelText(tr("Group name:"));
            dialog.setTextValue(QString::fromUtf8(groupName));

            if (auto* lineEdit = dialog.findChild<QLineEdit*>()) {
                QStringList groups;
                if (auto* container = (*props.begin())->getContainer()) {
                    std::vector<App::Property*> properties;
                    container->getPropertyList(properties);
                    for (auto* property : properties) {
                        const char* group = property ? property->getGroup() : nullptr;
                        if (!group || !*group) {
                            continue;
                        }
                        const QString groupName = QString::fromUtf8(group);
                        if (!groups.contains(groupName)) {
                            groups.push_back(groupName);
                        }
                    }
                }
                if (!groups.isEmpty()) {
                    auto* completer = new QCompleter(groups, lineEdit);
                    completer->setCaseSensitivity(Qt::CaseInsensitive);
                    completer->setCompletionMode(QCompleter::PopupCompletion);
                    lineEdit->setCompleter(completer);
                    connect(
                        completer,
                        qOverload<const QString&>(&QCompleter::activated),
                        &dialog,
                        &QDialog::accept,
                        Qt::QueuedConnection
                    );
                }
            }

            if (dialog.exec() == QDialog::Accepted) {
                QString res = dialog.textValue().trimmed();
                if (res.isEmpty()) {
                    return;
                }
                std::string group = res.toUtf8().constData();
                for (auto prop : props) {
                    prop->getContainer()->changeDynamicProperty(prop, group.c_str(), nullptr);
                }
                buildUp(PropertyModel::PropertyList(propList), checkDocument);
            }
            return;
        }
        case MA_RemoveProp: {
            removeProperties(props);
            break;
        }
        case MA_ShowPropUses: {
            if (props.size() != 1) {
                break;
            }
            reportPropUses(*props.begin());
            break;
        }
        case MA_MoveProp: {
            Gui::Dialog::DlgDocumentObject dlg(Gui::getMainWindow());
            App::Property* prop = *props.begin();
            auto* obj = freecad_cast<App::DocumentObject*>(prop->getContainer());
            dlg.init(obj);
            if (dlg.exec() == QDialog::Rejected) {
                break;
            }
            QList<App::SubObjectT> subObjects = dlg.currentSubObjects();
            moveProperties(props, subObjects);
            break;
        }
        default:
            break;
    }
}


bool PropertyEditor::eventFilter(QObject* object, QEvent* event)
{
    if (object == viewport()) {
        QMouseEvent* mouse_event = dynamic_cast<QMouseEvent*>(event);
        if (mouse_event) {
            if (mouse_event->type() == QEvent::MouseMove) {
                if (dragInProgress) {  // apply dragging
                    QHeaderView* header_view = header();
                    int delta = mouse_event->pos().x() - dragPreviousPos;
                    dragPreviousPos = mouse_event->pos().x();
                    // using minimal size = dragSensibility * 2 to prevent collapsing
                    header_view->resizeSection(
                        dragSection,
                        qMax(dragSensibility * 2, header_view->sectionSize(dragSection) + delta)
                    );
                    return true;
                }
                else {  // set mouse cursor shape
                    if (indexResizable(mouse_event->pos()).isValid()) {
                        viewport()->setCursor(Qt::SplitHCursor);
                    }
                    else {
                        viewport()->setCursor(QCursor());
                    }
                }
            }
            else if (
                mouse_event->type() == QEvent::MouseButtonPress
                && mouse_event->button() == Qt::LeftButton && !dragInProgress
            ) {
                if (indexResizable(mouse_event->pos()).isValid()) {
                    dragInProgress = true;
                    dragPreviousPos = mouse_event->position().toPoint().x();
                    dragSection = indexResizable(mouse_event->pos()).column();
                    return true;
                }
            }
            else if (
                mouse_event->type() == QEvent::MouseButtonRelease
                && mouse_event->button() == Qt::LeftButton && dragInProgress
            ) {
                dragInProgress = false;

                auto hGrp = App::GetApplication().GetParameterGroupByPath(
                    "User parameter:BaseApp/Preferences/DockWindows/PropertyView"
                );
                hGrp->SetInt("FirstColumnSize", header()->sectionSize(0));
                return true;
            }
        }
    }
    return false;
}

QModelIndex PropertyEditor::indexResizable(QPoint mouse_pos)
{
    QModelIndex index = indexAt(mouse_pos - QPoint(dragSensibility + 1, 0));
    if (index.isValid()) {
        if (qAbs(visualRect(index).right() - mouse_pos.x()) < dragSensibility
            && header()->sectionResizeMode(index.column()) == QHeaderView::Interactive) {
            return index;
        }
    }
    return QModelIndex();
}

#include "moc_PropertyEditor.cpp"
