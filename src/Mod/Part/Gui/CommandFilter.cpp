// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2002 Jürgen Riegel <juergen.riegel@web.de>              *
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


#include <cassert>

#include <QAction>
#include <QApplication>

#include <fastsignals/connection.h>

#include <Gui/Action.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Command.h>
#include <Gui/MainWindow.h>
#include <Gui/Selection/Selection.h>
#include <Gui/View3DInventor.h>

//===============================================================================
// PartCmdSelectFilter (dropdown toolbar button for Vertex, Edge & Face Selection)
//===============================================================================

class PartCmdSelectFilter: public Gui::Command
{
public:
    /// The drop-down entries, in the order they are added in createAction()
    enum class Filter
    {
        Vertex = 0,
        Edge = 1,
        Face = 2,
        None = 3,
    };

    PartCmdSelectFilter();
    ~PartCmdSelectFilter() override = default;
    void languageChange() override;
    const char* className() const override
    {
        return "PartCmdSelectFilter";
    }

    /// Records the gate just installed by a Part filter command
    void rememberFilterGate(Filter filter);
    void forgetFilterGate();

    PartCmdSelectFilter(const PartCmdSelectFilter&) = delete;
    PartCmdSelectFilter(PartCmdSelectFilter&&) = delete;
    PartCmdSelectFilter& operator=(const PartCmdSelectFilter&) = delete;
    PartCmdSelectFilter& operator=(PartCmdSelectFilter&&) = delete;

protected:
    void activated(int iMsg) override;
    bool isActive() override;
    Gui::Action* createAction() override;

private:
    void updateButton();

    // The selection gate installed by one of the Part filter commands and the entry that
    // represents it. Any other gate change (e.g. a task dialog installing or removing its
    // own gate) invalidates it, so the button always reflects the active gate.
    const Gui::SelectionGate* filterGate {nullptr};
    Filter activeFilter {Filter::None};

    fastsignals::scoped_connection connectGateChanged;
};

PartCmdSelectFilter::PartCmdSelectFilter()
    : Command("Part_SelectFilter")
{
    sGroup = "Standard-View";
    sMenuText = QT_TR_NOOP("Selection Filter");
    sToolTipText = QT_TR_NOOP("Changes the selection filter");
    sStatusTip = sToolTipText;
    sWhatsThis = "Part_SelectFilter";
    sPixmap = "clear-selection";
    eType = Alter3DView;

    // A Part filter command records its gate only after installing it, so every change
    // signaled here makes the previously recorded gate stale.
    connectGateChanged = Gui::Selection().signalSelectionGateChanged.connect(
        [this](const Gui::SelectionGate* /*gate*/) { forgetFilterGate(); }
    );
}

void PartCmdSelectFilter::rememberFilterGate(Filter filter)
{
    filterGate = Gui::Selection().getSelectionGate(nullptr);
    activeFilter = filter;
    updateButton();
}

void PartCmdSelectFilter::forgetFilterGate()
{
    filterGate = nullptr;
    activeFilter = Filter::None;
    updateButton();
}

void PartCmdSelectFilter::updateButton()
{
    // The action is created lazily, when the command is first added to a toolbar
    auto pcAction = qobject_cast<Gui::ActionGroup*>(_pcAction);
    if (!pcAction) {
        return;
    }

    const bool filterActive = filterGate && filterGate == Gui::Selection().getSelectionGate(nullptr);
    const int index = static_cast<int>(filterActive ? activeFilter : Filter::None);
    const QList<QAction*> actions = pcAction->actions();
    assert(index < actions.size());

    // Like Gui::ActionGroup does for a chosen entry: clicking the button runs the entry
    // its icon and tooltip show
    QAction* entry = actions[index];
    pcAction->setIcon(entry->icon());
    pcAction->action()->setToolTip(entry->toolTip());
    pcAction->setProperty("defaultAction", QVariant(index));
}

void PartCmdSelectFilter::activated(int iMsg)
{
    Gui::CommandManager& rcCmdMgr = Gui::Application::Instance->commandManager();
    switch (static_cast<Filter>(iMsg)) {
        case Filter::Vertex:
            rcCmdMgr.runCommandByName("Part_VertexSelection");
            break;
        case Filter::Edge:
            rcCmdMgr.runCommandByName("Part_EdgeSelection");
            break;
        case Filter::Face:
            rcCmdMgr.runCommandByName("Part_FaceSelection");
            break;
        case Filter::None:
            rcCmdMgr.runCommandByName("Part_RemoveSelectionGate");
            break;
    }

    // Gui::ActionGroup already shows the chosen entry; correct it in case the command
    // did not run (e.g. because it is inactive)
    updateButton();
}

Gui::Action* PartCmdSelectFilter::createAction()
{
    auto pcAction = new Gui::ActionGroup(this, Gui::getMainWindow());
    pcAction->setDropDownMenu(true);
    applyCommandData(this->className(), pcAction);

    QAction* cmd0 = pcAction->addAction(QString());
    cmd0->setIcon(Gui::BitmapFactory().iconFromTheme("vertex-selection"));
    cmd0->setShortcut(QKeySequence(QStringLiteral("X,S")));
    QAction* cmd1 = pcAction->addAction(QString());
    cmd1->setIcon(Gui::BitmapFactory().iconFromTheme("edge-selection"));
    cmd1->setShortcut(QKeySequence(QStringLiteral("E,S")));
    QAction* cmd2 = pcAction->addAction(QString());
    cmd2->setIcon(Gui::BitmapFactory().iconFromTheme("face-selection"));
    cmd2->setShortcut(QKeySequence(QStringLiteral("F,S")));
    QAction* cmd3 = pcAction->addAction(QString());
    cmd3->setIcon(Gui::BitmapFactory().iconFromTheme("clear-selection"));
    cmd3->setShortcut(QKeySequence(QStringLiteral("C,S")));

    _pcAction = pcAction;
    // Also sets the icon, tooltip and default action from the active filter
    languageChange();

    return pcAction;
}

void PartCmdSelectFilter::languageChange()
{
    Command::languageChange();

    if (!_pcAction) {
        return;
    }

    Gui::CommandManager& rcCmdMgr = Gui::Application::Instance->commandManager();

    auto pcAction = qobject_cast<Gui::ActionGroup*>(_pcAction);
    QList<QAction*> act = pcAction->actions();

    Gui::Command* vertexSelection = rcCmdMgr.getCommandByName("Part_VertexSelection");
    if (vertexSelection) {
        QAction* cmd0 = act[0];
        cmd0->setText(
            QApplication::translate("PartCmdVertexSelection", vertexSelection->getMenuText())
        );
        cmd0->setToolTip(Gui::Action::createToolTip(cmd0, vertexSelection));
        cmd0->setStatusTip(
            QApplication::translate("PartCmdVertexSelection", vertexSelection->getStatusTip())
        );
    }

    Gui::Command* edgeSelection = rcCmdMgr.getCommandByName("Part_EdgeSelection");
    if (edgeSelection) {
        QAction* cmd1 = act[1];
        cmd1->setText(QApplication::translate("PartCmdEdgeSelection", edgeSelection->getMenuText()));
        cmd1->setToolTip(Gui::Action::createToolTip(cmd1, edgeSelection));
        cmd1->setStatusTip(
            QApplication::translate("PartCmdEdgeSelection", edgeSelection->getStatusTip())
        );
    }

    Gui::Command* faceSelection = rcCmdMgr.getCommandByName("Part_FaceSelection");
    if (faceSelection) {
        QAction* cmd1 = act[2];
        cmd1->setText(QApplication::translate("PartCmdFaceSelection", faceSelection->getMenuText()));
        cmd1->setToolTip(Gui::Action::createToolTip(cmd1, faceSelection));
        cmd1->setStatusTip(
            QApplication::translate("PartCmdFaceSelection", faceSelection->getStatusTip())
        );
    }

    Gui::Command* removeSelection = rcCmdMgr.getCommandByName("Part_RemoveSelectionGate");
    if (removeSelection) {
        QAction* cmd2 = act[3];
        cmd2->setText(
            QApplication::translate("PartCmdRemoveSelectionGate", removeSelection->getMenuText())
        );
        cmd2->setToolTip(Gui::Action::createToolTip(cmd2, removeSelection));
        cmd2->setStatusTip(
            QApplication::translate("PartCmdRemoveSelectionGate", removeSelection->getStatusTip())
        );
    }

    // The button shows the tooltip of one of the entries
    updateButton();
}

bool PartCmdSelectFilter::isActive()
{
    Gui::MDIView* view = Gui::getMainWindow()->activeWindow();
    return view && view->isDerivedFrom<Gui::View3DInventor>();
}


namespace
{

PartCmdSelectFilter& selectFilterCommand()
{
    // Registered together with the filter commands in CreatePartSelectCommands()
    auto* selectFilter = dynamic_cast<PartCmdSelectFilter*>(
        Gui::Application::Instance->commandManager().getCommandByName("Part_SelectFilter")
    );
    assert(selectFilter);
    return *selectFilter;
}

}  // namespace


//===========================================================================
// Part_VertexSelection
//===========================================================================
DEF_3DV_CMD(PartCmdVertexSelection)

PartCmdVertexSelection::PartCmdVertexSelection()
    : Command("Part_VertexSelection")
{
    sGroup = "Standard-View";
    sMenuText = QT_TR_NOOP("Vertex Selection");
    sToolTipText = QT_TR_NOOP("Only allows the selection of vertices");
    sWhatsThis = "Part_VertexSelection";
    sStatusTip = sToolTipText;
    sPixmap = "vertex-selection";
    sAccel = "X, S";
    eType = Alter3DView;
}

void PartCmdVertexSelection::activated(int iMsg)
{
    Q_UNUSED(iMsg);
    doCommand(Command::Gui, "Gui.Selection.addSelectionGate('SELECT Part::Feature SUBELEMENT Vertex SELECT App::Link SUBELEMENT Vertex')");
    selectFilterCommand().rememberFilterGate(PartCmdSelectFilter::Filter::Vertex);
}


//===========================================================================
// Part_EdgeSelection
//===========================================================================
DEF_3DV_CMD(PartCmdEdgeSelection)

PartCmdEdgeSelection::PartCmdEdgeSelection()
    : Command("Part_EdgeSelection")
{
    sGroup = "Standard-View";
    sMenuText = QT_TR_NOOP("Edge Selection");
    sToolTipText = QT_TR_NOOP("Only allows the selection of edges");
    sWhatsThis = "Part_EdgeSelection";
    sStatusTip = sToolTipText;
    sPixmap = "edge-selection";
    sAccel = "E, S";
    eType = Alter3DView;
}

void PartCmdEdgeSelection::activated(int iMsg)
{
    Q_UNUSED(iMsg);
    doCommand(Command::Gui, "Gui.Selection.addSelectionGate('SELECT Part::Feature SUBELEMENT Edge SELECT App::Link SUBELEMENT Edge')");
    selectFilterCommand().rememberFilterGate(PartCmdSelectFilter::Filter::Edge);
}


//===========================================================================
// Part_FaceSelection
//===========================================================================
DEF_3DV_CMD(PartCmdFaceSelection)

PartCmdFaceSelection::PartCmdFaceSelection()
    : Command("Part_FaceSelection")
{
    sGroup = "Standard-View";
    sMenuText = QT_TR_NOOP("Face Selection");
    sToolTipText = QT_TR_NOOP("Only allows the selection of faces");
    sWhatsThis = "Part_FaceSelection";
    sStatusTip = sToolTipText;
    sPixmap = "face-selection";
    sAccel = "F, S";
    eType = Alter3DView;
}

void PartCmdFaceSelection::activated(int iMsg)
{
    Q_UNUSED(iMsg);
    doCommand(
        Command::Gui,
        "Gui.Selection.addSelectionGate('SELECT Part::Feature SUBELEMENT Face "
        "SELECT App::Link SUBELEMENT Face "
        "SELECT Part::Part2DObject SUBELEMENT InternalFace')"
    );
    selectFilterCommand().rememberFilterGate(PartCmdSelectFilter::Filter::Face);
}


//===========================================================================
// Part_RemoveSelectionGate
//===========================================================================
DEF_3DV_CMD(PartCmdRemoveSelectionGate)

PartCmdRemoveSelectionGate::PartCmdRemoveSelectionGate()
    : Command("Part_RemoveSelectionGate")
{
    sGroup = "Standard-View";
    sMenuText = QT_TR_NOOP("No Selection Filters");
    sToolTipText = QT_TR_NOOP("Clears all selection filters");
    sWhatsThis = "Part_RemoveSelectionGate";
    sStatusTip = sToolTipText;
    sPixmap = "clear-selection";
    sAccel = "C, S";
    eType = Alter3DView;
}

void PartCmdRemoveSelectionGate::activated(int iMsg)
{
    Q_UNUSED(iMsg);
    doCommand(Command::Gui, "Gui.Selection.removeSelectionGate()");
    // No signal is emitted if no gate was active
    selectFilterCommand().forgetFilterGate();
}

void CreatePartSelectCommands()
{
    Gui::CommandManager& rcCmdMgr = Gui::Application::Instance->commandManager();
    // NOLINTBEGIN
    rcCmdMgr.addCommand(new PartCmdSelectFilter());
    rcCmdMgr.addCommand(new PartCmdVertexSelection());
    rcCmdMgr.addCommand(new PartCmdEdgeSelection());
    rcCmdMgr.addCommand(new PartCmdFaceSelection());
    rcCmdMgr.addCommand(new PartCmdRemoveSelectionGate());
    // NOLINTEND
}
