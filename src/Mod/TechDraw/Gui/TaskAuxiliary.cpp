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


#include <App/Document.h>
#include <Base/Console.h>
#include <Base/UnitsApi.h>
#include <Gui/Application.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Command.h>
#include <Gui/Document.h>
#include <Gui/Selection/Selection.h>
#include <Gui/ViewProvider.h>
#include <Mod/TechDraw/App/DrawPage.h>
#include <Mod/TechDraw/App/DrawAuxiliaryView.h>
#include <Mod/TechDraw/App/DrawViewPart.h>
#include <Mod/TechDraw/App/DrawUtil.h>
#include <Mod/TechDraw/App/Preferences.h>

#include "ui_TaskAuxiliary.h"
#include "TaskAuxiliary.h"
#include "QGSPage.h"
#include "ViewProviderPage.h"


using namespace TechDrawGui;
using namespace TechDraw;
using namespace Gui;

static constexpr int CREATEMODE(0);
static constexpr int EDITMODE(1);

// create new
TaskAuxiliary::TaskAuxiliary(TechDraw::DrawViewPart* baseView,
                             const std::vector<std::string> &geometryNames) :
    ui(new Ui_TaskAuxiliary),
    blockUpdate(false),
    m_auxiliaryFeat(nullptr),
    m_baseFeat(baseView),
    m_geometryNames(geometryNames),
    m_basePage(m_baseFeat->findParentPage()),
    m_qgParent(nullptr),
    m_inProgressLock(false),
    m_btnOK(nullptr),
    m_btnCancel(nullptr),
    m_saved(false),
    m_doc(nullptr),
    m_saveScaleType(Preferences::scaleType()),
    m_saveScale(1.0),
    m_saveProjectionType(Preferences::projectionAngle()),
    m_saveArrowStandard(Preferences::sectionLineConvention()),

    m_mode(CREATEMODE),
    m_created(false)
{
    //existence of baseFeat checked in CmdTechDrawAuxiliaryView (Command.cpp)

    //it is possible that the basePage could be unparented and have no corresponding Page
    if (!m_basePage) {
        throw Base::RuntimeError("TaskAuxiliary - Parent page not found");
    }

    m_baseName = m_baseFeat->getNameInDocument();
    m_doc      = m_baseFeat->getDocument();
    m_pageName = m_basePage->getNameInDocument();

    ui->setupUi(this);

    Gui::Document* activeGui = Gui::Application::Instance->getDocument(m_doc);
    Gui::ViewProvider* vp = activeGui->getViewProvider(m_basePage);
    m_vpp = static_cast<ViewProviderPage*>(vp);

    createAuxiliary();
    setUiFromFeat();
    setWindowTitle(QObject::tr("New Auxiliary View"));

    // the UI file uses keyboardTracking = false so that a recomputation
    // will only be triggered when the arrow keys of the spinboxes are used
//NOLINTBEGIN   discard return value
    connect(ui->cbScaleType, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskAuxiliary::onScaleTypeEdit);
    connect(ui->qsbScale, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &TaskAuxiliary::onScaleEdit);
    connect(ui->leSymbol, &QLineEdit::editingFinished,
            this, &TaskAuxiliary::onSymbolEdit);
    connect(ui->cbProjectionType, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskAuxiliary::onProjectionTypeEdit);
    connect(ui->cbArrowStandard, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskAuxiliary::onArrowStandardEdit);
//NOLINTEND
}

// edit existing
TaskAuxiliary::TaskAuxiliary(TechDraw::DrawAuxiliaryView* auxView) :
    ui(new Ui_TaskAuxiliary),
    blockUpdate(false),
    m_auxiliaryFeat(auxView),
    m_baseFeat(auxView->getBaseView()),
    m_basePage(nullptr),
    m_qgParent(nullptr),
    m_inProgressLock(false),
    m_btnOK(nullptr),
    m_btnCancel(nullptr),
    m_saved(false),
    m_doc(nullptr),
    m_saveScaleType(Preferences::scaleType()),
    m_saveScale(1.0),
    m_saveProjectionType(Preferences::projectionAngle()),
    m_saveArrowStandard(Preferences::sectionLineConvention()),
    m_mode(EDITMODE),
    m_created(false)
{
    if (!m_auxiliaryFeat)  {
        throw Base::RuntimeError("TaskAuxiliary - bad parameters.  Can not proceed");
    }

    m_doc = m_auxiliaryFeat->getDocument();
    m_auxiliaryName = m_auxiliaryFeat->getNameInDocument();

    m_basePage = m_auxiliaryFeat->findParentPage();
    if (!m_basePage) {
        throw Base::RuntimeError("TaskAuxiliary - Parent page not found");
    }
    m_pageName = m_basePage->getNameInDocument();

    m_baseFeat = m_auxiliaryFeat->getBaseView();
    m_baseName = m_baseFeat->getNameInDocument();
    // repaint baseObj here to make arrows and symbols inactive. // why?
    m_baseFeat->requestPaint();

    ui->setupUi(this);

    Gui::Document* activeGui = Gui::Application::Instance->getDocument(m_basePage->getDocument());
    Gui::ViewProvider* vp = activeGui->getViewProvider(m_basePage);
    m_vpp = static_cast<ViewProviderPage*>(vp);

    saveAuxiliaryState();
    setUiFromFeat();
    setWindowTitle(QObject::tr("Edit Auxiliary View"));

    // the UI file uses keyboardTracking = false so that a recomputation
    // will only be triggered when the arrow keys of the spinboxes are used
//NOLINTBEGIN  return value discard
    connect(ui->cbScaleType, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskAuxiliary::onScaleTypeEdit);
    connect(ui->qsbScale, qOverload<double>(&QDoubleSpinBox::valueChanged),
            this, &TaskAuxiliary::onScaleEdit);
    connect(ui->leSymbol, &QLineEdit::editingFinished,
            this, &TaskAuxiliary::onSymbolEdit);
    connect(ui->cbProjectionType, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskAuxiliary::onProjectionTypeEdit);
    connect(ui->cbArrowStandard, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &TaskAuxiliary::onArrowStandardEdit);
//NOLINTEND
}

void TaskAuxiliary::updateTask()
{
//    blockUpdate = true;

//    blockUpdate = false;
}

void TaskAuxiliary::changeEvent(QEvent *e)
{
    if (e->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
    }
}

//save the start conditions
void TaskAuxiliary::saveAuxiliaryState()
{
    TechDraw::DrawAuxiliaryView* dav = getAuxiliaryFeat();
    m_saveScaleType = dav->ScaleType.getValue();
    m_saveScale = dav->Scale.getValue();
    m_saveSymbol = dav->Symbol.getValue();
    m_saveProjectionType = dav->ProjectionType.getValue();
    m_saveArrowStandard = dav->ProjectionType.getValue();
    m_saved = true;
}

void TaskAuxiliary::restoreAuxiliaryState()
{
    TechDraw::DrawAuxiliaryView* dav = getAuxiliaryFeat();
    dav->ScaleType.setValue(m_saveScaleType);
    dav->Scale.setValue(m_saveScale);
    dav->Symbol.setValue(m_saveSymbol);
    dav->ProjectionType.setValue(m_saveProjectionType);
    dav->ArrowStandard.setValue(m_saveArrowStandard);
}

//***** ui stuff ***************************************************************

void TaskAuxiliary::setUiFromFeat()
{
    if (m_baseFeat) {
        ui->leBaseView->setText(makeBaseDisplayString(m_baseFeat));
    }

    TechDraw::DrawAuxiliaryView* dav = getAuxiliaryFeat();

    std::vector<std::string> subElements = dav->BaseReferences.getSubValues();
    if (subElements.size() == 1) {
        ui->leReference1->setText(QString::fromUtf8(subElements.at(0).c_str()));
    }

    if (subElements.size() == 2) {
        ui->leReference1->setText(QString::fromUtf8(subElements.at(0).c_str()));
        ui->leReference2->setText(QString::fromUtf8(subElements.at(1).c_str()));
    }


    long ScaleType = dav->ScaleType.getValue();
    double scale = dav->getScale();
    QString ref = QString::fromUtf8(dav->Symbol.getValue());

    int decimals = Base::UnitsApi::getDecimals();
    ui->qsbScale->setDecimals(decimals);
    ui->cbScaleType->setCurrentIndex(ScaleType);    //NOLINT  narrowing conversion
    if (ui->cbScaleType->currentIndex() == 2) { // only if custom scale
        ui->qsbScale->setEnabled(true);
    }
    else {
        ui->qsbScale->setEnabled(false);
    }
    ui->qsbScale->setValue(scale);
    ui->leSymbol->setText(ref);

    ui->cbProjectionType->setCurrentIndex(dav->ProjectionType.getValue());  //NOLINT  narrowing conversion
    ui->cbArrowStandard->setCurrentIndex(dav->ArrowStandard.getValue());    //NOLINT  narrowing conversion
}


void TaskAuxiliary::enableInputFields(bool isEnabled)
{
    if (ui->cbScaleType->currentIndex() == 2) {    // only if custom scale
        ui->qsbScale->setEnabled(isEnabled);
    }
    ui->leSymbol->setEnabled(isEnabled);
    ui->cbProjectionType->setEnabled(isEnabled);
    ui->cbArrowStandard->setEnabled(isEnabled);
}


void TaskAuxiliary::onScaleTypeEdit()
{
    TechDraw::DrawAuxiliaryView* dav = getAuxiliaryFeat();

    dav->ScaleType.setValue(ui->cbScaleType->currentIndex());
    if (ui->cbScaleType->currentIndex() == 0) {
         // page scale
         ui->qsbScale->setEnabled(false);
         // set the page scale if there is a valid page
         if (m_basePage) {
             // set the page scale
             dav->Scale.setValue(m_basePage->Scale.getValue());
             ui->qsbScale->setValue(m_basePage->Scale.getValue());
         }
         // finally update the view
         updateAuxiliary();
    }
    else if (ui->cbScaleType->currentIndex() == 1) {
        // automatic scale (if view is too large to fit into page, it will be scaled down)
        ui->qsbScale->setEnabled(false);
        // updating the feature will trigger the rescaling
        updateAuxiliary();
    }
    else if (ui->cbScaleType->currentIndex() == 2) {
        // custom scale
        ui->qsbScale->setEnabled(true);
    }
}

void TaskAuxiliary::onScaleEdit()
{
    updateAuxiliary();
}

void TaskAuxiliary::onSymbolEdit()
{
    updateAuxiliary();
}

void TaskAuxiliary::onProjectionTypeEdit()
{
    updateAuxiliary();
}

void TaskAuxiliary::onArrowStandardEdit()
{
    updateAuxiliary();
}

void TaskAuxiliary::saveButtons(QPushButton* btnOK,
                             QPushButton* btnCancel)
{
    m_btnOK = btnOK;
    m_btnCancel = btnCancel;
}

void TaskAuxiliary::enableTaskButtons(bool button)
{
    m_btnOK->setEnabled(button);
    m_btnCancel->setEnabled(button);
}

QString TaskAuxiliary::makeBaseDisplayString(TechDraw::DrawViewPart* baseView)
{
    std::string baseName = baseView->getNameInDocument();
    std::string baseLabel = baseView->Label.getValue();
    std::string displayString = baseLabel + " (" + baseName + ")";
    return QString::fromUtf8(displayString.c_str());
}

//***** Feature create & edit stuff *******************************************
void TaskAuxiliary::createAuxiliary()
{
    int tid = Gui::Command::openActiveDocumentCommand(QT_TRANSLATE_NOOP("Command", "Create Auxiliary view"));

    const std::string objectName{"Auxiliary"};
    m_auxiliaryName = m_doc->getUniqueObjectName(objectName);
    // std::string generatedSuffix {m_auxiliaryName.substr(objectName.length())};

//NOLINTBEGIN  c-style vararg
    Gui::Command::doCommand(Command::Doc, "App.activeDocument().addObject('TechDraw::DrawAuxiliaryView', '%s')",
                            m_auxiliaryName.c_str());
    Gui::Command::doCommand(Command::Doc, "App.activeDocument().%s.translateLabel('DrawAuxiliaryView', 'Auxiliary', '%s')",
              m_auxiliaryName.c_str(), m_auxiliaryName.c_str());
//NOLINTEND


    App::DocumentObject *docObj = m_baseFeat->getDocument()->getObject(m_auxiliaryName.c_str());
    auto* dav = dynamic_cast<TechDraw::DrawAuxiliaryView *>(docObj);
    if (!dav) {
        throw Base::TypeError("TaskAuxiliary - new auxiliary view not found\n");
    }

    std::vector<App::DocumentObject*> baseObjects;
    baseObjects.push_back(m_baseFeat);
    if (m_geometryNames.size() == 2) {
        baseObjects.push_back(m_baseFeat);
    }

    dav->BaseReferences.setValues(baseObjects, m_geometryNames);

    dav->Source.setValues(getBaseFeat()->Source.getValues());

    QString qRef = ui->leSymbol->text();
    std::string ref = qRef.toStdString();
    dav->Symbol.setValue(ref);
    dav->ScaleType.setValue("Custom");
    dav->Scale.setStatus(App::Property::Hidden, false);
    dav->Scale.setValue(m_baseFeat->getScale());
    dav->ProjectionType.setValue(Preferences::projectionAngle());
    dav->ArrowStandard.setValue(Preferences::sectionLineConvention());

    dav->setDirections();
    dav->setAlignedRotation();

    //NOLINTNEXTLINE  c-style vararg
    Gui::Command::doCommand(Command::Doc, "App.activeDocument().%s.addView(App.activeDocument().%s)",
                            m_pageName.c_str(), m_auxiliaryName.c_str());

    // the auto place position may not be right if the thread building the aux geometry has not
    // completed.
    if (Preferences::auxiliaryAutoPlace()) {
        Base::Vector3d newPosition = dav->getAutoPosition();
        dav->setPosition(newPosition.x, newPosition.y);
    }

    Gui::Command::updateActive();
    Gui::Command::commitCommand(tid);


    getBaseFeat()->requestPaint();
    m_created = true;
}

void TaskAuxiliary::updateAuxiliary()
{
    TechDraw::DrawAuxiliaryView* dav = getAuxiliaryFeat();
    try {
        int tid = Gui::Command::openActiveDocumentCommand(QT_TRANSLATE_NOOP("Command", "Update Auxiliary"));

        QString qScaleType = ui->cbScaleType->currentText();
        dav->ScaleType.setValue(qScaleType.toStdString().c_str());

        double scale = ui->qsbScale->value();
        dav->Scale.setValue(scale);

        QString qRef = ui->leSymbol->text();
        std::string ref = qRef.toStdString();
        dav->Symbol.setValue(ref);

        dav->ProjectionType.setValue(ui->cbProjectionType->currentIndex());
        dav->ArrowStandard.setValue(ui->cbArrowStandard->currentIndex());

        if (Preferences::auxiliaryAutoPlace()) {
            Base::Vector3d newPosition = dav->getAutoPosition();
            dav->setPosition(newPosition.x, newPosition.y);
        }

        Gui::Command::updateActive();
        Gui::Command::commitCommand(tid);
    }
    catch (...) {
        //this is probably due to appl closing while dialog is still open
        Base::Console().error("Task auxiliary - auxiliary feature update failed.\n");
    }

    dav->recomputeFeature();
    getBaseFeat()->requestPaint();
}

//***** Getters ****************************************************************


// protects against stale pointers
DrawViewPart* TaskAuxiliary::getBaseFeat()
{
    if (m_doc) {
        App::DocumentObject* baseObj = m_doc->getObject(m_baseName.c_str());
        if (baseObj) {
            return static_cast<DrawViewPart*>(baseObj);
        }
    }

    std::string msg = "TaskAuxiliary - base feature " +
                        m_baseName +
                        " not found \n";
    throw Base::TypeError(msg);
    return nullptr;
}

// protects against stale pointers
DrawAuxiliaryView* TaskAuxiliary::getAuxiliaryFeat()
{
    if (m_baseFeat) {
        App::DocumentObject* auxiliaryObj = m_baseFeat->getDocument()->getObject(m_auxiliaryName.c_str());
        if (auxiliaryObj) {
            return static_cast<DrawAuxiliaryView*>(auxiliaryObj);
        }
    }

    std::string msg = "TaskAuxiliary - auxiliary feature " +
                        m_auxiliaryName +
                        " not found \n";
    throw Base::TypeError(msg);
    return nullptr;
}

//******************************************************************************

bool TaskAuxiliary::accept()
{
    // document closed (deleted?) with task active?
    Gui::Document* doc = Gui::Application::Instance->getDocument(m_basePage->getDocument());
    if (!doc) {
        return false;
    }

    getAuxiliaryFeat()->recomputeFeature();

    Gui::Command::doCommand(Gui::Command::Gui, "Gui.ActiveDocument.resetEdit()");   //NOLINT c-style vararg

    return true;
}

bool TaskAuxiliary::reject()
{
    Gui::Document* doc = Gui::Application::Instance->getDocument(m_basePage->getDocument());
    if (!doc) {
        return false;
    }

    if (m_mode == CREATEMODE) {
        if (m_created) {
            //NOLINTNEXTLINE  c-style vararg
            Gui::Command::doCommand(Gui::Command::Gui, "App.activeDocument().removeObject('%s')",
                                    m_auxiliaryName.c_str());
            getBaseFeat()->requestPaint();
        }
    } else {
        restoreAuxiliaryState();
        getAuxiliaryFeat()->recomputeFeature();
        getBaseFeat()->requestPaint();
    }

//NOLINTBEGIN   c-style vararg
    Gui::Command::doCommand(Gui::Command::Gui, "App.activeDocument().recompute()");
    Gui::Command::doCommand(Gui::Command::Gui, "Gui.ActiveDocument.resetEdit()");
//NOLINTEND

    return false;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
TaskDlgAuxiliary::TaskDlgAuxiliary(TechDraw::DrawViewPart* baseView,
                             const std::vector<std::string>& geometryNames) :
    widget(new TaskAuxiliary(baseView, geometryNames)),
    taskbox(new Gui::TaskView::TaskBox(Gui::BitmapFactory().pixmap("actions/TechDraw_AuxiliaryView"),
                                             widget->windowTitle(), true, nullptr))

{
    taskbox->groupLayout()->addWidget(widget);
    Content.push_back(taskbox);
}

TaskDlgAuxiliary::TaskDlgAuxiliary(TechDraw::DrawAuxiliaryView* dav) :
    widget(new TaskAuxiliary(dav)),
    taskbox(new Gui::TaskView::TaskBox(Gui::BitmapFactory().pixmap("actions/TechDraw_AuxiliaryView"),
                                             widget->windowTitle(), true, nullptr))
{
    taskbox->groupLayout()->addWidget(widget);
    Content.push_back(taskbox);
}


void TaskDlgAuxiliary::update()
{
//    widget->updateTask();
}

void TaskDlgAuxiliary::modifyStandardButtons(QDialogButtonBox* box)
{
    QPushButton* btnOK = box->button(QDialogButtonBox::Ok);
    QPushButton* btnCancel = box->button(QDialogButtonBox::Cancel);
    widget->saveButtons(btnOK, btnCancel);
}

std::string TaskDlgAuxiliary::getAuxiliaryName() const
{
    DrawAuxiliaryView* auxiliaryObj = widget->getAuxiliaryFeat();
    if (!auxiliaryObj) {
        return {"not found"};
    }

    return auxiliaryObj->getNameInDocument();
}


//==== calls from the TaskView ===============================================================
void TaskDlgAuxiliary::open()
{
}

void TaskDlgAuxiliary::clicked(int param)
{
    Q_UNUSED(param)
}

bool TaskDlgAuxiliary::accept()
{
    widget->accept();
    return true;
}

bool TaskDlgAuxiliary::reject()
{
    widget->reject();
    return true;
}

//NOLINTNEXTLINE  suspicious include
#include <Mod/TechDraw/Gui/moc_TaskAuxiliary.cpp>
