// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2007 Jürgen Riegel <juergen.riegel@web.de>              *
 *   Copyright (c) 2013 Luke Parry <l.parry@warwick.ac.uk>                 *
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


#include <QAction>
#include <QApplication>
#include <QContextMenuEvent>
#include <QMdiSubWindow>
#include <QMenu>
#include <QMessageBox>
#include <QPageLayout>
#include <QPageSize>
#include <QPaintEngine>
#include <QPainter>
#include <QPdfWriter>
#include <QPrintDialog>
#include <QPrintPreviewDialog>
#include <QPrinter>
#include <QMetaObject>
#include <fastsignals/signal.h>
#include <cmath>


#include <App/Application.h>
#include <App/Document.h>
#include <App/DocumentObject.h>
#include <Base/Console.h>
#include <Base/Stream.h>
#include <Base/Tools.h>
#include <Gui/Application.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Command.h>
#include <Gui/Document.h>
#include <Gui/FileDialog.h>
#include <Gui/MainWindow.h>
#include <Gui/Selection/Selection.h>
#include <Gui/Selection/SelectionObject.h>
#include <Gui/ViewProvider.h>
#include <Gui/WaitCursor.h>
#include <Gui/Window.h>
#include <Mod/TechDraw/App/DrawPage.h>
#include <Mod/TechDraw/App/DrawPagePy.h>
#include <Mod/TechDraw/App/DrawTemplate.h>
#include <Mod/TechDraw/App/DrawUtil.h>
#include <Mod/TechDraw/App/DrawViewDimension.h>
#include <Mod/TechDraw/App/DrawViewBalloon.h>
#include <Mod/TechDraw/App/DrawLeaderLine.h>
#include <Mod/TechDraw/App/DrawViewPart.h>
#include <Mod/TechDraw/App/DrawViewSection.h>
#include <Mod/TechDraw/App/Geometry.h>
#include <Mod/TechDraw/App/Preferences.h>

#include "MDIViewPage.h"
#include "QGIDatumLabel.h"
#include "QGIEdge.h"
#include "QGIFace.h"
#include "QGISketch.h"
#include "QGIVertex.h"
#include "QGIView.h"
#include "QGIViewDimension.h"
#include "QGMText.h"
#include "QGSPage.h"
#include "QGVPage.h"
#include "ViewProviderPage.h"
#include "PagePrinter.h"
#include "PreferencesGui.h"
#include "DrawGuiUtil.h"
#include "TechDrawSketchEditView.h"

using namespace TechDrawGui;
using namespace TechDraw;
namespace sp = std::placeholders;

/* TRANSLATOR TechDrawGui::MDIViewPage */

TYPESYSTEM_SOURCE_ABSTRACT(TechDrawGui::MDIViewPage, Gui::MDIView)

MDIViewPage::MDIViewPage(ViewProviderPage* pageVp, Gui::Document* doc, QWidget* parent)
    : Gui::MDIView(doc, parent), m_vpPage(pageVp)
{
    setMouseTracking(true);

    m_toggleKeepUpdatedAction = new QAction(tr("&Keep Updated"), this);
    connect(m_toggleKeepUpdatedAction, &QAction::triggered, this, &MDIViewPage::toggleKeepUpdated);

    m_toggleFrameAction = new QAction(tr("Show &Frames"), this);
    connect(m_toggleFrameAction, &QAction::triggered, this, &MDIViewPage::toggleFrame);

    m_toggleGridAction = new QAction(tr("Show &Grid"), this);
    connect(m_toggleGridAction, &QAction::triggered, this, &MDIViewPage::toggleGrid);

    m_toggleScreenModeAction = new QAction(tr("Screen &Mode"), this);
    connect(m_toggleScreenModeAction, &QAction::triggered, this, &MDIViewPage::toggleScreenMode);

    m_exportSVGAction = new QAction(tr("&Export SVG"), this);

    connect(m_exportSVGAction, &QAction::triggered, this, qOverload<>(&MDIViewPage::saveSVG));

    m_exportDXFAction = new QAction(tr("Export DXF"), this);

    connect(m_exportDXFAction, &QAction::triggered, this, qOverload<>(&MDIViewPage::saveDXF));

    m_exportPDFAction = new QAction(tr("Export PDF"), this);

    connect(m_exportPDFAction, &QAction::triggered, this, qOverload<>(&MDIViewPage::slotContextExportPdf));

    m_printAllAction = new QAction(tr("Print All Pages"), this);

    connect(m_printAllAction, &QAction::triggered, this, qOverload<>(&MDIViewPage::printAllPages));

    m_exportSVGAction->setIcon(
        Gui::BitmapFactory().iconFromTheme("actions/TechDraw_ExportPageSVG"));
    m_exportDXFAction->setIcon(
        Gui::BitmapFactory().iconFromTheme("actions/TechDraw_ExportPageDXF"));
    m_exportPDFAction->setIcon(
        Gui::BitmapFactory().iconFromTheme("Std_PrintPdf"));
    m_printAllAction->setIcon(
        Gui::BitmapFactory().iconFromTheme("actions/TechDraw_PrintAll"));

    isSelectionBlocked = false;
    isContextualMenuEnabled = true;

    QString tabText = QString::fromUtf8(pageVp->getDrawPage()->getNameInDocument());
    tabText += QStringLiteral("[*]");
    setWindowTitle(tabText);

    //NOLINTBEGIN
    //get informed by App side about deleted DocumentObjects
    App::Document* appDoc = m_vpPage->getDocument()->getDocument();
    auto bnd = std::bind(&MDIViewPage::onDeleteObject, this, sp::_1);
    connectDeletedObject = appDoc->signalDeletedObject.connect(bnd);
    //NOLINTEND

}

MDIViewPage::~MDIViewPage()
{
    connectDeletedObject.disconnect();
}

void MDIViewPage::setScene(QGSPage* scene, QGVPage* viewWidget)
{
    m_scene = scene;
    setCentralWidget(viewWidget);//this makes viewWidget a Qt child of MDIViewPage
    QObject::connect(scene, &QGSPage::selectionChanged, this, &MDIViewPage::sceneSelectionChanged);
}

bool MDIViewPage::editSketch(App::DocumentObject* sketch, TechDraw::DrawView* owner)
{
    if (!sketch || !TechDraw::DrawPage::isSketch(sketch) || !getGuiDocument()) {
        return false;
    }

    auto* editView = new TechDrawSketchEditView(getGuiDocument(), this, sketch, owner);
    if (!editView->startSketchEdit()) {
        if (auto* subWindow = qobject_cast<QMdiSubWindow*>(editView->parentWidget())) {
            subWindow->close();
        }
        else {
            editView->deleteLater();
        }
        return false;
    }
    return true;
}

bool MDIViewPage::editSketchByName(const QString& sketchName)
{
    if (!getAppDocument() || !m_scene) {
        return false;
    }

    const QByteArray objectName = sketchName.toUtf8();
    App::DocumentObject* sketch = getAppDocument()->getObject(objectName.constData());
    if (!sketch || !m_scene->findSketchForDocObj(sketch)) {
        return false;
    }

    return editSketch(sketch, m_scene->findSketchOwner(sketch));
}

bool MDIViewPage::containsViewProvider(const Gui::ViewProvider* viewProvider) const
{
    auto* documentViewProvider =
        freecad_cast<const Gui::ViewProviderDocumentObject*>(viewProvider);
    App::DocumentObject* object =
        documentViewProvider ? documentViewProvider->getObject() : nullptr;
    return viewProvider == m_vpPage
        || (object && getPage() && getPage()->hasObject(object));
}

void MDIViewPage::setDocumentObject(const std::string& name)
{
    m_objectName = name;
    setObjectName(QString::fromStdString(name));
}

void MDIViewPage::setDocumentName(const std::string& name) { m_documentName = name; }

void MDIViewPage::closeEvent(QCloseEvent* event)
{
    //    Base::Console().message("MDIVP::closeEvent()\n");
    MDIView::closeEvent(event);
    if (!event->isAccepted()) {
        return;
    }
    detachSelection();

    if (auto* view = qobject_cast<QGVPage*>(centralWidget())) {
        view->detachPreferences();
    }

    blockSceneSelection(true);
    // when closing the view from GUI notify the view provider to mark it invisible
    if (_pcDocument && !m_objectName.empty()) {
        App::Document* doc = _pcDocument->getDocument();
        if (doc) {
            App::DocumentObject* obj = doc->getObject(m_objectName.c_str());
            if (auto* vpPage = freecad_cast<ViewProviderPage*>(
                    _pcDocument->getViewProvider(obj))) {
                // Don't call vpPage->hide() here: that path calls removeMDIView()
                // -> removeWindow() -> setParent(nullptr) re-entrantly from
                // inside QMdiSubWindow::closeEvent, making it briefly top-level.
                vpPage->onMDIViewClosed();
            }
        }
    }
    blockSceneSelection(false);
}

void MDIViewPage::closeWithoutSavePrompt()
{
    // Close through the normal Qt sequence
    bool savedPassive = bIsPassive;
    bIsPassive = true;
    QWidget* parent = parentWidget();
    if (qobject_cast<QMdiSubWindow*>(parent)) {
        parent->close();
    }
    else {
        close();
    }
    bIsPassive = savedPassive;
}

void MDIViewPage::onDeleteObject(const App::DocumentObject& obj)
{
    // Close this MDI tab when its backing DrawPage is deleted (e.g. undo page creation).
    const char* objName = obj.getNameInDocument();
    if (obj.isDerivedFrom<TechDraw::DrawPage>() && objName && m_objectName == objName) {
        QMetaObject::invokeMethod(this, &Gui::MDIView::deleteSelf, Qt::QueuedConnection);
        return;
    }

    //if this page has a QView for this obj, delete it.
    blockSceneSelection(true);
    if (obj.isDerivedFrom<TechDraw::DrawView>()) {
        (void)m_scene->removeQViewByName(obj.getNameInDocument());
    }
    blockSceneSelection(false);
}

bool MDIViewPage::onMsg(const char* pMsg)
{
    Gui::Document* doc(getGuiDocument());

    if (!doc) {
        return false;
    }
    else if (strcmp("ViewFit", pMsg) == 0) {
        viewAll();
        return true;
    }
    else if (strcmp("Save", pMsg) == 0) {
        doc->save();
        return true;
    }
    else if (strcmp("SaveAs", pMsg) == 0) {
        doc->saveAs();
        return true;
    }
    else if (strcmp("SaveCopy", pMsg) == 0) {
        doc->saveCopy();
        return true;
    }
    else if (strcmp("Undo", pMsg) == 0) {
        doc->undo(1);
        Gui::Command::updateActive();
        fixSceneDependencies();    // check QGraphicsScene item parenting
        return true;
    }
    else if (strcmp("Redo", pMsg) == 0) {
        doc->redo(1);
        Gui::Command::updateActive();
        return true;
    }
    else if (strcmp("ZoomIn", pMsg) == 0) {
        zoomIn();
        return true;
    }
    else if (strcmp("ZoomOut", pMsg) == 0) {
        zoomOut();
        return true;
    }

    return false;
}

bool MDIViewPage::onHasMsg(const char* pMsg) const
{
    if (strcmp("ViewFit", pMsg) == 0) {
        return true;
    }
    else if (strcmp("AllowsOverlayOnHover", pMsg) == 0) {
        return true;
    }
    else if (strcmp("CanPan",pMsg) == 0) {
        return true;
    }
    else if (strcmp("Redo", pMsg) == 0 && getAppDocument()->getAvailableRedos() > 0) {
        return true;
    }
    else if (strcmp("Undo", pMsg) == 0 && getAppDocument()->getAvailableUndos() > 0) {
        return true;
    }
    else if (strcmp("Print", pMsg) == 0) {
        return true;
    }
    else if (strcmp("Save", pMsg) == 0) {
        return true;
    }
    else if (strcmp("SaveAs", pMsg) == 0) {
        return true;
    }
    else if (strcmp("SaveCopy", pMsg) == 0) {
        return true;
    }
    else if (strcmp("PrintPreview", pMsg) == 0) {
        return true;
    }
    else if (strcmp("PrintPdf", pMsg) == 0) {
        return true;
    }
    else if (strcmp("PrintAll", pMsg) == 0) {
        return true;
    }
    else if (strcmp("ZoomIn", pMsg) == 0) {
        return true;
    }
    else if (strcmp("ZoomOut", pMsg) == 0) {
        return true;
    }
    return false;
}

// handle a zoomIn message from the menu
void MDIViewPage::zoomIn()
{
    m_vpPage->getQGVPage()->zoomIn();
}

// handle a zoomOut message from the menu
void MDIViewPage::zoomOut()
{
    m_vpPage->getQGVPage()->zoomOut();
}

// called by ViewProvider when Page feature Label changes
void MDIViewPage::setTabText(std::string tabText)
{
    if (!isPassive() && !tabText.empty()) {
        QString cap = QStringLiteral("%1 [*]").arg(QString::fromUtf8(tabText.c_str()));
        setWindowTitle(cap);
    }
}

// The tab title for a TechDraw Page always shows the DrawPage's Label, not the document Label.
void MDIViewPage::onRelabel(Gui::Document* /*pDoc*/)
{
    TechDraw::DrawPage* page = m_vpPage->getDrawPage();
    if (page) {
        setTabText(page->Label.getValue());
    }
}

// advise the page to check QGraphicsScene parent/child relationships after undo
void MDIViewPage::fixSceneDependencies()
{
    if (getViewProviderPage()) {
        getViewProviderPage()->fixSceneDependencies();
    }
}

//**** printing routines

/// MDIViewPage handles those aspects of printing that require user interaction, such
/// as file name selection and error messages
/// PagePrinter handles the actual printing mechanics.


/// overrides of MDIView print methods so that they print the QGraphicsScene instead
/// of the COIN3d scenegraph.

/// This is invoked by File > Export Pdf.
void MDIViewPage::printPdf()
{
    exportAsPdf();
}

void MDIViewPage::print()
{
    auto pageAttr = PagePrinter::getPaperAttributes(getViewProviderPage());

    QPrinter printer(QPrinter::HighResolution);
    printer.setFullPage(true);
    if (pageAttr.pageSizeId() == QPageSize::Custom) {
        printer.setPageSize(
            QPageSize(QSizeF(pageAttr.pageWidth(), pageAttr.pageHeight()), QPageSize::Millimeter));
    }
    else {
        printer.setPageSize(QPageSize(pageAttr.pageSizeId()));
    }
    printer.setPageOrientation(pageAttr.orientation());

    QPrintDialog dlg(&printer, this);
    if (dlg.exec() == QDialog::Accepted) {
        print(&printer);
    }
}

void MDIViewPage::printPreview()
{
    auto pageAttr = PagePrinter::getPaperAttributes(getViewProviderPage());

    QPrinter printer(QPrinter::HighResolution);
    printer.setFullPage(true);
    if (pageAttr.pageSizeId() == QPageSize::Custom) {
        printer.setPageSize(
            QPageSize(QSizeF(pageAttr.pageWidth(), pageAttr.pageHeight()), QPageSize::Millimeter));
    }
    else {
        printer.setPageSize(QPageSize(pageAttr.pageSizeId()));
    }
    printer.setPageOrientation(pageAttr.orientation());

    QPrintPreviewDialog dlg(&printer, this);
    connect(&dlg, &QPrintPreviewDialog::paintRequested, this, qOverload<QPrinter*>(&MDIViewPage::print));
    dlg.exec();
}


void MDIViewPage::print(QPrinter* printer)
{
    // As size of the render area paperRect() should be used. When performing a real
    // print pageRect() may also work but the output is cropped at the bottom part.
    // So, independent whether pageRect() or paperRect() is used there is no scaling effect.
    // However, when using a different paper size as set in the drawing template (e.g.
    // DIN A5 instead of DIN A4) then the output is scaled.
    //
    // When creating a PDF file there seems to be no difference between pageRect() and
    // paperRect().
    //
    // When showing the preview of a print paperRect() must be used because with pageRect()
    // a certain scaling effect can be observed and the content becomes smaller.

    QPaintEngine::Type paintType = printer->paintEngine()->type();
    auto pageAttr = PagePrinter::getPaperAttributes(getViewProviderPage());
    if (printer->outputFormat() == QPrinter::NativeFormat) {
        QPageSize::PageSizeId psPrtSetting = printer->pageLayout().pageSize().id();

        // for the preview a 'Picture' paint engine is used which we don't
        // care if it uses wrong printer settings
        bool doPrint = paintType != QPaintEngine::Picture;

        if (doPrint && printer->pageLayout().orientation() != pageAttr.orientation()) {
            int ret = QMessageBox::warning(
                this, tr("Different orientation"),
                tr("The printer uses a different orientation than the drawing.\n"
                   "Do you want to continue?"),
                QMessageBox::Yes | QMessageBox::No);
            if (ret != QMessageBox::Yes) {
                return;
            }
        }
        if (doPrint && psPrtSetting != pageAttr.pageSizeId()) {
            int ret = QMessageBox::warning(
                this, tr("Different paper size"),
                tr("The printer uses a different paper size than the drawing.\n"
                   "Do you want to continue?"),
                QMessageBox::Yes | QMessageBox::No);
            if (ret != QMessageBox::Yes) {
                return;
            }
        }
    }

    PagePrinter::print(getViewProviderPage(), printer);
}

// static routine to print all pages in a document.  Used by PrintAll command in Command.cpp
void MDIViewPage::printAll(QPrinter* printer, App::Document* doc)
{
    PagePrinter::printAll(printer, doc);
}

PyObject* MDIViewPage::getPyObject()
{
    if (!pythonObject) {
        pythonObject = new MDIViewPagePy(this);
    }

    Py_INCREF(pythonObject);
    return pythonObject;
}

void MDIViewPage::contextMenuEvent(QContextMenuEvent* event)
{
    if (!isContextualMenuEnabled) {
        return;
    }

    QMenu menu;

    if (!addSelectionGroups(menu)) {
        addPageGroup(menu);
    }
    menu.exec(event->globalPos());
}

template<typename T>
static bool hasWholeSelectionOf()
{
    for (auto& sel : Gui::Selection().getSelectionEx()) {
        auto* obj = sel.getObject();
        if (obj
            && obj->isDerivedFrom<T>()
            && sel.getSubNames().empty()) {
            return true;
        }
    }
    return false;
}

template<typename T>
static bool hasSelectionOfType()
{
    return !Gui::Selection().getObjectsOfType(T::getClassTypeId()).empty();
}

bool MDIViewPage::addSelectionGroups(QMenu& menu)
{
    bool added = false;
    auto ctx = getSelectionContext();

    if (hasSelectionOfType<TechDraw::DrawViewDimension>()) {
        addCommandsByName(menu, {
            "TechDraw_ExtensionIncreaseDecimal",
            "TechDraw_ExtensionDecreaseDecimal",
        });
        menu.addSeparator();
        addCommandsByName(menu, {
            "TechDraw_ExtensionCustomizeFormat",
            "TechDraw_ExtensionInsertDiameter",
            "TechDraw_ExtensionInsertSquare",
            "TechDraw_ExtensionInsertRepetition",
            "TechDraw_ExtensionRemovePrefixChar",
        });
        menu.addSeparator();
        addCommandsByName(menu, {
            "TechDraw_DimensionRepair",
        });
        menu.addSeparator();
        added = true;
    }

    if (hasSelectionOfType<TechDraw::DrawViewBalloon>()) {
        if (addCommandsByName(menu, {
                "TechDraw_ExtensionCustomizeFormat",
            }) > 0) {
            menu.addSeparator();
            added = true;
        }
    }

    if (hasSelectionOfType<TechDraw::DrawLeaderLine>()) {
        if (addCommandsByName(menu, {
                "TechDraw_WeldSymbol",
            }) > 0) {
            menu.addSeparator();
            added = true;
        }
    }

    if (ctx.hasFace) {
        if (addCommandsByName(menu, {
                "TechDraw_AreaDimension",
                "TechDraw_Hatch",
                "TechDraw_GeometricHatch",
            }) > 0) {
            menu.addSeparator();
            added = true;
        }
    }

    if (ctx.hasCircleEdge) {
        if (addCommandsByName(menu, {
                "TechDraw_ExtensionCircleCenterLines",
            }) > 0) {
            menu.addSeparator();
            added = true;
        }
    }

    if (ctx.hasGeomEdge || ctx.hasCosmeticEdge) {
        addCommandsByName(menu, { "TechDraw_DecorateLine" });
        menu.addSeparator();
        added = true;
    }

    if (ctx.hasCosmeticEdge) {
        addCommandsByName(menu, {
            "TechDraw_ExtensionExtendLine",
            "TechDraw_ExtensionShortenLine",
        });
        menu.addSeparator();
        added = true;
    }

    if (hasWholeSelectionOf<TechDraw::DrawViewPart>()) {
        if (hasSelectionOfType<TechDraw::DrawViewSection>()) {
            if (addCommandsByName(menu, {
                    "TechDraw_ExtensionPositionSectionView",
                }) > 0) {
                menu.addSeparator();
                added = true;
            }
        }
        if (addCommandsByName(menu, {
                "TechDraw_ShowAll",
                "TechDraw_ExtensionLockUnlockView",
            }) > 0) {
            menu.addSeparator();
            added = true;
        }
    }

    if (hasWholeSelectionOf<TechDraw::DrawView>()) {
        if (addCommandsByName(menu, {
                "TechDraw_StackTop",
                "TechDraw_StackBottom",
                "TechDraw_StackUp",
                "TechDraw_StackDown",
            }) > 0) {
            menu.addSeparator();
            added = true;
        }
    }

    return added;
}

void MDIViewPage::addPageGroup(QMenu& menu)
{
    menu.addAction(m_toggleGridAction);
    menu.addAction(m_toggleScreenModeAction);
    menu.addAction(m_toggleFrameAction);
    menu.addAction(m_toggleKeepUpdatedAction);
    menu.addSeparator();
    menu.addAction(m_exportSVGAction);
    menu.addAction(m_exportDXFAction);
    menu.addAction(m_exportPDFAction);
    menu.addSeparator();
    menu.addAction(m_printAllAction);

    m_toggleGridAction->setCheckable(true);
    m_toggleGridAction->setChecked(m_vpPage->ShowGrid.getValue());

    m_toggleScreenModeAction->setCheckable(true);
    m_toggleScreenModeAction->setChecked(PreferencesGui::screenMode());

    m_toggleFrameAction->setCheckable(true);
    m_toggleFrameAction->setChecked(m_vpPage->getFrameState());
    m_toggleFrameAction->setEnabled(
        PreferencesGui::getViewFrameMode() == ViewFrameMode::Manual);

    m_toggleKeepUpdatedAction->setCheckable(true);
    m_toggleKeepUpdatedAction->setChecked(
        m_vpPage->getDrawPage()->KeepUpdated.getValue());
}

int MDIViewPage::addCommandsByName(QMenu& menu,
                                   std::initializer_list<const char*> names)
{
    int count = 0;
    auto& mgr = Gui::Application::Instance->commandManager();
    for (const char* name : names) {
        if (Gui::Command* c = mgr.getCommandByName(name)) {
            c->addTo(&menu);
            ++count;
        }
    }
    return count;
}

MDIViewPage::SelectionContext MDIViewPage::getSelectionContext()
{
    SelectionContext ctx;

    auto fillContextForEdge = [&ctx](TechDraw::DrawViewPart* dvp, const std::string& sub) {
        if (dvp && dvp->isCosmeticEdge(sub)) {
            ctx.hasCosmeticEdge = true;
            return;
        }

        ctx.hasGeomEdge = true;
        if (!dvp) {
            return;
        }

        int idx = TechDraw::DrawUtil::getIndexFromName(sub);
        TechDraw::BaseGeomPtr geom = dvp->getGeomByIndex(idx);
        if (geom
            && (geom->getGeomType() == TechDraw::GeomType::CIRCLE
                || geom->getGeomType() == TechDraw::GeomType::ARCOFCIRCLE)) {
            ctx.hasCircleEdge = true;
        }
    };

    for (auto& sel : Gui::Selection().getSelectionEx()) {
        auto* dvp = dynamic_cast<TechDraw::DrawViewPart*>(sel.getObject());
        for (auto& sub : sel.getSubNames()) {
            std::string geomType = TechDraw::DrawUtil::getGeomTypeFromName(sub);
            if (geomType == "Face") {
                ctx.hasFace = true;
            }
            else if (geomType == "Edge") {
                fillContextForEdge(dvp, sub);
            }
        }
    }

    return ctx;
}

void MDIViewPage::toggleFrame() { m_vpPage->toggleFrameState(); }

void MDIViewPage::toggleGrid()
{
    m_vpPage->ShowGrid.setValue(!m_vpPage->ShowGrid.getValue());
}

void MDIViewPage::toggleScreenMode() {
    PreferencesGui::setScreenMode(!PreferencesGui::screenMode());
}

void MDIViewPage::toggleKeepUpdated()
{
    bool state = m_vpPage->getDrawPage()->KeepUpdated.getValue();
    m_vpPage->getDrawPage()->KeepUpdated.setValue(!state);
}

//! Zooms to full page view. This is not the full scene extent.  Objects outside the
//! template will not be included.
void MDIViewPage::viewAll()
{
    auto pageAttr = PagePrinter::getPaperAttributes(getViewProviderPage());
    auto paperRect = QRectF(0, -pageAttr.pageHeight(), pageAttr.pageWidth(), pageAttr.pageHeight());
    m_vpPage->getQGVPage()->fitInView(Rez::guiRect(paperRect), Qt::KeepAspectRatio);
    m_scene->updateScreenScale();
}

QString MDIViewPage::defaultFileName()
{
    const std::string separator{"_"};

    auto doc = getPage()->getDocument();
    std::string docLabel{doc->Label.getValue()};
    std::string pageLabel{getPage()->Label.getValue()};
    auto pageTemplate = dynamic_cast<TechDraw::DrawTemplate*>(getPage()->Template.getValue());
    auto textMap = pageTemplate->EditableTexts.getValues();
    auto drawingNumber = textMap["drawing_number"];
    auto revision = textMap["revision_index"];
    auto defaultName = docLabel + separator + pageLabel + separator + drawingNumber + separator + revision;

    return QString::fromStdString(defaultName);
}

void MDIViewPage::saveSVG(std::string filename)
{
    auto vpp = getViewProviderPage();
    if (!vpp) {
        return;
    }
    PagePrinter::saveSVG(vpp, filename);
}


void MDIViewPage::saveSVG()
{
    const Gui::FileDialog::FilterList filter {
        {QStringLiteral("SVG"), {"*.svg"}},
        Gui::FileDialog::Filter::AllFiles(),
    };
    QString fn =
        Gui::FileDialog::getSaveFileName(Gui::getMainWindow(), QObject::tr("Export page as SVG"),

                                         defaultFileName(), filter);
    if (fn.isEmpty()) {
        return;
    }
    static_cast<void>(blockSelection(true));// avoid to be notified by itself
    saveSVG(fn.toStdString());
    static_cast<void>(blockSelection(false));
}

void MDIViewPage::saveDXF(std::string filename)
{
    PagePrinter::saveDXF(getViewProviderPage(), filename);
}

void MDIViewPage::saveDXF()
{
    const Gui::FileDialog::FilterList filter {
        {QStringLiteral("DXF"), {"*.dxf"}},
        Gui::FileDialog::Filter::AllFiles(),
    };
    QString fn =
        Gui::FileDialog::getSaveFileName(Gui::getMainWindow(), QObject::tr("Export page as DXF"),

                                         defaultFileName(), filter);
    if (fn.isEmpty()) {
        return;
    }
    std::string sFileName = fn.toUtf8().constData();
    saveDXF(sFileName);
}

void MDIViewPage::savePDF(const std::string& filename) const
{
    auto vpp = getViewProviderPage();
    if (!vpp) {
        return;
    }
    PagePrinter::savePDF(vpp, filename);
}


// this is invoked by context menu "export pdf"
void MDIViewPage::slotContextExportPdf()
{
    exportAsPdf();
}

/// common pdf export from all commands
void MDIViewPage::exportAsPdf() const
{
    QString filename = getPdfFileName();
    if (filename.isEmpty()) {
        return;
    }
    Base::FileInfo fi{filename.toStdString()};

    if (fi.exists() && !fi.isWritable()) {
        // Note: this does not protect against the case where the proposed file does not exist yet
        //       and creation of the file will not be permitted (ex attempt to write to restricted
        //       directory).
        QMessageBox::critical(
            Gui::getMainWindow(),
            QObject::tr("Unable to Write File"),
            QObject::tr("FreeCAD is unable to open file %1 for writing.  The file may be open in another program.").arg(filename));
        return;
    }

    savePDF(filename.toUtf8().constData());
}


QString MDIViewPage::getPdfFileName() const
{
    const Gui::FileDialog::FilterList filter {
        {"PDF", {"*.pdf"}},
        Gui::FileDialog::Filter::AllFiles(),
    };
    QString fn =
        Gui::FileDialog::getSaveFileName(Gui::getMainWindow(),
                                         QObject::tr("Export Page as PDF"),
                                         QString(), filter);
    if (fn.isEmpty()) {
        return {};
    }
    return fn;
}


/// a slot for printing all the pages. just redirects to printAllPages
void MDIViewPage::printAll()
{
    MDIViewPage::printAllPages();
}

//static routine for PrintAll command
/// prints all the pages in the active document
void MDIViewPage::printAllPages()
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setFullPage(true);

    QPrintDialog dlg(&printer, Gui::getMainWindow());
    if (dlg.exec() == QDialog::Accepted) {
        App::Document* doc = App::GetApplication().getActiveDocument();
        if (!doc) {
            return;
        }
        if (printer.outputFileName().isEmpty()) {
            PagePrinter::printAll(&printer, doc);
        }
        else {
            PagePrinter::printAllPdf(&printer, doc);
        }
    }
}

/////////////// Selection Routines ///////////////////
// wf: this is never executed???
// needs a signal from Scene? hoverEvent?  Scene does not emit signal for "preselect"
// there is no "preSelect" signal from Gui either.
void MDIViewPage::preSelectionChanged(const QPoint& pos)
{
    QObject* obj = QObject::sender();

    if (!obj) {
        return;
    }

    auto view(dynamic_cast<QGIView*>(obj));
    if (!view) {
        return;
    }

    QGraphicsItem* parent = view->parentItem();
    if (!parent) {
        return;
    }

    TechDraw::DrawView* viewObj = view->getViewObject();
    std::stringstream ss;

    QGIFace* face = dynamic_cast<QGIFace*>(obj);
    QGIEdge* edge = dynamic_cast<QGIEdge*>(obj);
    QGIVertex* vert = dynamic_cast<QGIVertex*>(obj);
    if (edge) {
        ss << "Edge" << edge->getProjIndex();
        //bool accepted =
        static_cast<void>(Gui::Selection().setPreselect(viewObj->getDocument()->getName(),
                                                        viewObj->getNameInDocument(),
                                                        ss.str().c_str(), pos.x(), pos.y(), 0));
    }
    else if (vert) {
        ss << "Vertex" << vert->getProjIndex();
        //bool accepted =
        static_cast<void>(Gui::Selection().setPreselect(viewObj->getDocument()->getName(),
                                                        viewObj->getNameInDocument(),
                                                        ss.str().c_str(), pos.x(), pos.y(), 0));
    }
    else if (face) {
        ss << "Face"
           << face->getProjIndex();//TODO: SectionFaces have ProjIndex = -1. (but aren't selectable?) Problem?
        //bool accepted =
        static_cast<void>(Gui::Selection().setPreselect(viewObj->getDocument()->getName(),
                                                        viewObj->getNameInDocument(),
                                                        ss.str().c_str(), pos.x(), pos.y(), 0));
    }
    else {
        ss << "";
        Gui::Selection().setPreselect(viewObj->getDocument()->getName(),
                                      viewObj->getNameInDocument(), ss.str().c_str(), pos.x(),
                                      pos.y(), 0);
    }
}

//flag to prevent selection activity within mdivp
void MDIViewPage::blockSceneSelection(const bool isBlocked) { isSelectionBlocked = isBlocked; }


//Set all QGIViews to unselected state
void MDIViewPage::clearSceneSelection()
{
    m_orderedSceneSelection.clear();

    std::vector<QGIView*> views = m_scene->getViews();

    // Iterate through all views and unselect all
    for (std::vector<QGIView*>::iterator it = views.begin(); it != views.end(); ++it) {
        QGIView* item = *it;
        if (item->getGroupSelection()) {
            item->setGroupSelection(false);
            item->updateView();
        }
    }
    for (auto* sketch : m_scene->getSketches()) {
        sketch->setGroupSelection(false);
    }
}

//!Update QGIView's selection state based on Selection made outside Drawing Interface
void MDIViewPage::selectQGIView(App::DocumentObject *obj, bool isSelected,
                                const std::vector<std::string> &subNames)
{
    QGIView* view = m_scene->findQViewForDocObj(obj);
    if (view) {
        view->setGroupSelection(isSelected, subNames);
        view->updateView();
    }
    else if (auto* sketch = m_scene->findSketchForDocObj(obj)) {
        sketch->setGroupSelection(isSelected);
    }
}

//! invoked by selection change made in Tree via father MDIView. Selects the
//! scene item corresponding to the tree's SelectionChange
//really "onTreeSelectionChanged"
void MDIViewPage::onSelectionChanged(const Gui::SelectionChanges& msg)
{
    blockSceneSelection(true);

    if (msg.Type == Gui::SelectionChanges::ClrSelection || msg.Type == Gui::SelectionChanges::SetSelection) {
        clearSceneSelection();

        if (msg.Type == Gui::SelectionChanges::SetSelection) {
            std::vector<Gui::SelectionObject> selObjs = Gui::Selection().getSelectionEx(msg.pDocName);
            for (auto &so : selObjs) {
                App::DocumentObject *docObj = so.getObject();
                if (docObj->isDerivedFrom<TechDraw::DrawView>()
                    || TechDraw::DrawPage::isSketch(docObj)) {
                    selectQGIView(docObj, true, so.getSubNames());
                }
            }
        }
    }
    else if (msg.Type == Gui::SelectionChanges::AddSelection || msg.Type == Gui::SelectionChanges::RmvSelection) {
        App::DocumentObject *docObj = msg.Object.getSubObject();
        if (docObj->isDerivedFrom<TechDraw::DrawView>()
            || TechDraw::DrawPage::isSketch(docObj)) {
            bool isSelected = msg.Type != Gui::SelectionChanges::RmvSelection;
            selectQGIView(docObj, isSelected, std::vector(1, std::string(msg.pSubName ? msg.pSubName : "")));
        }
    }

    blockSceneSelection(false);
}

//! maintain QGScene selected items in selection order.  m_orderedSceneSelection
//! contains a list of selected items.  The list is ordered by "time" of selection.
void MDIViewPage::sceneSelectionManager()
{
    QList<QGraphicsItem*> sceneSelectedItems = m_scene->selectedItems();

    if (sceneSelectedItems.isEmpty()) {
        //clear selected scene items
        m_orderedSceneSelection.clear();//TODO: need to signal somebody?  Tree? handled elsewhere
        return;
    }

    if (m_orderedSceneSelection.isEmpty() && !sceneSelectedItems.isEmpty()) {
        // if the ordered list is empty, but we have selected items in the scene,
        // add the first selected item to the ordered list? why only front?
        m_orderedSceneSelection.push_back(sceneSelectedItems.front());
        return;
    }

    //add to m_orderedSceneSelection anything that is in our scene selection list
    for (auto selectedItem : sceneSelectedItems) {
        bool found = false;
        for (auto listItem : std::as_const(m_orderedSceneSelection)) {
            if (selectedItem == listItem) {
                found = true;
                break;
            }
        }
        if (!found) {
            m_orderedSceneSelection.push_back(selectedItem);
            break;
        }
    }

    //remove items from m_orderedSceneSelection that are not in our scene selection list
    QList<QGraphicsItem*> m_new;
    for (auto listItem : std::as_const(m_orderedSceneSelection)) {
        for (auto selectedItem : sceneSelectedItems) {
            if (listItem == selectedItem) {
                m_new.push_back(listItem);
                break;
            }
        }
    }
    m_orderedSceneSelection = m_new;
}

// for context menus. Right click can add to selection, but not remove from selection.
// this is the same as Sketcher WB
void MDIViewPage::selectOnRightPress(QGraphicsItem* item)
{
    while (item
           && !dynamic_cast<QGIView*>(item)
           && !dynamic_cast<QGIEdge*>(item)
           && !dynamic_cast<QGIVertex*>(item)
           && !dynamic_cast<QGIFace*>(item)
           && !dynamic_cast<QGIDatumLabel*>(item)
           && !dynamic_cast<QGMText*>(item)) {
        item = item->parentItem();
    }
    if (!item) {
        return;
    }
    blockSceneSelection(true);
    addSceneItemToTreeSel(item, Gui::Selection().getSelectionEx());
    blockSceneSelection(false);
}

//! update Tree Selection from QGraphicsScene selection. on exit, the tree
//! select and scene select should match.  Called every time an item is selected or
//! deselected in the scene.
// triggered by m_scene signal
void MDIViewPage::sceneSelectionChanged()
{
    sceneSelectionManager();

    if (isSelectionBlocked) {
        return;
    }

    std::vector<Gui::SelectionObject> treeSel = Gui::Selection().getSelectionEx();
    // should this not be looking at m_scene->selectedItems(), ie the current state, rather than
    // the stored state?
    QList<QGraphicsItem*> sceneSel = m_orderedSceneSelection;

    bool saveBlock = blockSelection(true);// block selectionChanged signal from Tree/Observer
    blockSceneSelection(true);

    if (sceneSel.empty()) {
        if (!treeSel.empty()) {
            Gui::Selection().clearSelection();
        }
    }
    else {
        for (auto& sel : treeSel) {
            // unselect the stored items
            removeUnselectedTreeSelection(sceneSel, sel);
        }

        for (auto* item : sceneSel) {
            addSceneItemToTreeSel(item, treeSel);
        }
    }

    blockSceneSelection(false);
    blockSelection(saveBlock);
}

//Note: Qt says: "no guarantee of selection order"!!!
void MDIViewPage::setTreeToSceneSelect()
{
    bool saveBlock = blockSelection(true);// block selectionChanged signal from Tree/Observer
    blockSceneSelection(true);
    Gui::Selection().clearSelection();

    for (auto* scene : m_orderedSceneSelection) {
        if (auto* sketchItem = dynamic_cast<QGISketch*>(scene)) {
            auto* sketch = sketchItem->getSketchObject();
            if (sketch && !sketch->isRemoving()) {
                Gui::Selection().addSelection(sketch->getDocument()->getName(),
                                              sketch->getNameInDocument());
            }
            continue;
        }

        auto* itemView = dynamic_cast<QGIView*>(scene);
        if (!itemView) {
            auto* parent = dynamic_cast<QGIView*>(scene->parentItem());
            if (!parent) {
                return;
            }
            TechDraw::DrawView* viewObj = parent->getViewObject();
            if (!viewObj) {
                continue;
            }
            const char* doc_name = viewObj->getDocument()->getName();
            const char* obj_name = viewObj->getNameInDocument();

            auto* edge = dynamic_cast<QGIEdge*>(scene);
            auto* vert = dynamic_cast<QGIVertex*>(scene);
            auto* face = dynamic_cast<QGIFace*>(scene);
            if (edge || vert || face) {
                std::string ssn = getSceneSubName(scene);

                Gui::Selection().addSelection(doc_name, obj_name, ssn.c_str());
                showStatusMsg(doc_name, obj_name, ssn.c_str());
                return;
            }
            else if (dynamic_cast<QGIDatumLabel*>(scene) || dynamic_cast<QGMText*>(scene)) {
                if (!obj_name) {//can happen during undo/redo if Dim is selected???
                    continue;
                }

                Gui::Selection().addSelection(doc_name, obj_name);
            }
        }
        else {
            TechDraw::DrawView* viewObj = itemView->getViewObject();
            if (viewObj && !viewObj->isRemoving()) {
                const char* doc_name = viewObj->getDocument()->getName();
                const char* obj_name = viewObj->getNameInDocument();

                Gui::Selection().addSelection(doc_name, obj_name);
                showStatusMsg(doc_name, obj_name, "");
            }
        }
    }

    blockSceneSelection(false);
    blockSelection(saveBlock);
}

std::string MDIViewPage::getSceneSubName(QGraphicsItem* scene)
{
    auto* edge = dynamic_cast<QGIEdge*>(scene);
    auto* vert = dynamic_cast<QGIVertex*>(scene);
    auto* face = dynamic_cast<QGIFace*>(scene);
    if (edge || vert || face) {
        auto* viewItem = dynamic_cast<QGIView*>(scene->parentItem());
        if (viewItem) {
            std::stringstream ss;
            if (edge) { ss << "Edge" << edge->getProjIndex(); }
            else if (vert) { ss << "Vertex" << vert->getProjIndex(); }
            else { ss << "Face" << face->getProjIndex(); }

            return ss.str();
        }
    }
    return "";
}

// adds scene to core selection if it's not in already.
void MDIViewPage::addSceneItemToTreeSel(QGraphicsItem* sn, [[maybe_unused]]std::vector<Gui::SelectionObject> treeSel)
{
    if (auto* sketchItem = dynamic_cast<QGISketch*>(sn)) {
        auto* sketch = sketchItem->getSketchObject();
        if (sketch && !sketch->isRemoving() && !Gui::Selection().isSelected(sketch)) {
            Gui::Selection().addSelection(sketch->getDocument()->getName(),
                                          sketch->getNameInDocument());
            showStatusMsg(sketch->getDocument()->getName(), sketch->getNameInDocument(), "");
        }
        return;
    }

    auto* itemView = dynamic_cast<QGIView*>(sn);
    if (!itemView) {
        auto* parent = dynamic_cast<QGIView*>(sn->parentItem());
        if (!parent) {
            return;
        }
        TechDraw::DrawView* viewObj = parent->getViewObject();
        if (!viewObj) {
            return;
        }

        const char* doc_name = viewObj->getDocument()->getName();
        const char* obj_name = viewObj->getNameInDocument();
        std::string sub_name;

        if (dynamic_cast<QGIEdge*>(sn) || dynamic_cast<QGIVertex*>(sn) || dynamic_cast<QGIFace*>(sn)) {
            sub_name = getSceneSubName(sn);
        }

        else if (dynamic_cast<QGIDatumLabel*>(sn) || dynamic_cast<QGMText*>(sn)) {
            if (!obj_name) {//can happen during undo/redo if Dim is selected???
                return;
            }
        }
        else { // are there other cases?
            return;
        }

        if (!Gui::Selection().isSelected(viewObj, sub_name.c_str())) {
            Gui::Selection().addSelection(doc_name, obj_name, sub_name.c_str());
            showStatusMsg(doc_name, obj_name, sub_name.c_str());
        }
    }
    else {
        TechDraw::DrawView* viewObj = itemView->getViewObject();
        if (viewObj && !viewObj->isRemoving()) {
            const char* doc_name = viewObj->getDocument()->getName();
            const char* obj_name = viewObj->getNameInDocument();

            if (!Gui::Selection().isSelected(viewObj)) {
                Gui::Selection().addSelection(doc_name, obj_name);
                showStatusMsg(doc_name, obj_name, "");
            }
        }
    }
}

// remove tree selection if it is no longer selected in the scene
void MDIViewPage::removeUnselectedTreeSelection(QList<QGraphicsItem*> sceneSelectedItems,
                                                Gui::SelectionObject& treeSelection)
{
    std::string selDocName = treeSelection.getDocName();
    App::DocumentObject* selObj = treeSelection.getObject();

    // If the selected item is not a geometry item (vertex/edge/face) then the
    // loop on subnames below will not handle the item and it will not be removed.
    if (treeSelection.getSubNames().empty()) {
        bool matchFound{false};
        for (auto& sceneItem : sceneSelectedItems) {
            if (auto* sketchItem = dynamic_cast<QGISketch*>(sceneItem)) {
                auto* sketch = sketchItem->getSketchObject();
                if (sketch && selDocName == sketch->getDocument()->getName()
                    && selObj == sketch) {
                    matchFound = true;
                    break;
                }
                continue;
            }

            auto* itemView = dynamic_cast<QGIView*>(sceneItem);
            if (!itemView) {
                continue;
            }
            auto itemFeature = itemView->getViewObject();
            auto itemDocName = itemFeature->getDocument()->getName();
            if (selDocName == itemDocName && selObj == itemFeature) {
                matchFound = true;
                break;
            }
        }
        if (!matchFound) {
            Gui::Selection().rmvSelection(treeSelection.getDocName(), treeSelection.getObject()->getNameInDocument());
        }
        return;
    }

    for (auto& sub : treeSelection.getSubNames()) {
        bool found = false;
        for (auto& sceneItem : sceneSelectedItems) {
            auto* itemView = dynamic_cast<QGIView*>(sceneItem);
            if (!itemView) {
                auto* parent = dynamic_cast<QGIView*>(sceneItem->parentItem());
                if (!parent) {
                    // neither sceneItem or its parent are Views
                    continue;
                }
                TechDraw::DrawView* viewObj = parent->getViewObject();
                if (!viewObj) {
                    continue;
                }

                const char* doc_name = viewObj->getDocument()->getName();
                const char* obj_name = viewObj->getNameInDocument();
                std::string sub_name;

                if (dynamic_cast<QGIEdge*>(sceneItem) || dynamic_cast<QGIVertex*>(sceneItem) || dynamic_cast<QGIFace*>(sceneItem)) {
                    sub_name = getSceneSubName(sceneItem);
                }

                else if (dynamic_cast<QGIDatumLabel*>(sceneItem) || dynamic_cast<QGMText*>(sceneItem)) {
                    if (!obj_name) {//can happen during undo/redo if Dim is selected???
                        continue;
                    }
                }
                else { // are there other cases?
                    continue;
                }

                if (selDocName == doc_name && selObj == viewObj && sub == sub_name) {
                    found = true;
                    break;
                }
            }
            else {
                TechDraw::DrawView* viewObj = itemView->getViewObject();
                if (viewObj && !viewObj->isRemoving()) {
                    const char* doc_name = viewObj->getDocument()->getName();

                    if (selDocName == doc_name && selObj == viewObj) {
                        found = true;
                        break;
                    }
                }
            }
        }
        if (!found) {
            Gui::Selection().rmvSelection(treeSelection.getDocName(), treeSelection.getObject()->getNameInDocument());
        }
    }
}

bool MDIViewPage::compareSelections(std::vector<Gui::SelectionObject> treeSel,
                                    QList<QGraphicsItem*> sceneSel)
{
    if (treeSel.empty() && sceneSel.empty()) {
        return true;
    }
    else if (treeSel.empty() && !sceneSel.empty()) {
        return false;
    }
    else if (!treeSel.empty() && sceneSel.empty()) {
        return false;
    }

    int treeCount = 0;
    int subCount = 0;
    int sceneCount = 0;
    int ppCount = 0;

    std::vector<std::string> treeNames;
    std::vector<std::string> sceneNames;

    for (auto tn : treeSel) {
        if (tn.getObject()->isDerivedFrom<TechDraw::DrawView>()) {
            std::string s = tn.getObject()->getNameInDocument();
            treeNames.push_back(s);
            subCount += tn.getSubNames().size();
        }
    }
    std::sort(treeNames.begin(), treeNames.end());
    treeCount = treeNames.size();

    for (auto sn : sceneSel) {
        QGIView* itemView = dynamic_cast<QGIView*>(sn);
        if (!itemView) {
            QGIDatumLabel* dl = dynamic_cast<QGIDatumLabel*>(sn);
            QGIPrimPath* pp = dynamic_cast<QGIPrimPath*>(sn);//count Vertex/Edge/Face
            if (pp) {
                ppCount++;
            }
            else if (dl) {
                //get dim associated with this label
                QGraphicsItem* qgi = dl->parentItem();
                if (qgi) {
                    QGIViewDimension* vd = dynamic_cast<QGIViewDimension*>(qgi);
                    if (vd) {
                        std::string s = vd->getViewNameAsString();
                        sceneNames.push_back(s);
                    }
                }
            }
        }
        else {
            std::string s = itemView->getViewNameAsString();
            sceneNames.push_back(s);
        }
    }
    std::sort(sceneNames.begin(), sceneNames.end());
    sceneCount = sceneNames.size();

    //different # of DrawView* vs QGIV*
    if (sceneCount != treeCount) {
        return false;
    }

    // even of counts match, have to check that names in scene == names in tree
    auto treePtr = treeNames.begin();
    for (auto& s : sceneNames) {
        if (s == (*treePtr)) {
            treePtr++;
            continue;
        }
        else {
            return false;
        }
    }

    //Objects all match, check subs
    if (subCount != ppCount) {
        return false;
    }

    return true;
}

///////////////////end Selection Routines //////////////////////

void MDIViewPage::showStatusMsg(const char* string1, const char* string2, const char* string3) const
{
    QString msg = QStringLiteral("%1 %2.%3.%4 ")
                      .arg(tr("Selected:"), QString::fromUtf8(string1), QString::fromUtf8(string2),
                           QString::fromUtf8(string3));
    if (Gui::getMainWindow()) {
        Gui::getMainWindow()->showMessage(msg, 6000);
    }
}

void MDIViewPage::setDimensionsSelectability(bool val)
{
    for (auto scene : m_scene->items()) {
        auto* dl = dynamic_cast<QGIDatumLabel*>(scene);
        if (dl) {
            dl->setSelectability(val);
        }
    }
}


// ----------------------------------------------------------------------------

void MDIViewPagePy::init_type()
{
    behaviors().name("MDIViewPagePy");
    behaviors().doc("Python binding class for the MDI view page class");
    // you must have overwritten the virtual functions
    behaviors().supportRepr();
    behaviors().supportGetattr();
    behaviors().supportSetattr();

    add_varargs_method("getPage", &MDIViewPagePy::getPage,
                       "getPage() returns the page being displayed");
    add_varargs_method("cast_to_base", &MDIViewPagePy::cast_to_base,
                       "cast_to_base() cast to MDIView class");
    behaviors().readyType();
}

MDIViewPagePy::MDIViewPagePy(MDIViewPage* mdi) : base(mdi) {}

MDIViewPagePy::~MDIViewPagePy() {}

Py::Object MDIViewPagePy::repr()
{
    if (!getMDIViewPagePtr()) {
        throw Py::RuntimeError("Cannot print representation of deleted object");
    }

    return Py::String("MDI view page");
}

// Since with PyCXX it is not possible to make a sub-class of MDIViewPy
// a trick is to use MDIViewPy as class member and override getattr() to
// join the attributes of both classes. This way all methods of MDIViewPy
// appear for SheetViewPy, too.
Py::Object MDIViewPagePy::getattr(const char* attrName)
{
    if (!getMDIViewPagePtr()) {
        std::ostringstream s_out;
        s_out << "Cannot access attribute '" << attrName << "' of deleted object";
        throw Py::RuntimeError(s_out.str());
    }
    std::string name(attrName);
    if (name == "__dict__" || name == "__class__") {
        Py::Dict dict_self(BaseType::getattr("__dict__"));
        Py::Dict dict_base(base.getattr("__dict__"));
        for (const auto& it : dict_base) {
            dict_self.setItem(it.first, it.second);
        }
        return dict_self;
    }

    try {
        return BaseType::getattr(attrName);
    }
    catch (Py::AttributeError& e) {
        e.clear();
        return base.getattr(attrName);
    }
}

MDIViewPage* MDIViewPagePy::getMDIViewPagePtr()
{
    return qobject_cast<MDIViewPage*>(base.getMDIViewPtr());
}

Py::Object MDIViewPagePy::getPage(const Py::Tuple& args)
{
    if (!PyArg_ParseTuple(args.ptr(), "")) {
        throw Py::Exception();
    }
    return Py::asObject(new TechDraw::DrawPagePy(getMDIViewPagePtr()->getPage()));
}

Py::Object MDIViewPagePy::cast_to_base(const Py::Tuple&)
{
    return Gui::MDIViewPy::create(base.getMDIViewPtr());
}

#include <Mod/TechDraw/Gui/moc_MDIViewPage.cpp>
