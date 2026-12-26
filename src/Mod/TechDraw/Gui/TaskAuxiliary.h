// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026 WandererFan <wandererfan@gmail.com>                *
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

#include <QPushButton>

#include <Base/Vector3D.h>
#include <Gui/TaskView/TaskDialog.h>
#include <Gui/TaskView/TaskView.h>
#include <Mod/TechDraw/TechDrawGlobal.h>



namespace TechDraw
{
class DrawPage;
class DrawView;
class DrawAuxiliaryView;
class DrawViewPart;
}

namespace TechDrawGui
{
class QGSPage;
class QGIView;
class QGIPrimPath;
class ViewProviderPage;
class Ui_TaskAuxiliary;

class TaskAuxiliary : public QWidget
{
    Q_OBJECT

public:
    explicit TaskAuxiliary(TechDraw::DrawViewPart* baseFeat,
                           const std::vector<std::string>& geometryNames);
    explicit TaskAuxiliary(TechDraw::DrawAuxiliaryView* auxiliaryFeat);
    ~TaskAuxiliary() override = default;

    virtual bool accept();
    virtual bool reject();
    void updateTask();
    void saveButtons(QPushButton* btnOK,
                     QPushButton* btnCancel);
    void enableTaskButtons(bool button);

    TechDraw::DrawViewPart* getBaseFeat();
    TechDraw::DrawAuxiliaryView* getAuxiliaryFeat();

public Q_SLOTS:
        void onSymbolEdit();
        void onScaleTypeEdit();
        void onScaleEdit();
        void onProjectionTypeEdit();
        void onArrowStandardEdit();

protected:
    void changeEvent(QEvent *event) override;

    std::string makeCaption();

    void createAuxiliary();
    void updateAuxiliary();

    void blockButtons(bool isBlocked);
    void setUiFromFeat();
    void updateUi(QPointF pos);
    void enableInputFields(bool isEnabled);

    void saveAuxiliaryState();
    void restoreAuxiliaryState();

    QString makeBaseDisplayString(TechDraw::DrawViewPart* baseView);


private:
    std::unique_ptr<Ui_TaskAuxiliary> ui;
    bool blockUpdate;

    ViewProviderPage* m_vpp;
    TechDraw::DrawAuxiliaryView* m_auxiliaryFeat;
    TechDraw::DrawViewPart* m_baseFeat;
    std::vector<std::string> m_geometryNames;
    TechDraw::DrawPage* m_basePage;
    QGIView* m_qgParent;
    std::string m_qgParentName;

    bool m_inProgressLock;

    QPushButton* m_btnOK;
    QPushButton* m_btnCancel;

    bool m_saved;

    std::string    m_baseName;
    std::string    m_pageName;
    std::string    m_auxiliaryName;
    App::Document* m_doc;

    long m_saveScaleType;
    double m_saveScale;
    std::string m_saveSymbol;
    long m_saveProjectionType;
    long m_saveArrowStandard;

    bool m_mode;
    bool m_created;
};

class TaskDlgAuxiliary : public Gui::TaskView::TaskDialog
{
    Q_OBJECT

public:
    explicit TaskDlgAuxiliary(TechDraw::DrawViewPart* baseFeat,
                              const std::vector<std::string>& geometryNames);
    explicit TaskDlgAuxiliary(TechDraw::DrawAuxiliaryView* AuxiliaryFeat);
    ~TaskDlgAuxiliary() override = default ;

    /// is called the TaskView when the dialog is opened
    void open() override;
    /// is called by the framework if an button is clicked which has no accept or reject role
    void clicked(int param) override;
    /// is called by the framework if the dialog is accepted (Ok)
    bool accept() override;
    /// is called by the framework if the dialog is rejected (Cancel)
    bool reject() override;
    /// is called by the framework if the user presses the help button
    bool isAllowedAlterDocument() const override
                        { return false; }
    void update();

    void modifyStandardButtons(QDialogButtonBox* box) override;

    std::string getAuxiliaryName() const;  //??

private:
    TaskAuxiliary * widget;
    Gui::TaskView::TaskBox* taskbox;
};

} //namespace TechDrawGui