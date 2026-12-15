// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 Caio Venâncio <caio.venancio784@gmail.com>          *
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

#include <memory>
#include <vector>


#include "TaskDressUpParameters.h"
#include "ViewProviderThread.h"

class Ui_TaskThreadParameters;

namespace PartDesign
{
class Thread;
}

namespace Gui
{
class LinearGizmo;
class RotationalGizmo;
class GizmoContainer;
}  // namespace Gui

namespace PartDesignGui
{
class TaskThreadParameters: public TaskDressUpParameters
{
    Q_OBJECT

public:
    TaskThreadParameters(ViewProviderDressUp* threadView, QWidget* parent = nullptr);
    ~TaskThreadParameters() override;

    enum threadSelectionModes
    {
        None,
        SideFaceSel,
        StartFaceSel,
        UpToGeometrySel
    };
    threadSelectionModes currentSelectionMode = None;

    void onRefDeleted() override;
    void setButtons(const PartDesignGui::TaskDressUpParameters::selectionModes mode) override;
    void onSelectionChanged(const Gui::SelectionChanges& change) override;
    void QLineEditSelected(const QString& text);
    bool getModelThread() const;
    bool getCosmeticThreaded() const;
    /// Legacy declaration retained for source compatibility; no implementation is provided.
    void cosmeticChanged();

    void apply() override;

protected:
    void changeEvent(QEvent* e) override;
    void setThreadSelectionMode(threadSelectionModes mode);
    void changedObject(const App::Document&, const App::Property& property);
    void setThreadSelectionGate();
    void setLinkSubText(QLineEdit* edit, const App::PropertyLinkSub& prop);
    void updateFieldVisibility();
    void populateStandardCombo();
    void populateStyleCombo();
    void populateRTypeCheck();
    void populateTruncatedCheck();
    void populateSizeTypeCombo();
    bool isSizeTypeAvailable() const;
    void arrangeThreadTypeRows(bool isSeriesFirst);
    int findNearestSizeIndex(int threadType, double diameter) const;
    void populateSizeCombo();
    void populateSeriesCombo();
    void populatePitchCombo();
    void updateCustomFields();
    std::vector<int> getSizeGroupMembers() const;
    double getCurrentSizeDiameter() const;
    int findSizeIndex(int threadType, double diameter) const;

private Q_SLOTS:
    void threadTypeChanged(int index);
    void threadStyleChanged(int index);
    void threadRTypeChanged(bool checked);
    void threadTruncatedChanged(bool checked);
    void threadSizeTypeChanged(int index);
    void threadSizeChanged(int index);
    void customSizeCheckToggled(bool checked);
    void threadSeriesChanged(int index);
    void threadPitchChanged(int index);
    void customThreadSizeChanged(double value);
    void customThreadPitchChanged(double value);
    void depthChanged(double value);
    void depthTypeChanged(int index);
    void threadClassChanged(int index);
    void threadDirectionChanged(int index);
    void useCustomThreadClearanceChanged();
    void threadModelChanged();
    void customThreadClearanceChanged(double value);

private:
    class Observer: public App::DocumentObserver
    {
    public:
        Observer(TaskThreadParameters* taskPanel, const PartDesign::Thread* threadObject);

    private:
        void slotChangedObject(const App::DocumentObject& object, const App::Property& property) override;
        TaskThreadParameters* owner;
        const PartDesign::Thread* thread;
    };

    std::unique_ptr<Ui_TaskThreadParameters> ui;
    bool seriesFirstRows {false};

    using Connection = fastsignals::scoped_connection;
    Connection connectPropChanged;
    std::unique_ptr<Observer> observer;
};

class TaskDlgThreadParameters: public TaskDlgDressUpParameters
{
    Q_OBJECT

public:
    explicit TaskDlgThreadParameters(ViewProviderThread* threadView);
    ~TaskDlgThreadParameters() override;

    /// is called by the framework if the dialog is accepted (Ok)
    bool accept() override;

    /// is called by the framework if the dialog is rejected (Cancel)
    bool reject() override;
};

}  // namespace PartDesignGui
