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

#pragma once

#include <array>
#include <memory>

#include <QPixmap>
#include <QSizeF>
#include <QWidget>

#include <App/DocumentObserver.h>
#include <Gui/TaskView/TaskDialog.h>
#include <Mod/TechDraw/App/LineGenerator.h>
#include <Mod/TechDraw/TechDrawGlobal.h>

class QButtonGroup;
class QEvent;
class QFont;
class QToolButton;

namespace TechDraw
{
class DrawGeomTolerance;
} // namespace TechDraw

namespace TechDrawGui
{

class Ui_TaskGeomTolerance;
class ViewProviderGeomTolerance;

class TechDrawGuiExport TaskGeomTolerance: public QWidget
{
    Q_OBJECT

public:
    static constexpr std::size_t SymbolCount = 14;

    TaskGeomTolerance(TechDraw::DrawGeomTolerance* feat, bool isCreateMode);
    ~TaskGeomTolerance() override;

    bool accept();
    bool reject();
    void cleanupEditSession();

protected:
    void changeEvent(QEvent* event) override;

private Q_SLOTS:
    void onSymbolClicked(int symbolId);
    void onValuesChanged();
    void onLeaderShapeClicked(int shapeId);
    void onLeaderSideClicked(int sideId);
    void onEndTypeChanged(int arrowIndex);
    void onLeaderStyleChanged(int comboIndex);
    void onLeaderWidthChanged(double widthMM);
    void onFrameStyleChanged(int comboIndex);
    void onFrameWidthChanged(double widthMM);
    void onFrameAngleChanged(double angleDeg);
    void onHorizontalClicked();
    void onVerticalClicked();
    void onFontChanged(const QFont& font);
    void onFontSizeChanged(double sizeMM);

private:
    void buildSymbolGrid();
    void setupRoutingAndStyleControls();
    void refreshIcons();
    void refreshSymbolTooltips();
    void reloadLineStyleCombos();
    void syncOrientationButtons(double angleDeg);
    void populateFromFeature();
    QPixmap renderThemedSvg(const char* qrcPath, const QSizeF& logicalSize) const;
    ViewProviderGeomTolerance* resolveViewProvider() const;

    std::unique_ptr<Ui_TaskGeomTolerance> ui;
    App::DocumentObjectT m_featRef;
    TechDraw::LineGenerator m_lineGenerator;
    QButtonGroup* m_symbolGroup{nullptr};
    QButtonGroup* m_leaderShapeGroup{nullptr};
    QButtonGroup* m_leaderSideGroup{nullptr};
    std::array<QToolButton*, SymbolCount> m_symbolButtons{};
    bool m_isCreateMode{false};
};

class TechDrawGuiExport TaskDlgGeomTolerance: public Gui::TaskView::TaskDialog
{
    Q_OBJECT

public:
    TaskDlgGeomTolerance(TechDraw::DrawGeomTolerance* feat, bool isCreateMode);
    ~TaskDlgGeomTolerance() override = default;

    bool accept() override;
    bool reject() override;
    void autoClosedOnTransactionChange() override;
    bool isAllowedAlterDocument() const override
    {
        return false;
    }

private:
    TaskGeomTolerance* m_widget{nullptr};
};

} // namespace TechDrawGui
