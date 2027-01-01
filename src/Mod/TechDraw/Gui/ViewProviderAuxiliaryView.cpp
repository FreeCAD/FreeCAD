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

#include <FCConfig.h>

# ifdef FC_OS_WIN32
#  include <windows.h>
# endif

#include <App/DocumentObject.h>
#include <Base/Parameter.h>
#include <Gui/Control.h>
#include <Gui/Selection/Selection.h>

#include <Mod/TechDraw/App/DrawAuxiliaryView.h>

#include "TaskAuxiliary.h"
#include "ViewProviderAuxiliaryView.h"
#include "QGIView.h"


using namespace TechDraw;
using namespace TechDrawGui;

PROPERTY_SOURCE(TechDrawGui::ViewProviderAuxiliaryView, TechDrawGui::ViewProviderViewPart)


//**************************************************************************
// Construction/Destruction

ViewProviderAuxiliaryView::ViewProviderAuxiliaryView()
{
}

// void ViewProviderAuxiliaryView::attach(App::DocumentObject *pcFeat)
// {
//     sPixmap = "actions/TechDraw_AuxiliaryView.svg";
//     ViewProviderDrawingView::attach(pcFeat);
// }

//for Feature properties
void ViewProviderAuxiliaryView::updateData(const App::Property* prop)
{
    if (prop == &(getViewObject()->Symbol)) {
        updateGraphic();
    }

    ViewProviderViewPart::updateData(prop);
}

void ViewProviderAuxiliaryView::updateGraphic()
{
    // redraw QGIVP
    QGIView* qgiv = getQView();
    if (qgiv) {
        qgiv->updateView(true);
    }
}

bool ViewProviderAuxiliaryView::setEdit(int ModNum)
{
    if (ModNum != ViewProvider::Default ) {
        return ViewProviderViewPart::setEdit(ModNum);
    }
    if (Gui::Control().activeDialog())  {         //TaskPanel already open!
        return false;
    }
    // clear the selection (convenience)
    Gui::Selection().clearSelection();

    auto dav = dynamic_cast<TechDraw::DrawAuxiliaryView*>(getViewObject());
    if (dav) {
        Gui::Control().showDialog(new TaskDlgAuxiliary(dav));
        return true;
    }
    return false;
}

bool ViewProviderAuxiliaryView::doubleClicked()
{
    setEdit(ViewProvider::Default);
    return true;
}


bool ViewProviderAuxiliaryView::canDelete(App::DocumentObject *obj) const
{
    // an auxiliary view can be deleted
    // that its base view cannot be deleted is handled in its the onDelete() function
    Q_UNUSED(obj)
    return true;
}

TechDraw::DrawAuxiliaryView* ViewProviderAuxiliaryView::getViewObject() const
{
    return dynamic_cast<TechDraw::DrawAuxiliaryView*>(pcObject);
}
