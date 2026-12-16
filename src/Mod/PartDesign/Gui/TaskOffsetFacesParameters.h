// SPDX-License-Identifier: LGPL-2.1-or-later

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


#pragma once

#include <Gui/Inventor/Draggers/Gizmo.h>

#include "TaskDressUpParameters.h"

class Ui_TaskOffsetFacesParameters;

namespace Gui
{
class LinearGizmo;
class GizmoContainer;
}  // namespace Gui

namespace PartDesign
{
class OffsetFaces;
}

namespace PartDesignGui
{

class TaskOffsetFacesParameters: public TaskDressUpParameters
{
    Q_OBJECT

public:
    explicit TaskOffsetFacesParameters(ViewProviderDressUp* DressUpView, QWidget* parent = nullptr);
    ~TaskOffsetFacesParameters() override;

    void apply() override;

    double getOffset() const;

private Q_SLOTS:
    void onOffsetChanged(double value);
    void onRefDeleted() override;

protected:
    void setButtons(const selectionModes mode) override;
    void changeEvent(QEvent* e) override;
    void onSelectionChanged(const Gui::SelectionChanges& msg) override;

private:
    void addContainerWidget();
    void initControls();
    void setupConnections();
    PartDesign::OffsetFaces* onBeforeChange();
    void onAfterChange(PartDesign::OffsetFaces* obj);

private:
    std::unique_ptr<Ui_TaskOffsetFacesParameters> ui;

    std::unique_ptr<Gui::GizmoContainer> gizmoContainer;
    Gui::LinearGizmo* linearGizmo = nullptr;
    void setupGizmos(ViewProviderDressUp* vp);
    void setGizmoPositions();
};

/// simulation dialog for the TaskView
class TaskDlgOffsetFacesParameters: public TaskDlgDressUpParameters
{
    Q_OBJECT

public:
    explicit TaskDlgOffsetFacesParameters(ViewProviderDressUp* DressUpView);
    ~TaskDlgOffsetFacesParameters() override;

    /// is called by the framework if the dialog is accepted (Ok)
    bool accept() override;
};

}  // namespace PartDesignGui
