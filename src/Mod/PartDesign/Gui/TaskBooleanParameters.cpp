// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2013 Jan Rheinländer                                    *
 *                                   <jrheinlaender@users.sourceforge.net> *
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


#include <BOPTools_AlgoTools.hxx>
#include <QAction>
#include <QApplication>
#include <QKeyEvent>
#include <QMessageBox>
#include <QSignalBlocker>
#include <algorithm>


#include <App/Document.h>
#include <App/DocumentObject.h>
#include <App/Link.h>
#include <Gui/Application.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Command.h>
#include <Gui/Selection/Selection.h>
#include <Gui/Tools.h>
#include <Gui/ViewProvider.h>
#include <Mod/Part/App/PartFeature.h>
#include <Mod/Part/Gui/BooleanToolSelection.h>
#include <Mod/PartDesign/App/Body.h>
#include <Mod/PartDesign/App/FeatureBoolean.h>

#include "ui_TaskBooleanParameters.h"
#include "ReferenceSelection.h"
#include "TaskBooleanParameters.h"


using namespace PartDesignGui;
using namespace Gui;

/* TRANSLATOR PartDesignGui::TaskBooleanParameters */

App::SubObjectT PartDesignGui::getBooleanSelection(App::DocumentObject* object, const char* subname)
{
    if (!object) {
        return {};
    }
    if (auto occurrence = PartGui::getBooleanArrayOccurrence(object, subname);
        occurrence.getObject()) {
        return occurrence;
    }
    const auto path = object->getSubObjectList(subname);
    const auto link = std::ranges::find_if(path, [](const App::DocumentObject* item) {
        return item->isDerivedFrom<App::Link>();
    });
    // Keep the placement of the first link instance, including whole arrays.
    if (link != path.end()) {
        return *link;
    }
    if (auto* element = freecad_cast<App::LinkElement*>(path.back())) {
        return freecad_cast<App::Link*>(
            element->getDocument()->getObjectByID(element->_LinkOwner.getValue())
        );
    }
    return path.back();
}

App::SubObjectT PartDesignGui::getBooleanTool(
    const App::SubObjectT& selection,
    const PartDesign::Body* body
)
{
    auto* object = selection.getObject();
    if (!object || !body || object->getDocument() != body->getDocument()) {
        return {};
    }
    if (selection.hasSubObject()) {
        return selection;
    }
    if (!object->isDerivedFrom<App::Link>()) {
        if (auto* owner = PartDesign::Body::findBodyOf(object)) {
            object = owner;
        }
    }
    return object == body ? nullptr : object;
}

bool PartDesignGui::isSolidBooleanTool(const App::SubObjectT& tool)
{
    if (!tool.getObject()) {
        return false;
    }
    const auto shape = PartGui::getBooleanOperandShape(tool);
    return !shape.IsNull() && BOPTools_AlgoTools::Dimension(shape) == 3;
}

namespace
{
class BooleanToolSelection: public Gui::SelectionGate
{
public:
    explicit BooleanToolSelection(PartDesign::Boolean* boolean)
        : boolean(boolean)
    {}

    bool allow(App::Document*, App::DocumentObject* object, const char* subname) override
    {
        if (!boolean) {
            return false;
        }

        const auto tool
            = getBooleanTool(getBooleanSelection(object, subname), boolean->getFeatureBody());
        if (!isSolidBooleanTool(tool) || !boolean->testIfLinkDAGCompatible(tool.getObject())) {
            notAllowedReason = QT_TR_NOOP("Select a solid tool that does not depend on the Boolean.");
            return false;
        }

        return true;
    }

private:
    PartDesign::Boolean* boolean;
};

}  // namespace

TaskBooleanParameters::TaskBooleanParameters(ViewProviderBoolean* BooleanView, QWidget* parent)
    : TaskBox(Gui::BitmapFactory().pixmap("PartDesign_Boolean"), tr("Boolean Parameters"), true, parent)
    , Gui::SelectionObserver(true, Gui::ResolveMode::NoResolve)
    , ui(new Ui_TaskBooleanParameters)
    , BooleanView(BooleanView)
{
    selectionMode = none;

    // we need a separate container widget to add all controls to
    proxy = new QWidget(this);
    ui->setupUi(proxy);
    QMetaObject::connectSlotsByName(this);

    // clang-format off
    connect(ui->buttonBodyAdd, &QToolButton::toggled,
            this, &TaskBooleanParameters::onButtonBodyAdd);
    connect(ui->buttonBodyRemove, &QToolButton::toggled,
            this, &TaskBooleanParameters::onButtonBodyRemove);
    connect(ui->comboType, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskBooleanParameters::onTypeChanged);
    // clang-format on

    this->groupLayout()->addWidget(proxy);

    PartDesign::Boolean* pcBoolean = BooleanView->getObject<PartDesign::Boolean>();
    for (const auto* tool : pcBoolean->Group.getValues()) {
        addToolItem(*tool);
    }

    // Create context menu
    QAction* action = new QAction(tr("Remove"), this);
    action->setShortcut(Gui::QtTools::deleteKeySequence());
    action->setShortcutContext(Qt::WidgetWithChildrenShortcut);

    // display shortcut behind the context menu entry
    action->setShortcutVisibleInContextMenu(true);

    ui->listWidgetBodies->addAction(action);
    connect(action, &QAction::triggered, this, [this] {
        removeTools(ui->listWidgetBodies->selectedItems());
    });
    ui->listWidgetBodies->setContextMenuPolicy(Qt::ActionsContextMenu);
    ui->listWidgetBodies->installEventFilter(this);

    int index = pcBoolean->Type.getValue();
    ui->comboType->setCurrentIndex(index);
}

void TaskBooleanParameters::onSelectionChanged(const Gui::SelectionChanges& msg)
{
    if (selectionMode == none || msg.Type != Gui::SelectionChanges::AddSelection) {
        return;
    }

    auto* boolean = BooleanView->getObject<PartDesign::Boolean>();
    auto* picked = msg.Object.getObject();
    if (!picked || picked->getDocument() != boolean->getDocument()) {
        return;
    }

    const auto selection = getBooleanSelection(picked, msg.Object.getSubName().c_str());
    const auto& currentTools = boolean->Group.getValues();
    auto* tool = selection.getObject();

    // The selection gate validates new tools. Removal only needs to match a listed operand.
    if (selection.hasSubObject()) {
        const auto existing = std::ranges::find_if(currentTools, [&selection](const auto* entry) {
            return PartGui::matchesBooleanOccurrence(entry, selection);
        });
        if (existing != currentTools.end()) {
            tool = *existing;
        }
        else if (selectionMode == bodyAdd) {
            tool = PartGui::makeBooleanOperand(selection);
        }
        else {
            return;
        }
    }
    else if (selectionMode == bodyAdd || std::ranges::find(currentTools, tool) == currentTools.end()) {
        tool = getBooleanTool(selection, boolean->getFeatureBody()).getObject();
    }
    if (!tool) {
        return;
    }

    if (selectionMode == bodyAdd) {
        if (std::ranges::find(currentTools, tool) != currentTools.end()) {
            return;
        }
        const bool firstTool = currentTools.empty();
        boolean->addObjects({tool});
        addToolItem(*tool);
        boolean->getDocument()->recomputeFeature(boolean);
        ui->buttonBodyAdd->setChecked(false);
        auto* guiDocument = BooleanView->getDocument();
        guiDocument->setHide(tool->getNameInDocument());
        if (firstTool) {
            if (auto* base = boolean->BaseFeature.getValue()) {
                guiDocument->setHide(base->getNameInDocument());
            }
        }
        return;
    }

    const auto name = QString::fromUtf8(tool->getNameInDocument());
    for (int row = 0; row < ui->listWidgetBodies->count(); ++row) {
        auto* item = ui->listWidgetBodies->item(row);
        if (item->data(Qt::UserRole).toString() == name) {
            ui->buttonBodyRemove->setChecked(false);
            removeTools({item});
            return;
        }
    }
}

void TaskBooleanParameters::onButtonBodyAdd(bool checked)
{
    if (checked) {
        ui->buttonBodyRemove->setChecked(false);
        PartDesign::Boolean* pcBoolean = BooleanView->getObject<PartDesign::Boolean>();
        Gui::Document* doc = BooleanView->getDocument();
        BooleanView->hide();
        if (pcBoolean->Group.getValues().empty() && pcBoolean->BaseFeature.getValue()) {
            doc->setHide(pcBoolean->BaseFeature.getValue()->getNameInDocument());
        }
        selectionMode = bodyAdd;
        Gui::Selection().clearSelection();
        Gui::Selection().addSelectionGate(
            new BooleanToolSelection(pcBoolean),
            Gui::ResolveMode::NoResolve
        );
    }
    else {
        exitSelectionMode();
    }
}

void TaskBooleanParameters::onButtonBodyRemove(bool checked)
{
    if (checked) {
        ui->buttonBodyAdd->setChecked(false);
        BooleanView->show();
        selectionMode = bodyRemove;
        Gui::Selection().clearSelection();
    }
    else {
        exitSelectionMode();
    }
}

void TaskBooleanParameters::onTypeChanged(int index)
{
    PartDesign::Boolean* pcBoolean = BooleanView->getObject<PartDesign::Boolean>();

    pcBoolean->Type.setValue(index < 0 ? 0L : index);

    // Force UI update before starting heavy computation to show user's selection immediately
    QApplication::processEvents();

    pcBoolean->getDocument()->recomputeFeature(pcBoolean);
}

void TaskBooleanParameters::addToolItem(const App::DocumentObject& tool)
{
    auto* item = new QListWidgetItem(QString::fromUtf8(tool.Label.getValue()), ui->listWidgetBodies);
    item->setData(Qt::UserRole, QString::fromUtf8(tool.getNameInDocument()));
}

void TaskBooleanParameters::removeTools(const QList<QListWidgetItem*>& items)
{
    if (items.empty()) {
        return;
    }

    auto* boolean = BooleanView->getObject<PartDesign::Boolean>();
    auto* document = boolean->getDocument();
    auto* guiDocument = BooleanView->getDocument();
    std::vector<App::DocumentObject*> tools;
    for (auto* item : items) {
        const auto name = item->data(Qt::UserRole).toString().toUtf8();
        if (auto* tool = document->getObject(name.constData())) {
            tools.push_back(tool);
        }
        delete ui->listWidgetBodies->takeItem(ui->listWidgetBodies->row(item));
    }

    for (auto* tool : boolean->removeObjects(tools)) {
        guiDocument->setShow(tool->getNameInDocument());
    }
    document->recomputeFeature(boolean);
    if (boolean->Group.getValues().empty()) {
        if (auto* base = boolean->BaseFeature.getValue()) {
            guiDocument->setShow(base->getNameInDocument());
        }
        BooleanView->hide();
    }
}

TaskBooleanParameters::~TaskBooleanParameters()
{
    if (selectionMode == bodyAdd) {
        Gui::Selection().rmvSelectionGate();
    }
}

void TaskBooleanParameters::changeEvent(QEvent* e)
{
    TaskBox::changeEvent(e);
    if (e->type() == QEvent::LanguageChange) {
        const QSignalBlocker blocker(ui->comboType);
        int index = ui->comboType->currentIndex();
        ui->retranslateUi(proxy);
        ui->comboType->setCurrentIndex(index);
    }
}

bool TaskBooleanParameters::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == ui->listWidgetBodies
        && (event->type() == QEvent::ShortcutOverride || event->type() == QEvent::KeyPress)) {
        auto* keyEvent = static_cast<QKeyEvent*>(event);
        if (keyEvent->matches(Gui::QtTools::deleteKeySequence())) {
            event->accept();
            if (event->type() == QEvent::KeyPress) {
                removeTools(ui->listWidgetBodies->selectedItems());
            }
            return true;
        }
    }
    return TaskBox::eventFilter(watched, event);
}

void TaskBooleanParameters::exitSelectionMode()
{
    if (selectionMode == bodyAdd) {
        Gui::Selection().rmvSelectionGate();
    }
    selectionMode = none;
    BooleanView->show();
}

//**************************************************************************
//**************************************************************************
// TaskDialog
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

TaskDlgBooleanParameters::TaskDlgBooleanParameters(ViewProviderBoolean* BooleanView)
    : TaskDlgFeatureParameters(BooleanView)
    , BooleanView(BooleanView)
{
    assert(BooleanView);
    parameter = new TaskBooleanParameters(BooleanView);

    Content.push_back(parameter);
    Content.push_back(preview);
}

TaskDlgBooleanParameters::~TaskDlgBooleanParameters() = default;

//==== calls from the TaskView ===============================================================


void TaskDlgBooleanParameters::open()
{}

void TaskDlgBooleanParameters::clicked(int)
{}

bool TaskDlgBooleanParameters::accept()
{
    auto* obj = BooleanView->getObject<PartDesign::Boolean>();
    if (!obj || !obj->isAttachedToDocument()) {
        return false;
    }
    BooleanView->Visibility.setValue(true);

    try {
        const auto& tools = obj->Group.getValues();
        if (tools.empty()) {
            QMessageBox::warning(parameter, tr("Empty Tool List"), tr("The tool list cannot be empty"));
            return false;
        }
        FCMD_OBJ_CMD(obj, "setObjects(" << buildLinkListPythonStr(tools) << ")");
        FCMD_OBJ_CMD(obj, "Type = " << obj->Type.getValue());

        Gui::Command::doCommand(Gui::Command::Doc, "App.ActiveDocument.recompute()");
        Gui::Command::doCommand(Gui::Command::Gui, "Gui.activeDocument().resetEdit()");
        obj->getDocument()->commitTransaction();
    }
    catch (const Base::Exception& e) {
        obj->getDocument()->abortTransaction();
        QMessageBox::warning(
            parameter,
            tr("Boolean: Accept: Input error"),
            QCoreApplication::translate("Exception", e.what())
        );
        return false;
    }
    return true;
}

bool TaskDlgBooleanParameters::reject()
{
    // Show the bodies again
    PartDesign::Boolean* obj = BooleanView->getObject<PartDesign::Boolean>();
    Gui::Document* doc = Gui::Application::Instance->activeDocument();
    if (doc) {
        if (obj->BaseFeature.getValue()) {
            doc->setShow(obj->BaseFeature.getValue()->getNameInDocument());
            std::vector<App::DocumentObject*> bodies = obj->Group.getValues();
            for (auto body : bodies) {
                doc->setShow(body->getNameInDocument());
            }
        }
        // roll back the done things
        doc->abortCommand();
        Gui::Command::doCommand(Gui::Command::Gui, "Gui.activeDocument().resetEdit()");
    }

    return true;
}

#include "moc_TaskBooleanParameters.cpp"
