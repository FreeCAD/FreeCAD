// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 Mo-1Kh
// SPDX-FileNotice: Part of the FreeCAD project.
/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#include <QAction>
#include <QMenu>
#include <QMessageBox>
#include <QObject>
#include <QString>

#include <App/Document.h>
#include <Gui/ActionFunction.h>
#include <Gui/Control.h>
#include <Gui/Document.h>
#include <Gui/MainWindow.h>
#include <Gui/Selection/Selection.h>
#include <Mod/TechDraw/App/LineGenerator.h>
#include <Mod/TechDraw/App/LineGroup.h>
#include <Mod/TechDraw/App/LineNameEnum.h>
#include <Mod/TechDraw/App/Preferences.h>

#include "PreferencesGui.h"
#include "QGIView.h"
#include "TaskGeomTolerance.h"
#include "ViewProviderGeomTolerance.h"
#include "ZVALUE.h"

using namespace TechDrawGui;

PROPERTY_SOURCE(TechDrawGui::ViewProviderGeomTolerance, TechDrawGui::ViewProviderDrawingView)

ViewProviderGeomTolerance::ViewProviderGeomTolerance()
{
    sPixmap = "actions/TechDraw_GeometricTolerance";

    static const char* textGroup = "Text Format";
    static const char* frameGroup = "Frame Style";
    static const char* leaderGroup = "Leader Style";

    ADD_PROPERTY_TYPE(Font, (TechDraw::Preferences::labelFont().c_str()), textGroup, App::Prop_None, "Font name for tolerance text");
    ADD_PROPERTY_TYPE(FontSize, (TechDraw::Preferences::dimFontSizeMM()), textGroup, App::Prop_None, "Nominal text height");
    ADD_PROPERTY_TYPE(Color, (PreferencesGui::dimColor()), textGroup, App::Prop_None, "Color of the feature control frame");

    const std::string bodyName = TechDraw::LineGenerator::getLineStandardsBody();
    const char** lineEnums = TechDraw::ISOLineName::ISOLineNameEnums;
    if (bodyName == "ANSI") {
        lineEnums = TechDraw::ANSILineName::ANSILineNameEnums;
    }
    else if (bodyName == "ASME") {
        lineEnums = TechDraw::ASMELineName::ASMELineNameEnums;
    }

    const double thinWeight = TechDraw::LineGroup::getDefaultWidth("Thin");

    FrameLineStyle.setEnums(lineEnums);
    ADD_PROPERTY_TYPE(FrameLineStyle, (1L), frameGroup, App::Prop_None, "Line style of the feature control frame");
    ADD_PROPERTY_TYPE(FrameLineWidth, (thinWeight), frameGroup, App::Prop_None, "Frame border and symbol line width");

    LeaderLineStyle.setEnums(lineEnums);
    ADD_PROPERTY_TYPE(LeaderLineStyle, (1L), leaderGroup, App::Prop_None, "Line style of the leader line");
    ADD_PROPERTY_TYPE(LeaderLineWidth, (thinWeight), leaderGroup, App::Prop_None, "Leader line and arrowhead stroke width");

    StackOrder.setValue(ZVALUE::DIMENSION);
}

bool ViewProviderGeomTolerance::doubleClicked()
{
    if (Gui::Control().activeDialog()) {
        return false;
    }
    if (Gui::Document* guiDoc = getDocument()) {
        return guiDoc->setEdit(this, Gui::ViewProvider::Default);
    }
    return false;
}

void ViewProviderGeomTolerance::setupContextMenu(QMenu* menu, QObject* receiver, const char* member)
{
    if (App::DocumentObject* obj = getObject()) {
        auto* func = new Gui::ActionFunction(menu);
        QAction* act = menu->addAction(
            QObject::tr("Edit %1").arg(QString::fromUtf8(obj->Label.getValue()))
        );
        func->trigger(act, [this]() {
            if (!Gui::Control().activeDialog()) {
                if (Gui::Document* guiDoc = this->getDocument()) {
                    guiDoc->setEdit(this, Gui::ViewProvider::Default);
                }
            }
        });
    }

    ViewProviderDrawingView::setupContextMenu(menu, receiver, member);
}

bool ViewProviderGeomTolerance::setEdit(int ModNum)
{
    if (ModNum != Gui::ViewProvider::Default && ModNum != CreateEditMode) {
        return ViewProviderDrawingView::setEdit(ModNum);
    }
    if (Gui::Control().activeDialog()) {
        return false;
    }

    TechDraw::DrawGeomTolerance* feat = getViewObject();
    if (!feat || !feat->getDocument()) {
        return false;
    }

    const bool isCreateMode = (ModNum == CreateEditMode); // True when called from QGSPage::createGeomTolerance()
    App::Document* appDoc = feat->getDocument();
    if (!isCreateMode && !appDoc->hasPendingTransaction()) {
        const QString cmdName = QObject::tr("Edit %1").arg(
            QString::fromUtf8(feat->Label.getValue())
        );
        appDoc->openTransaction(cmdName.toUtf8().constData());
    }

    Gui::Selection().clearSelection();
    Gui::Control().showDialog(new TaskDlgGeomTolerance(feat, isCreateMode));
    return true;
}

bool ViewProviderGeomTolerance::canDelete(App::DocumentObject* obj) const
{
    Q_UNUSED(obj);
    return true;
}

bool ViewProviderGeomTolerance::onDelete(const std::vector<std::string>& parms)
{
    if (Gui::Document* guiDoc = getDocument(); guiDoc && guiDoc->getInEdit() == this) {
        QMessageBox::warning(
            Gui::getMainWindow(),
            QObject::tr("Cannot Delete"),
            QObject::tr("Cannot delete this geometric tolerance while it is being edited")
        );
        return false;
    }
    return ViewProviderDrawingView::onDelete(parms);
}

void ViewProviderGeomTolerance::onChanged(const App::Property* prop)
{
    if ((prop == &Font) || (prop == &FontSize) || (prop == &Color)
        || (prop == &FrameLineStyle) || (prop == &FrameLineWidth)
        || (prop == &LeaderLineStyle) || (prop == &LeaderLineWidth)) {
        if(QGIView* qgiv = getQView()) {
            qgiv->updateView(true);
        }
    }

    ViewProviderDrawingView::onChanged(prop);
}

TechDraw::DrawGeomTolerance* ViewProviderGeomTolerance::getViewObject() const
{
    return freecad_cast<TechDraw::DrawGeomTolerance*>(pcObject);
}
