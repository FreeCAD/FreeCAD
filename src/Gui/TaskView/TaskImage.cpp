// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2023 Werner Mayer <wmayer[at]users.sourceforge.net>     *
 *                                                                         *
 *   This file is part of FreeCAD.                                         *
 *                                                                         *
 *   FreeCAD is free software: you can redistribute it and/or modify it    *
 *   under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1 of the  *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   FreeCAD is distributed in the hope that it will be useful, but        *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
 *   Lesser General Public License for more details.                       *
 *                                                                         *
 *   You should have received a copy of the GNU Lesser General Public      *
 *   License along with FreeCAD. If not, see                               *
 *   <https://www.gnu.org/licenses/>.                                      *
 *                                                                         *
 **************************************************************************/

#include <QDialog>
#include <QPushButton>
#include <QAction>
#include <QKeyEvent>
#include <map>
#include <Inventor/SoPickedPoint.h>
#include <Inventor/events/SoLocation2Event.h>
#include <Inventor/events/SoButtonEvent.h>
#include <Inventor/events/SoMouseButtonEvent.h>
#include <Inventor/events/SoKeyboardEvent.h>

#include <Base/Console.h>
#include <Base/Precision.h>
#include <Base/Quantity.h>
#include <Base/Tools.h>
#include <Base/UnitsApi.h>
#include <App/Document.h>
#include <Gui/Application.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Camera.h>
#include <Gui/Document.h>
#include <Gui/EditableDatumLabel.h>
#include <Gui/InputHint.h>
#include <Gui/MainWindow.h>
#include <Gui/View3DInventor.h>
#include <Gui/View3DInventorViewer.h>
#include <Gui/ViewProviderDocumentObject.h>
#include <Gui/TaskView/TaskView.h>

#include "../ViewProviderImagePlane.h"
#include "TaskImage.h"
#include "ui_TaskImage.h"


using namespace Gui;

/* TRANSLATOR Gui::TaskImage */

TaskImage::TaskImage(Image::ImagePlane* obj, QWidget* parent)
    : QWidget(parent)
    , ui(new Ui_TaskImage)
    , feature(obj)
    , aspectRatio(1.0)
{
    ui->setupUi(this);
    ui->groupBoxCalibration->hide();

    int decimals = Base::UnitsApi::getDecimals();
    ui->spinBoxCropLeft->setDecimals(decimals);
    ui->spinBoxCropRight->setDecimals(decimals);
    ui->spinBoxCropTop->setDecimals(decimals);
    ui->spinBoxCropBottom->setDecimals(decimals);

    // Preference-backed default; see onSave() in accept() and cropPreviewTransparencyDefault().
    ui->spinBoxCropPreview->setValue(cropPreviewTransparencyDefault());
    ui->sliderCropPreview->setValue(ui->spinBoxCropPreview->value());

    initialiseTransparency();

    // NOLINTNEXTLINE
    aspectRatio = obj->XSize.getValue() / obj->YSize.getValue();

    connectSignals();
}

TaskImage::~TaskImage()
{
    if (!feature.expired() && scale) {
        if (scale->isActive()) {
            scale->deactivate();
        }
        scale->deleteLater();
    }

    if (auto vp = getViewProvider()) {
        vp->setCropPreviewActive(false);
    }
}

void TaskImage::connectSignals()
{
    // clang-format off
    connect(ui->Reverse_checkBox, &QCheckBox::clicked,
        this, &TaskImage::onPreview);
    connect(ui->XY_radioButton, &QRadioButton::clicked,
        this, &TaskImage::onPreview);
    connect(ui->XZ_radioButton, &QRadioButton::clicked,
        this, &TaskImage::onPreview);
    connect(ui->YZ_radioButton, &QRadioButton::clicked,
        this, &TaskImage::onPreview);
    connect(ui->spinBoxZ, qOverload<double>(&QuantitySpinBox::valueChanged),
        this, &TaskImage::onPreview);
    connect(ui->spinBoxX, qOverload<double>(&QuantitySpinBox::valueChanged),
        this, &TaskImage::onPreview);
    connect(ui->spinBoxY, qOverload<double>(&QuantitySpinBox::valueChanged),
        this, &TaskImage::onPreview);
    connect(ui->spinBoxRotation, qOverload<double>(&QuantitySpinBox::valueChanged),
        this, &TaskImage::onPreview);
    connect(ui->spinBoxTransparency, qOverload<int>(&QSpinBox::valueChanged),
        this, &TaskImage::changeTransparency);
    connect(ui->sliderTransparency, qOverload<int>(&QSlider::valueChanged),
        this, &TaskImage::changeTransparency);

    connect(ui->spinBoxWidth, qOverload<double>(&QuantitySpinBox::valueChanged),
        this, &TaskImage::changeWidth);
    connect(ui->spinBoxHeight, qOverload<double>(&QuantitySpinBox::valueChanged),
        this, &TaskImage::changeHeight);
    connect(ui->pushButtonScale, &QPushButton::clicked,
        this, &TaskImage::onInteractiveScale);
    connect(ui->pushButtonApply, &QPushButton::clicked,
        this, &TaskImage::acceptScale);
    connect(ui->pushButtonCancel, &QPushButton::clicked,
        this, &TaskImage::rejectScale);
    connect(ui->spinBoxCropLeft, qOverload<double>(&QDoubleSpinBox::valueChanged),
        this, &TaskImage::changeCropLeft);
    connect(ui->spinBoxCropRight, qOverload<double>(&QDoubleSpinBox::valueChanged),
        this, &TaskImage::changeCropRight);
    connect(ui->spinBoxCropTop, qOverload<double>(&QDoubleSpinBox::valueChanged),
        this, &TaskImage::changeCropTop);
    connect(ui->spinBoxCropBottom, qOverload<double>(&QDoubleSpinBox::valueChanged),
        this, &TaskImage::changeCropBottom);
    connect(ui->sliderCropPreview, qOverload<int>(&QSlider::valueChanged),
        this, &TaskImage::changeCropPreviewTransparency);
    connect(ui->spinBoxCropPreview, qOverload<int>(&QSpinBox::valueChanged),
        this, &TaskImage::changeCropPreviewTransparency);
    connect(ui->pushButtonResetCrop, &QPushButton::clicked,
        this, &TaskImage::resetCrop);
    // clang-format on
}

void TaskImage::initialiseTransparency()
{
    // NOLINTBEGIN
    auto vp = Application::Instance->getViewProvider(feature.get());
    App::Property* prop = vp->getPropertyByName("Transparency");
    if (prop && prop->isDerivedFrom<App::PropertyInteger>()) {
        auto Transparency = static_cast<App::PropertyInteger*>(prop);
        ui->spinBoxTransparency->setValue(Transparency->getValue());
        ui->sliderTransparency->setValue(Transparency->getValue());
    }
    // NOLINTEND
}

void TaskImage::changeTransparency(int val)
{
    if (feature.expired()) {
        return;
    }

    auto vp = Application::Instance->getViewProvider(feature.get());
    App::Property* prop = vp->getPropertyByName("Transparency");
    if (auto Transparency = dynamic_cast<App::PropertyInteger*>(prop)) {
        Transparency->setValue(val);

        QSignalBlocker block(ui->spinBoxTransparency);
        QSignalBlocker blocks(ui->sliderTransparency);
        ui->spinBoxTransparency->setValue(val);
        ui->sliderTransparency->setValue(val);
    }
}

void TaskImage::changeWidth()
{
    if (!feature.expired()) {
        double val = ui->spinBoxWidth->value().getValue();
        feature->XSize.setValue(val);

        if (ui->checkBoxRatio->isChecked()) {
            feature->YSize.setValue(val / aspectRatio);
            QSignalBlocker block(ui->spinBoxHeight);
            ui->spinBoxHeight->setValue(val / aspectRatio);
        }
    }
}

void TaskImage::changeHeight()
{
    if (!feature.expired()) {
        double val = ui->spinBoxHeight->value().getValue();
        feature->YSize.setValue(val);

        if (ui->checkBoxRatio->isChecked()) {
            feature->XSize.setValue(val * aspectRatio);
            QSignalBlocker block(ui->spinBoxWidth);
            ui->spinBoxWidth->setValue(val * aspectRatio);
        }
    }
}

void TaskImage::changeCropLeft()
{
    if (!feature.expired()) {
        feature->CropLeft.setValue(ui->spinBoxCropLeft->value());
        updateCropLimits();
    }
}

void TaskImage::changeCropRight()
{
    if (!feature.expired()) {
        feature->CropRight.setValue(ui->spinBoxCropRight->value());
        updateCropLimits();
    }
}

void TaskImage::changeCropTop()
{
    if (!feature.expired()) {
        feature->CropTop.setValue(ui->spinBoxCropTop->value());
        updateCropLimits();
    }
}

void TaskImage::changeCropBottom()
{
    if (!feature.expired()) {
        feature->CropBottom.setValue(ui->spinBoxCropBottom->value());
        updateCropLimits();
    }
}

void TaskImage::changeCropPreviewTransparency(int val)
{
    QSignalBlocker blockSlider(ui->sliderCropPreview);
    QSignalBlocker blockSpin(ui->spinBoxCropPreview);
    ui->sliderCropPreview->setValue(val);
    ui->spinBoxCropPreview->setValue(val);

    if (auto vp = getViewProvider()) {
        vp->setCropPreviewTransparency(float(val) / 100.0F);
    }
}

void TaskImage::resetCrop()
{
    if (!feature.expired()) {
        feature->CropLeft.setValue(0.0);
        feature->CropRight.setValue(0.0);
        feature->CropTop.setValue(0.0);
        feature->CropBottom.setValue(0.0);

        QSignalBlocker blockCL(ui->spinBoxCropLeft);
        QSignalBlocker blockCR(ui->spinBoxCropRight);
        QSignalBlocker blockCT(ui->spinBoxCropTop);
        QSignalBlocker blockCB(ui->spinBoxCropBottom);
        ui->spinBoxCropLeft->setValue(0.0);
        ui->spinBoxCropRight->setValue(0.0);
        ui->spinBoxCropTop->setValue(0.0);
        ui->spinBoxCropBottom->setValue(0.0);

        updateCropLimits();
    }

    ui->spinBoxCropPreview->setValue(cropPreviewTransparencyDefault());
    changeCropPreviewTransparency(ui->spinBoxCropPreview->value());
}

int TaskImage::cropPreviewTransparencyDefault() const
{
    constexpr int fallback = 80;
    auto param = ui->spinBoxCropPreview->getWindowParameter();
    if (param.isValid()) {
        return param->GetInt(ui->spinBoxCropPreview->entryName(), fallback);
    }
    return fallback;
}

View3DInventorViewer* TaskImage::getViewer() const
{
    if (!feature.expired()) {
        auto vp = Application::Instance->getViewProvider(feature.get());
        auto doc = static_cast<ViewProviderDocumentObject*>(vp)->getDocument();  // NOLINT
        auto view = qobject_cast<View3DInventor*>(doc->getViewOfViewProvider(vp));
        if (view) {
            return view->getViewer();
        }
    }

    return nullptr;
}

ViewProviderImagePlane* TaskImage::getViewProvider() const
{
    if (!feature.expired()) {
        return static_cast<ViewProviderImagePlane*>(
            Application::Instance->getViewProvider(feature.get())
        );
    }

    return nullptr;
}

void TaskImage::scaleImage(double factor)
{
    if (!feature.expired()) {
        feature->XSize.setValue(feature->XSize.getValue() * factor);
        feature->YSize.setValue(feature->YSize.getValue() * factor);

        QSignalBlocker blockW(ui->spinBoxWidth);
        ui->spinBoxWidth->setValue(feature->XSize.getValue());
        QSignalBlocker blockH(ui->spinBoxHeight);
        ui->spinBoxHeight->setValue(feature->YSize.getValue());
    }
}

void TaskImage::showToolHints() const
{
    InteractiveScaleState state = scale->getState();

    InputHint snap = {tr("%1 snap angle"), {{Qt::ControlModifier}}};
    InputHint toggleCenter = {tr("%1 toggle centering"), {{Qt::Key_C}}};
    InputHint toggleRotation = {tr("%1 toggle rotating to line"), {{Qt::Key_R}}};
    InputHint acceptDistance = {tr("%1 accept distance"), {{Qt::Key_Enter}}};

    std::list<Gui::InputHint> hints = Gui::lookupHints<InteractiveScaleState>(
        state,
        {
            {.state = InteractiveScaleState::PickingFirst,
             .hints
             = {{tr("%1 pick first point"), {{Gui::MouseInput::MouseLeft}}},
                toggleCenter,
                toggleRotation}},
            {.state = InteractiveScaleState::PickingSecond,
             .hints
             = {snap,
                {tr("%1 pick second point"), {{Gui::MouseInput::MouseLeft}}},
                toggleCenter,
                toggleRotation}},
            {.state = InteractiveScaleState::Pending, .hints = {acceptDistance}},
        }
    );

    Gui::getMainWindow()->showHints(hints);
}


void TaskImage::startScale()
{
    if (scale) {
        scale->activate();
        ui->pushButtonScale->hide();
        ui->groupBoxCalibration->show();
        ui->pushButtonApply->setEnabled(false);

        ui->spinBoxWidth->setEnabled(false);
        ui->spinBoxHeight->setEnabled(false);

        showToolHints();
    }
}

void TaskImage::acceptScale()
{
    if (scale) {
        bool update = false;
        if (ui->checkBoxCenterMidpoint->isChecked()) {
            SbVec3f midpoint = scale->getMidPoint() * scale->getScaleFactor();
            ui->spinBoxX->setValue(-midpoint[0]);
            ui->spinBoxY->setValue(-midpoint[1]);
            update = true;
        }
        if (ui->checkBoxOrient->isChecked()) {
            applyOrientation();
            update = true;
        }
        if (update) {
            updatePlacement();
        }

        scaleImage(scale->getScaleFactor());
        rejectScale();
    }
}

void TaskImage::applyOrientation()
{
    // Get the display angle we'll use as the snap base
    double placementAngle = ui->spinBoxRotation->value().getValue();
    float lineAngle = scale->getAngleDegrees();
    float displayAngle = placementAngle + lineAngle;

    // Figure out where to snap the measured angle and the adjustment we'll apply
    const float snapSize = 45.0;
    float snapTarget = snapSize * std::round(displayAngle / snapSize);
    float adjustment = snapTarget - displayAngle;

    float newAngle = placementAngle + adjustment;

    ui->spinBoxRotation->setValue(newAngle);
}

void TaskImage::enableApplyBtn()
{
    ui->pushButtonApply->setEnabled(true);
}

void TaskImage::toggleRotation()
{
    ui->checkBoxOrient->toggle();
}

void TaskImage::toggleCentering()
{
    ui->checkBoxCenterMidpoint->toggle();
}

void TaskImage::rejectScale()
{
    if (scale) {
        scale->deactivate();
        ui->pushButtonScale->show();
        ui->groupBoxCalibration->hide();

        ui->spinBoxWidth->setEnabled(true);
        ui->spinBoxHeight->setEnabled(true);

        showToolHints();
    }
}

void TaskImage::onInteractiveScale()
{
    if (!feature.expired() && !scale) {
        View3DInventorViewer* viewer = getViewer();
        if (viewer) {
            auto vp = Application::Instance->getViewProvider(feature.get());
            scale = new InteractiveScale(viewer, vp, feature->globalPlacement());
            connect(scale, &InteractiveScale::scaleRequired, this, &TaskImage::acceptScale);
            connect(scale, &InteractiveScale::scaleCanceled, this, &TaskImage::rejectScale);
            connect(scale, &InteractiveScale::enableApplyBtn, this, &TaskImage::enableApplyBtn);
            connect(scale, &InteractiveScale::showToolHints, this, &TaskImage::showToolHints);
            connect(scale, &InteractiveScale::toggleRotation, this, &TaskImage::toggleRotation);
            connect(scale, &InteractiveScale::toggleCentering, this, &TaskImage::toggleCentering);
        }
    }

    startScale();
}

void TaskImage::open()
{
    if (!feature.expired()) {
        App::Document* doc = feature->getDocument();
        doc->openTransaction(QT_TRANSLATE_NOOP("Command", "Edit image"));
        restore(feature->Placement.getValue());

        if (auto vp = getViewProvider()) {
            vp->setCropPreviewTransparency(float(ui->spinBoxCropPreview->value()) / 100.0F);
            vp->setCropPreviewActive(true);
        }
    }
}

void TaskImage::accept()
{
    if (auto vp = getViewProvider()) {
        vp->setCropPreviewActive(false);
    }
    ui->spinBoxCropPreview->onSave();

    if (!feature.expired()) {
        App::Document* doc = feature->getDocument();
        doc->commitTransaction();
        doc->recompute();
    }
}

void TaskImage::reject()
{
    if (auto vp = getViewProvider()) {
        vp->setCropPreviewActive(false);
    }

    if (!feature.expired()) {
        App::Document* doc = feature->getDocument();
        doc->abortTransaction();
        feature->purgeTouched();
    }
}

void TaskImage::onPreview()
{
    updateIcon();
    updatePlacement();
}

// NOLINTNEXTLINE
void TaskImage::restoreAngles(const Base::Rotation& rot)
{
    Base::Vector3d vec(0, 0, 1);
    rot.multVec(vec, vec);

    double yaw {};
    double pitch {};
    double roll {};
    rot.getYawPitchRoll(yaw, pitch, roll);

    bool reverse = false;

    const double tol = 1.0e-5;
    const double angle1 = 90.0;
    const double angle2 = 180.0;

    auto isTopOrBottom = [=](bool& reverse) {
        if (std::fabs(vec.z - 1.0) < tol) {
            return true;
        }
        if (std::fabs(vec.z + 1.0) < tol) {
            reverse = true;
            return true;
        }

        return false;
    };

    auto isFrontOrRear = [&](bool& reverse) {
        if (std::fabs(vec.y + 1.0) < tol) {
            if (std::fabs(yaw - angle2) < tol) {
                pitch = -angle2 - pitch;
            }
            return true;
        }
        if (std::fabs(vec.y - 1.0) < tol) {
            if (std::fabs(yaw) < tol) {
                pitch = -angle2 - pitch;
            }
            reverse = true;
            return true;
        }

        return false;
    };

    auto isRightOrLeft = [&](bool& reverse) {
        if (std::fabs(vec.x - 1.0) < tol) {
            if (std::fabs(yaw + angle1) < tol) {
                pitch = -angle2 - pitch;
            }
            return true;
        }
        if (std::fabs(vec.x + 1.0) < tol) {
            if (std::fabs(yaw - angle1) < tol) {
                pitch = -angle2 - pitch;
            }
            reverse = true;
            return true;
        }

        return false;
    };

    if (isTopOrBottom(reverse)) {
        int inv = reverse ? -1 : 1;
        ui->XY_radioButton->setChecked(true);
        ui->spinBoxRotation->setValue(yaw * inv);
    }
    else if (isFrontOrRear(reverse)) {
        ui->XZ_radioButton->setChecked(true);
        ui->spinBoxRotation->setValue(-pitch);
    }
    else if (isRightOrLeft(reverse)) {
        ui->YZ_radioButton->setChecked(true);
        ui->spinBoxRotation->setValue(-pitch);
    }
    ui->Reverse_checkBox->setChecked(reverse);
}

void TaskImage::restore(const Base::Placement& plm)
{
    if (feature.expired()) {
        return;
    }

    QSignalBlocker blockW(ui->spinBoxWidth);
    QSignalBlocker blockH(ui->spinBoxHeight);
    ui->spinBoxWidth->setValue(feature->XSize.getValue());
    ui->spinBoxHeight->setValue(feature->YSize.getValue());

    QSignalBlocker blockCL(ui->spinBoxCropLeft);
    QSignalBlocker blockCR(ui->spinBoxCropRight);
    QSignalBlocker blockCT(ui->spinBoxCropTop);
    QSignalBlocker blockCB(ui->spinBoxCropBottom);
    ui->spinBoxCropLeft->setValue(feature->CropLeft.getValue());
    ui->spinBoxCropRight->setValue(feature->CropRight.getValue());
    ui->spinBoxCropTop->setValue(feature->CropTop.getValue());
    ui->spinBoxCropBottom->setValue(feature->CropBottom.getValue());

    updateCropLimits();

    Base::Rotation rot = plm.getRotation();  // NOLINT
    Base::Vector3d pos = plm.getPosition();

    restoreAngles(rot);

    Base::Vector3d R0(0, 0, 0);
    Base::Vector3d RX(1, 0, 0);
    Base::Vector3d RY(0, 1, 0);

    RX = rot.multVec(RX);
    RY = rot.multVec(RY);
    pos.TransformToCoordinateSystem(R0, RX, RY);
    ui->spinBoxX->setValue(pos.x);
    ui->spinBoxY->setValue(pos.y);
    ui->spinBoxZ->setValue(pos.z);

    onPreview();
}

void TaskImage::updatePlacement()
{
    double angle = ui->spinBoxRotation->value().getValue();
    bool reverse = ui->Reverse_checkBox->isChecked();

    // NOLINTBEGIN
    Base::Placement Pos;
    Base::Rotation rot;
    double dir = reverse ? 180. : 0.;
    int inv = reverse ? -1 : 1;

    if (ui->XY_radioButton->isChecked()) {
        rot.setYawPitchRoll(inv * angle, 0., dir);
    }
    else if (ui->XZ_radioButton->isChecked()) {
        rot.setYawPitchRoll(dir, -angle, 90.);
    }
    else if (ui->YZ_radioButton->isChecked()) {
        rot.setYawPitchRoll(90. - dir, -angle, 90.);
    }
    else if (!feature.expired()) {
        Base::Placement plm = feature->Placement.getValue();
        rot = plm.getRotation();
    }
    // NOLINTEND

    Base::Vector3d offset = Base::Vector3d(
        ui->spinBoxX->value().getValue(),
        ui->spinBoxY->value().getValue(),
        ui->spinBoxZ->value().getValue()
    );
    offset = rot.multVec(offset);
    Pos = Base::Placement(offset, rot);

    if (!feature.expired()) {
        feature->Placement.setValue(Pos);
        if (scale) {
            scale->setPlacement(feature->globalPlacement());
        }
    }
}

void TaskImage::updateIcon()
{
    std::string icon;
    bool reverse = ui->Reverse_checkBox->isChecked();
    if (ui->XY_radioButton->isChecked()) {
        icon = reverse ? "view-bottom" : "view-top";
    }
    else if (ui->XZ_radioButton->isChecked()) {
        icon = reverse ? "view-rear" : "view-front";
    }
    else if (ui->YZ_radioButton->isChecked()) {
        icon = reverse ? "view-left" : "view-right";
    }

    ui->previewLabel->setPixmap(
        Gui::BitmapFactory().pixmapFromSvg(icon.c_str(), ui->previewLabel->size())
    );
}

// ----------------------------------------------------------------------------

InteractiveScale::InteractiveScale(
    View3DInventorViewer* view,
    ViewProvider* vp,
    const Base::Placement& plc
)  // NOLINT
    : active(false)
    , placement(plc)
    , viewer(view)
    , viewProv(vp)
{
    measureLabel = new EditableDatumLabel(viewer, placement);  // NOLINT
    measureLabel->setActivatedColor();
}

InteractiveScale::~InteractiveScale()
{
    delete measureLabel;
}

InteractiveScaleState InteractiveScale::getState() const
{
    if (!active) {
        return InteractiveScaleState::Inactive;
    }
    else if (points.size() == 0) {
        return InteractiveScaleState::PickingFirst;
    }
    else if (points.size() == 1) {
        return InteractiveScaleState::PickingSecond;
    }
    else {
        return InteractiveScaleState::Pending;
    }
}


void InteractiveScale::activate()
{
    if (viewer) {
        viewer->setEditing(true);
        viewer->addEventCallback(
            SoLocation2Event::getClassTypeId(),
            InteractiveScale::getMousePosition,
            this
        );
        viewer->addEventCallback(SoButtonEvent::getClassTypeId(), InteractiveScale::soEventFilter, this);
        viewer->setSelectionEnabled(false);
        viewer->getWidget()->setCursor(QCursor(Qt::CrossCursor));
        // Focus the 3D view so our keybinds won't appear to be broken
        viewer->setFocus();
        active = true;
    }
}

void InteractiveScale::deactivate()
{
    if (viewer) {
        points.clear();
        measureLabel->deactivate();
        viewer->setEditing(false);
        viewer->removeEventCallback(
            SoLocation2Event::getClassTypeId(),
            InteractiveScale::getMousePosition,
            this
        );
        viewer->removeEventCallback(
            SoButtonEvent::getClassTypeId(),
            InteractiveScale::soEventFilter,
            this
        );
        viewer->setSelectionEnabled(true);
        viewer->getWidget()->setCursor(QCursor(Qt::ArrowCursor));
        active = false;
        Gui::getMainWindow()->hideHints();
    }
}

double InteractiveScale::getScaleFactor() const
{
    if ((points[0] - points[1]).length() == 0.) {
        return 1.0;
    }

    return measureLabel->getValue() / (points[0] - points[1]).length();
}

double InteractiveScale::getAngleDegrees() const
{
    if (points.size() < 2) {
        return 0.0;
    }

    SbVec3f delta = points[1] - points[0];
    return Base::toDegrees(std::atan2(delta[1], delta[0]));
}

SbVec3f InteractiveScale::getMidPoint() const
{
    if (points.size() < 2) {
        return {0.0F, 0.0F, 0.0F};
    }

    return (points[0] + points[1]) / 2;
}

double InteractiveScale::getDistance(const SbVec3f& pt) const
{
    if (points.empty()) {
        return 0.0;
    }

    return (points[0] - pt).length();
}

SbVec3f InteractiveScale::snapAtAngle(const SbVec3f& pt) const
{
    if (points.size() < 1) {
        return pt;
    }
    const SbVec3f& first = points[0];
    SbVec3f delta = pt - first;

    float angle = std::atan2(delta[1], delta[0]);
    // Snap in radians, since we'll use them for the vector
    const float snapSize = Base::toRadians(5.0);
    angle = snapSize * round(angle / snapSize);

    SbVec3f snapPos = first + delta.length() * SbVec3f {cos(angle), sin(angle), 0.0F};
    return snapPos;
}

void InteractiveScale::setDistance(const SbVec3f& pos3d)
{
    Base::Quantity quantity;
    quantity.setValue(getDistance(pos3d));
    quantity.setUnit(Base::Unit::Length);

    // Update the displayed distance
    double factor {};
    std::string unitStr;
    std::string valueStr;
    valueStr = quantity.getUserString(factor, unitStr);
    measureLabel->label->string = SbString(valueStr.c_str());
    measureLabel->label->setPoints(points[0], pos3d);
}

void InteractiveScale::findPointOnImagePlane(SoEventCallback* ecb)
{
    const SoEvent* mbe = ecb->getEvent();
    auto view = static_cast<Gui::View3DInventorViewer*>(ecb->getUserData());
    std::unique_ptr<SoPickedPoint> pp(view->getPointOnRay(mbe->getPosition(), viewProv));
    if (pp) {
        auto pos3d = pp->getPoint();

        collectPoint(pos3d);
    }
}

void InteractiveScale::collectPoint(const SbVec3f& pos3d)
{
    SbVec3f planePoint = getCoordsOnImagePlane(pos3d);
    if (points.empty()) {
        points.push_back(planePoint);

        measureLabel->label->setPoints(planePoint, planePoint);
        measureLabel->activate();
        Q_EMIT showToolHints();
    }
    else if (points.size() == 1) {
        // Snap when Ctrl is held
        if (QApplication::keyboardModifiers() == Qt::ControlModifier) {
            planePoint = snapAtAngle(planePoint);
        }

        double distance = getDistance(planePoint);
        if (distance > Base::Precision::Confusion()) {
            points.push_back(planePoint);

            measureLabel->startEdit(distance, this, true);

            Q_EMIT showToolHints();
            Q_EMIT enableApplyBtn();
        }
        else {
            Base::Console().warning("Image scale", "The second point is too close. Retry!\n");
        }
    }
}

void InteractiveScale::getMousePosition(void* ud, SoEventCallback* ecb)
{
    auto scale = static_cast<InteractiveScale*>(ud);
    const SoEvent* l2e = ecb->getEvent();
    auto view = static_cast<Gui::View3DInventorViewer*>(ecb->getUserData());

    if (scale->points.size() == 1) {
        ecb->setHandled();

        std::unique_ptr<SoPickedPoint> pp(view->getPointOnRay(l2e->getPosition(), scale->viewProv));
        if (pp) {
            SbVec3f pos3d = scale->getCoordsOnImagePlane(pp->getPoint());

            // Snap when Ctrl is held
            if (QApplication::keyboardModifiers() == Qt::ControlModifier) {
                pos3d = scale->snapAtAngle(pos3d);
            }

            scale->setDistance(pos3d);
        }
    }
}

void InteractiveScale::soEventFilter(void* ud, SoEventCallback* ecb)
{
    auto scale = static_cast<InteractiveScale*>(ud);

    const SoEvent* soEvent = ecb->getEvent();
    if (soEvent->isOfType(SoKeyboardEvent::getClassTypeId())) {
        const auto kbe = static_cast<const SoKeyboardEvent*>(soEvent);  // NOLINT

        // We only care about release events
        if (kbe->getState() != SoButtonEvent::UP) {
            return;
        }

        switch (kbe->getKey()) {
            case SoKeyboardEvent::ESCAPE:
                // Cancel the tool
                ecb->setHandled();
                Q_EMIT scale->scaleCanceled();
                break;
            case SoKeyboardEvent::R:
                // Toggle rotating the image by the line
                ecb->setHandled();
                Q_EMIT scale->toggleRotation();
                break;
            case SoKeyboardEvent::C:
                // Toggle centering the image on midpoint
                ecb->setHandled();
                Q_EMIT scale->toggleCentering();
                break;
            default:
                break;
        }
    }
    else if (soEvent->isOfType(SoMouseButtonEvent::getClassTypeId())) {
        const auto mbe = static_cast<const SoMouseButtonEvent*>(soEvent);  // NOLINT

        if (mbe->getButton() == SoMouseButtonEvent::BUTTON1
            && mbe->getState() == SoButtonEvent::DOWN) {
            ecb->setHandled();
            scale->findPointOnImagePlane(ecb);
        }
        if (mbe->getButton() == SoMouseButtonEvent::BUTTON2
            && mbe->getState() == SoButtonEvent::DOWN) {
            ecb->setHandled();
            Q_EMIT scale->scaleCanceled();
        }
    }
}

bool InteractiveScale::eventFilter(QObject* object, QEvent* event)
{
    if (event->type() == QEvent::KeyRelease) {
        auto keyEvent = static_cast<QKeyEvent*>(event);  // NOLINT

        /* If user press enter in the spinbox, then we validate the tool.*/
        if ((keyEvent->key() == Qt::Key_Enter || keyEvent->key() == Qt::Key_Return)
            && qobject_cast<QuantitySpinBox*>(object)) {
            Q_EMIT scaleRequired();
        }

        /* If user press escape, then we cancel the tool. Required here as well for when checkbox
         * has focus.*/
        if (keyEvent->key() == Qt::Key_Escape) {
            Q_EMIT scaleCanceled();
        }
    }
    return false;
}

void InteractiveScale::setPlacement(const Base::Placement& plc)
{
    placement = plc;
    measureLabel->setPlacement(plc);
}

SbVec3f InteractiveScale::getCoordsOnImagePlane(const SbVec3f& point) const
{
    // Plane form
    Base::Vector3d RX(1, 0, 0);
    Base::Vector3d RY(0, 1, 0);

    // move to position of Sketch
    Base::Rotation tmp(placement.getRotation());
    RX = tmp.multVec(RX);
    RY = tmp.multVec(RY);
    Base::Vector3d pos = placement.getPosition();

    // we use pos as the Base because in setPlacement we set transform->translation using
    // placement.getPosition() to fix the Zoffset. But this applies the X & Y translation too.
    Base::Vector3d pnt(point[0], point[1], point[2]);
    pnt.TransformToCoordinateSystem(pos, RX, RY);

    return {float(pnt.x), float(pnt.y), 0.0F};
}

// ----------------------------------------------------------------------------

TaskImageDialog::TaskImageDialog(Image::ImagePlane* obj)
    : widget {new TaskImage(obj)}
{
    addTaskBox(Gui::BitmapFactory().pixmap("image-plane"), widget);

    associateToObject3dView(obj);
}

void TaskImageDialog::open()
{
    widget->open();
}

bool TaskImageDialog::accept()
{
    widget->accept();
    return true;
}

bool TaskImageDialog::reject()
{
    widget->reject();
    return true;
}

void TaskImage::updateCropLimits()
{
    if (feature.expired()) {
        return;
    }

    double left = feature->CropLeft.getValue();
    double right = feature->CropRight.getValue();
    double top = feature->CropTop.getValue();
    double bottom = feature->CropBottom.getValue();

    QSignalBlocker blockCL(ui->spinBoxCropLeft);
    QSignalBlocker blockCR(ui->spinBoxCropRight);
    QSignalBlocker blockCT(ui->spinBoxCropTop);
    QSignalBlocker blockCB(ui->spinBoxCropBottom);

    // Each spin box already clamps itself to [0, 100]; here we additionally cap it so
    // that it can't push the opposite edge's crop past the far side of the image.
    // Skip the call when the maximum isn't actually changing: setMaximum() on a spin box
    // mid-press resets Qt's internal click-and-hold state, and a box's own maximum only
    // depends on the *opposite* edge, so its own valueChanged never needs to touch it.
    auto setMaximumIfChanged = [](QDoubleSpinBox* box, double newMax) {
        if (box->maximum() != newMax) {
            box->setMaximum(newMax);
        }
    };
    setMaximumIfChanged(ui->spinBoxCropLeft, std::max(0.0, 100.0 - right));
    setMaximumIfChanged(ui->spinBoxCropRight, std::max(0.0, 100.0 - left));
    setMaximumIfChanged(ui->spinBoxCropTop, std::max(0.0, 100.0 - bottom));
    setMaximumIfChanged(ui->spinBoxCropBottom, std::max(0.0, 100.0 - top));
}

#include "moc_TaskImage.cpp"
