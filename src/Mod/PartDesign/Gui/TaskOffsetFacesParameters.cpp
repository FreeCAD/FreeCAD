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


#include <iomanip>
#include <limits>

#include <QAction>
#include <QListWidget>

#include <BRepAdaptor_Surface.hxx>
#include <BRepGProp_Face.hxx>
#include <TopoDS.hxx>
#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>

#include <Base/Interpreter.h>
#include <App/Document.h>
#include <App/DocumentObject.h>
#include <Gui/Command.h>
#include <Gui/Selection/Selection.h>
#include <Gui/ViewProvider.h>
#include <Mod/PartDesign/App/FeatureOffsetFaces.h>

#include "ui_TaskOffsetFacesParameters.h"
#include "TaskOffsetFacesParameters.h"

using namespace PartDesignGui;
using namespace Gui;

/* TRANSLATOR PartDesignGui::TaskOffsetFacesParameters */

TaskOffsetFacesParameters::TaskOffsetFacesParameters(ViewProviderDressUp* DressUpView, QWidget* parent)
    : TaskDressUpParameters(DressUpView, false, true, false, true, parent)
    , ui(new Ui_TaskOffsetFacesParameters)
{
    addContainerWidget();
    initControls();

    setupGizmos(DressUpView);
}

void TaskOffsetFacesParameters::addContainerWidget()
{
    // we need a separate container widget to add all controls to
    proxy = new QWidget(this);
    ui->setupUi(proxy);
    this->groupLayout()->addWidget(proxy);
}

void TaskOffsetFacesParameters::initControls()
{
    auto offsetFaces = getObject<PartDesign::OffsetFaces>();

    ui->Offset->setValue(offsetFaces->Offset.getValue());
    ui->Offset->selectAll();
    QMetaObject::invokeMethod(ui->Offset, "setFocus", Qt::QueuedConnection);

    // Bind input fields to properties
    ui->Offset->bind(offsetFaces->Offset);

    std::vector<std::string> strings = offsetFaces->Base.getSubValues();
    for (const auto& string : strings) {
        ui->listWidgetReferences->addItem(QString::fromStdString(string));
    }

    setupConnections();

    if (strings.empty()) {
        setSelectionMode(refSel);
    }
    else {
        hideOnError();
    }
}

void TaskOffsetFacesParameters::setupConnections()
{
    // clang-format off
    QMetaObject::connectSlotsByName(this);

    connect(ui->Offset, qOverload<double>(&Gui::QuantitySpinBox::valueChanged),
            this, &TaskOffsetFacesParameters::onOffsetChanged);
    connect(ui->buttonRefSel, &QToolButton::toggled,
            this, &TaskOffsetFacesParameters::onButtonRefSel);

    // Create context menu
    createDeleteAction(ui->listWidgetReferences);
    connect(deleteAction, &QAction::triggered, this, &TaskOffsetFacesParameters::onRefDeleted);

    connect(ui->listWidgetReferences, &QListWidget::currentItemChanged,
            this, &TaskOffsetFacesParameters::setSelection);
    connect(ui->listWidgetReferences, &QListWidget::itemClicked,
            this, &TaskOffsetFacesParameters::setSelection);
    connect(ui->listWidgetReferences, &QListWidget::itemDoubleClicked,
            this, &TaskOffsetFacesParameters::doubleClicked);
    // clang-format on
}

void TaskOffsetFacesParameters::onSelectionChanged(const Gui::SelectionChanges& msg)
{
    if (msg.Type == Gui::SelectionChanges::AddSelection) {
        if (selectionMode == refSel) {
            referenceSelected(msg, ui->listWidgetReferences);
            setGizmoPositions();
        }
    }
    else if (msg.Type == Gui::SelectionChanges::ClrSelection) {
        setGizmoPositions();
    }
}

void TaskOffsetFacesParameters::setButtons(const selectionModes mode)
{
    ui->buttonRefSel->setChecked(mode == refSel);
    ui->buttonRefSel->setText(mode == refSel ? stopSelectionLabel() : startSelectionLabel());
}

void TaskOffsetFacesParameters::onRefDeleted()
{
    TaskDressUpParameters::deleteRef(ui->listWidgetReferences);
    setGizmoPositions();
}

PartDesign::OffsetFaces* TaskOffsetFacesParameters::onBeforeChange()
{
    setButtons(none);
    setupTransaction();
    return getObject<PartDesign::OffsetFaces>();
}

void TaskOffsetFacesParameters::onAfterChange(PartDesign::OffsetFaces* obj)
{
    obj->recomputeFeature();
    // hide the feature if there was a computation error
    hideOnError();
}

void TaskOffsetFacesParameters::onOffsetChanged(double value)
{
    if (PartDesign::OffsetFaces* offsetFaces = onBeforeChange()) {
        offsetFaces->Offset.setValue(value);
        onAfterChange(offsetFaces);
    }
}

double TaskOffsetFacesParameters::getOffset() const
{
    return ui->Offset->value().getValue();
}

TaskOffsetFacesParameters::~TaskOffsetFacesParameters()
{
    try {
        Gui::Selection().clearSelection();
        Gui::Selection().rmvSelectionGate();
    }
    catch (const Py::Exception&) {
        Base::PyException e;  // extract the Python error text
        e.reportException();
    }
}

void TaskOffsetFacesParameters::changeEvent(QEvent* e)
{
    TaskBox::changeEvent(e);
    if (e->type() == QEvent::LanguageChange) {
        ui->retranslateUi(proxy);
    }
}

void TaskOffsetFacesParameters::apply()
{
    // Alert user if he created an empty feature
    if (ui->listWidgetReferences->count() == 0) {
        std::string text = tr("Empty offset faces created").toStdString();
        Base::Console().warning("{}\n", text);
    }
}

void TaskOffsetFacesParameters::setupGizmos(ViewProviderDressUp* vp)
{
    if (!GizmoContainer::isEnabled()) {
        return;
    }

    linearGizmo = new Gui::LinearGizmo(ui->Offset);

    gizmoContainer = GizmoContainer::create({linearGizmo}, vp);

    setGizmoPositions();
    showDraggerHints();
}

void TaskOffsetFacesParameters::setGizmoPositions()
{
    if (!gizmoContainer) {
        return;
    }

    std::vector<Part::TopoShape> faces;
    if (auto offsetFaces = getObject<PartDesign::OffsetFaces>()) {
        try {
            faces = offsetFaces->getFaces(offsetFaces->getBaseTopoShape());
        }
        catch (const Base::Exception&) {
            faces.clear();
        }
    }
    if (faces.empty()) {
        gizmoContainer->visible = false;
        return;
    }
    gizmoContainer->visible = true;

    // position and outward normal at the parametric mid point of the first face
    const TopoDS_Face face = TopoDS::Face(faces[0].getShape());
    BRepAdaptor_Surface surface(face, true);
    double u = (surface.FirstUParameter() + surface.LastUParameter()) / 2;
    double v = (surface.FirstVParameter() + surface.LastVParameter()) / 2;
    gp_Pnt point;
    gp_Vec normal;
    BRepGProp_Face(face).Normal(u, v, point, normal);
    if (normal.Magnitude() > 0) {
        normal.Normalize();
    }

    linearGizmo->Gizmo::setDraggerPlacement(
        Base::Vector3d(point.X(), point.Y(), point.Z()),
        Base::Vector3d(normal.X(), normal.Y(), normal.Z())
    );
}

//**************************************************************************
//**************************************************************************
// TaskDialog
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

TaskDlgOffsetFacesParameters::TaskDlgOffsetFacesParameters(ViewProviderDressUp* DressUpView)
    : TaskDlgDressUpParameters(DressUpView)
{
    parameter = new TaskOffsetFacesParameters(DressUpView);

    Content.push_back(parameter);
    Content.push_back(preview);
}

TaskDlgOffsetFacesParameters::~TaskDlgOffsetFacesParameters() = default;

bool TaskDlgOffsetFacesParameters::accept()
{
    auto obj = getObject();
    if (!obj->isError()) {
        getViewObject()->showPreviousFeature(false);
    }

    auto panel = dynamic_cast<TaskOffsetFacesParameters*>(parameter);

    FCMD_OBJ_CMD(
        obj,
        "Offset = " << std::setprecision(std::numeric_limits<double>::max_digits10)
                    << panel->getOffset()
    );

    return TaskDlgDressUpParameters::accept();
}

#include "moc_TaskOffsetFacesParameters.cpp"
