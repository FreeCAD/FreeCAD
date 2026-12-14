// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *   Copyright (c) 2026 Boyer Pierre-Louis <pierrelouis.boyer@gmail.com>    *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

#pragma once

#include <QPointer>

#include <memory>
#include <optional>
#include <vector>

#include <App/DocumentObserver.h>
#include <Gui/Selection/Selection.h>
#include <Gui/TaskView/TaskDialog.h>
#include <Gui/TaskView/TaskView.h>
#include <Gui/ComboLinks.h>

#include "TaskPatternParameters.h"

namespace Part
{
class LinkArray;
class LinkArrayCircular;
class LinkArrayLinear;
class LinkArrayPath;
class LinkArrayPoint;
class LinkArrayPolar;
}  // namespace Part

class Ui_TaskLinkArrayParameters;

namespace Gui
{
class View3DInventorViewer;
}

namespace PartGui
{

void showLinkArrayTask(App::DocumentObject* object, const App::SubObjectT& reference);

class PatternInstanceControls;

class PartGuiExport TaskLinkArrayParameters: public Gui::TaskView::TaskBox,
                                             public Gui::SelectionObserver,
                                             protected PartGui::TaskPatternParameters
{
    Q_OBJECT

public:
    TaskLinkArrayParameters(
        Part::LinkArray* array,
        const App::SubObjectT& reference,
        QWidget* parent = nullptr
    );
    ~TaskLinkArrayParameters() override;

    bool accept();
    bool reject();
    void exitLinkedObjectSelectionMode();
    void exitReferenceSelectionMode();

protected:
    void onSelectionChanged(const Gui::SelectionChanges& msg) override;

private:
    static QString taskTitle(Part::LinkArray* array);
    static const char* taskIcon(Part::LinkArray* array);
    Base::Placement getArrayPlacement() const;

    App::DocumentObject* getPatternObject() const override;
    void fillDirectionCombo(
        Gui::ComboLinks& combo,
        Part::LinearPatternDirection direction,
        bool allowEmpty = false
    ) override;
    void cancelPatternSelection() override;
    void onReferenceSelectionRequested() override;
    void onPatternParametersChanged() override;
    void setupPatternTransaction() override;
    void recomputePatternFeature() override;
    Base::Vector3d getPatternStartPoint() const override;
    Base::Vector3d getLinearPatternFallbackDirection(
        Part::LinearPatternDirection direction
    ) const override;
    Base::Vector3d transformLinearPatternDirection(const Base::Vector3d& direction) const override;
    void transformPolarPatternAxis(gp_Ax2& axis) const override;

    void setupLinkedObjectButton();
    void updateLinkedObjectButton();
    void enterLinkedObjectSelectionMode();
    void applyLinkedObjectSelection(App::DocumentObject* linked);
    void applyInitialSelection();
    bool isUsefulLinkedObject(App::DocumentObject* obj) const;
    App::DocumentObject* getSelectedLinkedObject() const;
    void enterReferenceSelectionMode();
    void setupInstanceControls(Gui::View3DInventorViewer* viewer);
    void updateInstanceControls();
    std::optional<Base::Vector3d> getInstanceCenter(int index) const;
    std::optional<Base::Vector3d> estimateInstanceCenter(int index) const;
    void setInstanceSuppressed(int index, bool suppress);
    void onArrayDeleted();

    std::unique_ptr<Ui_TaskLinkArrayParameters> ui;
    std::unique_ptr<PatternInstanceControls> instanceControls;
    QWidget* proxy = nullptr;
    QPointer<Gui::View3DInventorViewer> instanceControlsViewer;
    Part::LinkArray* array = nullptr;
    App::DocumentT arrayDocument;
    fastsignals::scoped_connection connectDeletedObject;
    App::SubObjectT arrayReference;
    bool blockUpdate = false;
    bool linkedObjectSelectionMode = false;
    bool referenceSelectionMode = false;
    std::vector<Base::Vector3d> instanceControlCenters;
    std::vector<bool> instanceControlCentersValid;
};

class PartGuiExport TaskDlgLinkArrayParameters: public Gui::TaskView::TaskDialog
{
public:
    TaskDlgLinkArrayParameters(Part::LinkArray* array, const App::SubObjectT& reference);

    bool accept() override;
    bool reject() override;

    QDialogButtonBox::StandardButtons getStandardButtons() const override
    {
        return QDialogButtonBox::Ok | QDialogButtonBox::Cancel;
    }

private:
    TaskLinkArrayParameters* parameter = nullptr;
};

}  // namespace PartGui
