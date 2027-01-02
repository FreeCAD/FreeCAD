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

#include <algorithm>
#include <cmath>

#include <QAbstractItemView>
#include <QButtonGroup>
#include <QColor>
#include <QComboBox>
#include <QCoreApplication>
#include <QEvent>
#include <QFont>
#include <QFontComboBox>
#include <QGridLayout>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QPalette>
#include <QSignalBlocker>
#include <QSize>
#include <QSizeF>
#include <QSizePolicy>
#include <QTimer>
#include <QToolButton>

#include <App/Document.h>
#include <Base/Tools.h>
#include <Base/Unit.h>
#include <Gui/Application.h>
#include <Gui/BitmapFactory.h>
#include <Gui/Command.h>
#include <Gui/Document.h>
#include <Gui/QuantitySpinBox.h>
#include <Gui/ViewProvider.h>
#include <Mod/TechDraw/App/DrawGeomTolerance.h>

#include "TaskGeomTolerance.h"
#include "ui_TaskGeomTolerance.h"
#include "DrawGuiUtil.h"
#include "QGIGeomTolerance.h"
#include "ViewProviderGeomTolerance.h"

using namespace Gui;
using namespace TechDraw;
using namespace TechDrawGui;

TaskGeomTolerance::TaskGeomTolerance(TechDraw::DrawGeomTolerance* feat, bool isCreateMode)
    : ui(std::make_unique<Ui_TaskGeomTolerance>())
    , m_featRef(feat)
    , m_isCreateMode(isCreateMode)
{
    ui->setupUi(this);
    ui->verticalLayout->setContentsMargins(4, 4, 4, 4);

    setWindowTitle(
        m_isCreateMode ? tr("Create Geometric Tolerance") : tr("Edit Geometric Tolerance")
    );

    buildSymbolGrid();
    setupRoutingAndStyleControls();
    refreshIcons();
    populateFromFeature();

    connect(m_symbolGroup, &QButtonGroup::idClicked, this, &TaskGeomTolerance::onSymbolClicked);
    connect(ui->leToleranceValue, &QLineEdit::textChanged, this, &TaskGeomTolerance::onValuesChanged);
    connect(ui->leDatumA, &QLineEdit::textChanged, this, &TaskGeomTolerance::onValuesChanged);
    connect(ui->leDatumB, &QLineEdit::textChanged, this, &TaskGeomTolerance::onValuesChanged);
    connect(ui->leDatumC, &QLineEdit::textChanged, this, &TaskGeomTolerance::onValuesChanged);
    connect(m_leaderShapeGroup, &QButtonGroup::idClicked, this, &TaskGeomTolerance::onLeaderShapeClicked);
    connect(m_leaderSideGroup, &QButtonGroup::idClicked, this, &TaskGeomTolerance::onLeaderSideClicked);
    connect(ui->cbEndType, &QComboBox::currentIndexChanged, this, &TaskGeomTolerance::onEndTypeChanged);
    connect(ui->cbLeaderLineStyle, &QComboBox::currentIndexChanged, this, &TaskGeomTolerance::onLeaderStyleChanged);
    connect(ui->qsbLeaderLineWidth, qOverload<double>(&Gui::QuantitySpinBox::valueChanged), this, &TaskGeomTolerance::onLeaderWidthChanged);
    connect(ui->cbFrameLineStyle, &QComboBox::currentIndexChanged, this, &TaskGeomTolerance::onFrameStyleChanged);
    connect(ui->qsbFrameLineWidth, qOverload<double>(&Gui::QuantitySpinBox::valueChanged), this, &TaskGeomTolerance::onFrameWidthChanged);
    connect(ui->qsbFrameAngle, qOverload<double>(&Gui::QuantitySpinBox::valueChanged), this, &TaskGeomTolerance::onFrameAngleChanged);
    connect(ui->btnFrameHorizontal, &QToolButton::clicked, this, &TaskGeomTolerance::onHorizontalClicked);
    connect(ui->btnFrameVertical, &QToolButton::clicked, this, &TaskGeomTolerance::onVerticalClicked);
    connect(ui->fcbFont, &QFontComboBox::currentFontChanged, this, &TaskGeomTolerance::onFontChanged);
    connect(ui->qsbFontSize, qOverload<double>(&Gui::QuantitySpinBox::valueChanged), this, &TaskGeomTolerance::onFontSizeChanged);


    ui->leToleranceValue->selectAll();
    QTimer::singleShot(0, ui->leToleranceValue, qOverload<>(&QLineEdit::setFocus));
}

TaskGeomTolerance::~TaskGeomTolerance() = default;

ViewProviderGeomTolerance* TaskGeomTolerance::resolveViewProvider() const
{
    App::Document* appDoc = m_featRef.getDocument();
    App::DocumentObject* obj = m_featRef.getObject();
    if (!appDoc || !obj) {
        return nullptr;
    }
    Gui::Document* guiDoc = Gui::Application::Instance->getDocument(appDoc);
    if (!guiDoc) {
        return nullptr;
    }
    return freecad_cast<ViewProviderGeomTolerance*>(guiDoc->getViewProvider(obj));
}

QPixmap TaskGeomTolerance::renderThemedSvg(const char* qrcPath, const QSizeF& logicalSize) const
{
    const QColor textColor = palette().color(QPalette::ButtonText);
    const unsigned long targetRgb = static_cast<unsigned long>(textColor.rgb() & 0xFFFFFFU);
    Gui::ColorMap colorMap{{0x2e3436UL, targetRgb}};
    if (textColor.lightness() > 128) {
        colorMap[0x3465a4UL] = 0x729fcfUL;
    }
    return Gui::BitmapFactory().pixmapFromSvg(qrcPath, logicalSize, colorMap);
}

namespace // UI sizing constants only for this file
{
constexpr int kSquareButtonOuterPx = 42;
constexpr int kSquareButtonIconPx = 34;
constexpr int kLabelIconPx = 24;

void applySquareIconButtonSizing(QToolButton* btn)
{
    btn->setFixedSize(QSize(kSquareButtonOuterPx, kSquareButtonOuterPx));
    btn->setIconSize(QSize(kSquareButtonIconPx, kSquareButtonIconPx));
    btn->setStyleSheet(
        QStringLiteral("QToolButton { min-width: 36px; max-width: 36px; min-height: 36px; max-height: 36px; padding: 2px; }")
    );
}
} // namespace

void TaskGeomTolerance::buildSymbolGrid()
{
    m_symbolGroup = new QButtonGroup(this);
    m_symbolGroup->setExclusive(true);
    ui->symbolGridLayout->setAlignment(Qt::AlignLeft);

    constexpr int columnCount = 4;

    for (std::size_t i = 0; i < SymbolCount; ++i) {
        auto* btn = new QToolButton(this);
        btn->setCheckable(true);
        btn->setAutoRaise(false);
        applySquareIconButtonSizing(btn);

        const int row = static_cast<int>(i) / columnCount;
        const int col = static_cast<int>(i) % columnCount;
        ui->symbolGridLayout->addWidget(btn, row, col);
        m_symbolGroup->addButton(btn, static_cast<int>(i));
        m_symbolButtons[i] = btn;
    }

    refreshSymbolTooltips();
}

void TaskGeomTolerance::setupRoutingAndStyleControls()
{
    constexpr QSize comboIconSize(32, 16);

    const std::array<QToolButton*, 8> toggleButtons = {
        ui->btnLeaderStraight,
        ui->btnLeaderBent,
        ui->btnLeaderPerpendicular,
        ui->btnLeaderLeft,
        ui->btnLeaderNearest,
        ui->btnLeaderRight,
        ui->btnFrameHorizontal,
        ui->btnFrameVertical
    };

    for (QToolButton* btn : toggleButtons) {
        applySquareIconButtonSizing(btn);
    }

    m_leaderShapeGroup = new QButtonGroup(this);
    m_leaderShapeGroup->setExclusive(true);
    m_leaderShapeGroup->addButton(ui->btnLeaderStraight, static_cast<int>(LeaderShape::Straight));
    m_leaderShapeGroup->addButton(ui->btnLeaderBent, static_cast<int>(LeaderShape::Bent));
    m_leaderShapeGroup->addButton(ui->btnLeaderPerpendicular, static_cast<int>(LeaderShape::Perpendicular));

    m_leaderSideGroup = new QButtonGroup(this);
    m_leaderSideGroup->setExclusive(true);
    m_leaderSideGroup->addButton(ui->btnLeaderLeft, static_cast<int>(LeaderSide::Left));
    m_leaderSideGroup->addButton(ui->btnLeaderRight, static_cast<int>(LeaderSide::Right));
    m_leaderSideGroup->addButton(ui->btnLeaderNearest, static_cast<int>(LeaderSide::Nearest));

    DrawGuiUtil::loadArrowBox(ui->cbEndType);

    ui->cbLeaderLineStyle->setIconSize(comboIconSize);
    ui->cbFrameLineStyle->setIconSize(comboIconSize);

    ui->qsbLeaderLineWidth->setUnit(Base::Unit::Length);
    ui->qsbLeaderLineWidth->setMinimum(0.01);
    ui->qsbLeaderLineWidth->setSingleStep(0.05);

    ui->qsbFrameLineWidth->setUnit(Base::Unit::Length);
    ui->qsbFrameLineWidth->setMinimum(0.01);
    ui->qsbFrameLineWidth->setSingleStep(0.05);

    ui->qsbFrameAngle->setUnit(Base::Unit::Angle);
    ui->qsbFrameAngle->setRange(-360.0, 360.0);
    ui->qsbFrameAngle->setSingleStep(15.0);

    ui->qsbFontSize->setUnit(Base::Unit::Length);
    ui->qsbFontSize->setMinimum(0.1);
    ui->qsbFontSize->setSingleStep(0.5);

    const std::array<QComboBox*, 4> combos = {
        ui->cbEndType,
        ui->cbLeaderLineStyle,
        ui->cbFrameLineStyle,
        ui->fcbFont
    };
    for (QComboBox* combo : combos) {
        combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        combo->setMinimumContentsLength(6);
        combo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        if (QAbstractItemView* popupView = combo->view()) {
            popupView->setMinimumWidth(220);
        }
    }

    const std::array<Gui::QuantitySpinBox*, 4> spinBoxes = {
        ui->qsbLeaderLineWidth,
        ui->qsbFrameLineWidth,
        ui->qsbFrameAngle,
        ui->qsbFontSize
    };
    for (Gui::QuantitySpinBox* spin : spinBoxes) {
        spin->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
}

void TaskGeomTolerance::reloadLineStyleCombos()
{
    const QSignalBlocker blockLeader(ui->cbLeaderLineStyle);
    const QSignalBlocker blockFrame(ui->cbFrameLineStyle);

    const int prevLeaderIdx = ui->cbLeaderLineStyle->currentIndex();
    const int prevFrameIdx = ui->cbFrameLineStyle->currentIndex();

    DrawGuiUtil::loadLineStyleChoices(ui->cbLeaderLineStyle, &m_lineGenerator);
    DrawGuiUtil::loadLineStyleChoices(ui->cbFrameLineStyle, &m_lineGenerator);

    if (prevLeaderIdx >= 0 && prevLeaderIdx < ui->cbLeaderLineStyle->count()) {
        ui->cbLeaderLineStyle->setCurrentIndex(prevLeaderIdx);
    }
    if (prevFrameIdx >= 0 && prevFrameIdx < ui->cbFrameLineStyle->count()) {
        ui->cbFrameLineStyle->setCurrentIndex(prevFrameIdx);
    }
}

void TaskGeomTolerance::refreshIcons()
{
    constexpr QSizeF symIconSize(kSquareButtonIconPx, kSquareButtonIconPx);
    constexpr QSizeF toggleIconSize(kSquareButtonIconPx, kSquareButtonIconPx);
    constexpr QSizeF labelIconSize(kLabelIconPx, kLabelIconPx);

    for (std::size_t i = 0; i < SymbolCount; ++i) {
        if (!m_symbolButtons[i]) {
            continue;
        }
        const auto sym = static_cast<ToleranceSymbol>(i);
        const QString resPath = QGIGeomTolerance::symbolResourcePath(sym);
        m_symbolButtons[i]->setIcon(QIcon(renderThemedSvg(resPath.toUtf8().constData(), symIconSize)));
    }

    ui->btnLeaderStraight->setIcon(QIcon(renderThemedSvg(":/icons/gt/leader/shape/GT_Leader_Straight.svg", toggleIconSize)));
    ui->btnLeaderBent->setIcon(QIcon(renderThemedSvg(":/icons/gt/leader/shape/GT_Leader_Bent.svg", toggleIconSize)));
    ui->btnLeaderPerpendicular->setIcon(QIcon(renderThemedSvg(":/icons/gt/leader/shape/GT_Leader_Perpendicular.svg", toggleIconSize)));

    ui->btnLeaderLeft->setIcon(QIcon(renderThemedSvg(":/icons/gt/leader/side/GT_Leader_Left.svg", toggleIconSize)));
    ui->btnLeaderRight->setIcon(QIcon(renderThemedSvg(":/icons/gt/leader/side/GT_Leader_Right.svg", toggleIconSize)));
    ui->btnLeaderNearest->setIcon(QIcon(renderThemedSvg(":/icons/gt/leader/side/GT_Leader_Nearest.svg", toggleIconSize)));

    ui->btnFrameHorizontal->setIcon(QIcon(renderThemedSvg(":/icons/gt/panel/GT_Panel_FrameHorizontal.svg", toggleIconSize)));
    ui->btnFrameVertical->setIcon(QIcon(renderThemedSvg(":/icons/gt/panel/GT_Panel_FrameVertical.svg", toggleIconSize)));

    const QPixmap stylePix = renderThemedSvg(":/icons/gt/panel/GT_Panel_LineStyle.svg", labelIconSize);
    const QPixmap widthPix = renderThemedSvg(":/icons/gt/panel/GT_Panel_LineWidth.svg", labelIconSize);
    const QPixmap anglePix = renderThemedSvg(":/icons/gt/panel/GT_Panel_TextAngle.svg", labelIconSize);

    ui->lblLeaderStyleIcon->setPixmap(stylePix);
    ui->lblLeaderWidthIcon->setPixmap(widthPix);
    ui->lblFrameStyleIcon->setPixmap(stylePix);
    ui->lblFrameWidthIcon->setPixmap(widthPix);
    ui->lblAngleIcon->setPixmap(anglePix);

    reloadLineStyleCombos();
}

void TaskGeomTolerance::refreshSymbolTooltips()
{
    for(std::size_t i = 0; i < SymbolCount; ++i) {
        if (m_symbolButtons[i] && DrawGeomTolerance::ToleranceTypeEnums[i]) {
            m_symbolButtons[i]->setToolTip(
                QCoreApplication::translate("DrawGeomTolerance", DrawGeomTolerance::ToleranceTypeEnums[i])
            );
        }
    }
}

void TaskGeomTolerance::syncOrientationButtons(double angleDeg)
{
    const QSignalBlocker blockH(ui->btnFrameHorizontal);
    const QSignalBlocker blockV(ui->btnFrameVertical);

    double norm = std::fmod(angleDeg, 360.0);
    if (norm < 0.0) {
        norm += 360;
    }

    const bool isHorizontal = (std::abs(norm) < 1e-4) || (std::abs(norm - 360.0) < 1e-4);
    const bool isVertical = (std::abs(norm - 90.0) < 1e-4);

    ui->btnFrameHorizontal->setChecked(isHorizontal);
    ui->btnFrameVertical->setChecked(isVertical);
}

void TaskGeomTolerance::populateFromFeature()
{
    const auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>();
    if (!feat) {
        return;
    }

    const QSignalBlocker blockSymbols(m_symbolGroup);
    const QSignalBlocker blockVal(ui->leToleranceValue);
    const QSignalBlocker blockDatA(ui->leDatumA);
    const QSignalBlocker blockDatB(ui->leDatumB);
    const QSignalBlocker blockDatC(ui->leDatumC);
    const QSignalBlocker blockShape(m_leaderShapeGroup);
    const QSignalBlocker blockSide(m_leaderSideGroup);
    const QSignalBlocker blockArrow(ui->cbEndType);
    const QSignalBlocker blockAngle(ui->qsbFrameAngle);

    if (auto* btn = m_symbolGroup->button(static_cast<int>(feat->ToleranceType.getValue()))) {
        btn->setChecked(true);
    }

    ui->leToleranceValue->setText(QString::fromUtf8(feat->ToleranceValue.getValue()));
    ui->leDatumA->setText(QString::fromUtf8(feat->DatumA.getValue()));
    ui->leDatumB->setText(QString::fromUtf8(feat->DatumB.getValue()));
    ui->leDatumC->setText(QString::fromUtf8(feat->DatumC.getValue()));

    if (auto* btn = m_leaderShapeGroup->button(static_cast<int>(feat->LeaderShape.getValue()))) {
        btn->setChecked(true);
    }

    if (auto* btn = m_leaderSideGroup->button(static_cast<int>(feat->LeaderSide.getValue()))) {
        btn->setChecked(true);
    }

    ui->cbEndType->setCurrentIndex(static_cast<int>(feat->EndType.getValue()));

    const double angleDeg = feat->FrameAngle.getValue();
    ui->qsbFrameAngle->setValue(angleDeg);
    syncOrientationButtons(angleDeg);

    if (const auto* vp = resolveViewProvider()) {
        const QSignalBlocker blockLStyle(ui->cbLeaderLineStyle);
        const QSignalBlocker blockLWidth(ui->qsbLeaderLineWidth);
        const QSignalBlocker blockFStyle(ui->cbFrameLineStyle);
        const QSignalBlocker blockFWidth(ui->qsbFrameLineWidth);
        const QSignalBlocker blockFont(ui->fcbFont);
        const QSignalBlocker blockFontSize(ui->qsbFontSize);

        const int leaderStyle = static_cast<int>(vp->LeaderLineStyle.getValue());
        ui->cbLeaderLineStyle->setCurrentIndex(
            (leaderStyle >= 1 && leaderStyle <= ui->cbLeaderLineStyle->count()) ? (leaderStyle - 1) : -1
        );
        ui->qsbLeaderLineWidth->setValue(vp->LeaderLineWidth.getValue());

        const int frameStyle = static_cast<int>(vp->FrameLineStyle.getValue());
        ui->cbFrameLineStyle->setCurrentIndex(
            (frameStyle >= 1 && frameStyle <= ui->cbFrameLineStyle->count()) ? (frameStyle - 1) : -1
        );
        ui->qsbFrameLineWidth->setValue(vp->FrameLineWidth.getValue());

        ui->fcbFont->setCurrentFont(QFont(QString::fromUtf8(vp->Font.getValue())));
        ui->qsbFontSize->setValue(vp->FontSize.getValue());
    }
}

void TaskGeomTolerance::changeEvent(QEvent* event)
{
    if (event->type() == QEvent::LanguageChange) {
        ui->retranslateUi(this);
        setWindowTitle(
            m_isCreateMode ? tr("Create Geometric Tolerance") : tr("Edit Geometric Tolerance")
        );
        refreshSymbolTooltips();
        reloadLineStyleCombos();
    }
    else if (event->type() == QEvent::PaletteChange || event->type() == QEvent::StyleChange) {
        refreshIcons();
    }
    QWidget::changeEvent(event);
}

void TaskGeomTolerance::onSymbolClicked(int symbolId)
{
    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()) {
        feat->ToleranceType.setValue(static_cast<long>(symbolId));
    }
}

void TaskGeomTolerance::onValuesChanged()
{
    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()) {
        feat->ToleranceValue.setValue(ui->leToleranceValue->text().toUtf8().constData());
        feat->DatumA.setValue(ui->leDatumA->text().toUtf8().constData());
        feat->DatumB.setValue(ui->leDatumB->text().toUtf8().constData());
        feat->DatumC.setValue(ui->leDatumC->text().toUtf8().constData());
    }
}

void TaskGeomTolerance::onLeaderShapeClicked(int shapeId)
{
    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()){
        feat->LeaderShape.setValue(static_cast<long>(shapeId));
    }
}

void TaskGeomTolerance::onLeaderSideClicked(int sideId)
{
    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()){
        feat->LeaderSide.setValue(static_cast<long>(sideId));
    }
}

void TaskGeomTolerance::onEndTypeChanged(int arrowIndex)
{
    if (arrowIndex < 0) {
        return;
    }
    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()) {
        feat->EndType.setValue(static_cast<long>(arrowIndex));
    }
}

void TaskGeomTolerance::onLeaderStyleChanged(int comboIndex)
{
    if (comboIndex < 0) {
        return;
    }
    if (auto* vp = resolveViewProvider()) {
        vp->LeaderLineStyle.setValue(static_cast<long>(comboIndex + 1));
    }
}

void TaskGeomTolerance::onLeaderWidthChanged(double widthMM)
{
    if (auto* vp = resolveViewProvider()) {
        vp->LeaderLineWidth.setValue(std::max(0.01, widthMM));
    }
}

void TaskGeomTolerance::onFrameStyleChanged(int comboIndex)
{
    if (comboIndex < 0) {
        return;
    }
    if (auto* vp = resolveViewProvider()) {
        vp->FrameLineStyle.setValue(static_cast<long>(comboIndex + 1));
    }
}

void TaskGeomTolerance::onFrameWidthChanged(double widthMM)
{
    if (auto* vp = resolveViewProvider()) {
        vp->FrameLineWidth.setValue(std::max(0.01, widthMM));
    }
}

void TaskGeomTolerance::onFrameAngleChanged(double angleDeg)
{
    syncOrientationButtons(angleDeg);
    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()) {
        feat->FrameAngle.setValue(angleDeg);
    }
}

void TaskGeomTolerance::onHorizontalClicked()
{
    { // Scoped blocker so setValue(0.0) updates spinbox display without double-emitting valueChanged
        const QSignalBlocker blockAngle(ui->qsbFrameAngle);
        ui->qsbFrameAngle->setValue(0.0);
    }
    onFrameAngleChanged(0.0);
}

void TaskGeomTolerance::onVerticalClicked()
{
    { // Same as Horizontal
        const QSignalBlocker blockAngle(ui->qsbFrameAngle);
        ui->qsbFrameAngle->setValue(90.0);
    }
    onFrameAngleChanged(90.0);
}

void TaskGeomTolerance::onFontChanged(const QFont& font)
{
    if (auto* vp = resolveViewProvider()) {
        vp->Font.setValue(font.family().toUtf8().constData());
    }
}

void TaskGeomTolerance::onFontSizeChanged(double sizeMM)
{
    if (auto* vp = resolveViewProvider()) {
        vp->FontSize.setValue(std::max(0.1, sizeMM));
    }
}


void TaskGeomTolerance::cleanupEditSession()
{
    App::Document* appDoc = m_featRef.getDocument();
    if (!appDoc) {
        return;
    }
    Gui::Document* guiDoc = Gui::Application::Instance->getDocument(appDoc);
    App::DocumentObject* obj = m_featRef.getObject();
    Gui::ViewProvider* vp = (guiDoc && obj) ? guiDoc->getViewProvider(obj) : nullptr;
    if (guiDoc && vp && guiDoc->getInEdit() == vp) {
        guiDoc->resetEdit();
    }
}

bool TaskGeomTolerance::accept()
{
    App::Document* appDoc = m_featRef.getDocument();
    auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>();
    if (!appDoc) {
        return true;
    }

    if (feat) {
        const std::string docName = appDoc->getName();
        const std::string featName = feat->getNameInDocument();
        const int symId = std::max(0, m_symbolGroup->checkedId());
        const int shapeId = std::max(0, m_leaderShapeGroup->checkedId());
        const int sideId = std::max(0, m_leaderSideGroup->checkedId());
        const int arrowId = std::max(0, ui->cbEndType->currentIndex());
        const double angleDeg = ui->qsbFrameAngle->rawValue();

        const std::string valEsc = Base::Tools::escapeEncodeString(ui->leToleranceValue->text().toStdString());
        const std::string datAEsc = Base::Tools::escapeEncodeString(ui->leDatumA->text().toStdString());
        const std::string datBEsc = Base::Tools::escapeEncodeString(ui->leDatumB->text().toStdString());
        const std::string datCEsc = Base::Tools::escapeEncodeString(ui->leDatumC->text().toStdString());

        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.ToleranceType = %d", docName.c_str(), featName.c_str(), symId);
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.ToleranceValue = '%s'", docName.c_str(), featName.c_str(), valEsc.c_str());
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.DatumA = '%s'", docName.c_str(), featName.c_str(), datAEsc.c_str());
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.DatumB = '%s'", docName.c_str(), featName.c_str(), datBEsc.c_str());
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.DatumC = '%s'", docName.c_str(), featName.c_str(), datCEsc.c_str());
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.LeaderShape = %d", docName.c_str(), featName.c_str(), shapeId);
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.LeaderSide = %d", docName.c_str(), featName.c_str(), sideId);
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.EndType = %d", docName.c_str(), featName.c_str(), arrowId);
        Command::doCommand(Command::Doc, "App.getDocument('%s').%s.FrameAngle = %.6f", docName.c_str(), featName.c_str(), angleDeg);

        if (const auto* vp = resolveViewProvider()) {
            const int leaderStyle = (ui->cbLeaderLineStyle->currentIndex() >= 0)
                ? (ui->cbLeaderLineStyle->currentIndex() + 1)
                : static_cast<int>(vp->LeaderLineStyle.getValue());
            const int frameStyle = (ui->cbFrameLineStyle->currentIndex() >= 0)
                ? (ui->cbFrameLineStyle->currentIndex() + 1)
                : static_cast<int>(vp->FrameLineStyle.getValue());
            const double leaderWidthMM = std::max(0.01, ui->qsbLeaderLineWidth->rawValue());
            const double frameWidthMM = std::max(0.01, ui->qsbFrameLineWidth->rawValue());
            const std::string fontEsc = Base::Tools::escapeEncodeString(ui->fcbFont->currentFont().family().toStdString());
            const double fontSizeMM = std::max(0.1, ui->qsbFontSize->rawValue());

            Command::doCommand(Command::Gui, "Gui.getDocument('%s').%s.LeaderLineStyle = %d", docName.c_str(), featName.c_str(), leaderStyle);
            Command::doCommand(Command::Gui, "Gui.getDocument('%s').%s.LeaderLineWidth = %.6f", docName.c_str(), featName.c_str(), leaderWidthMM);
            Command::doCommand(Command::Gui, "Gui.getDocument('%s').%s.FrameLineStyle = %d", docName.c_str(), featName.c_str(), frameStyle);
            Command::doCommand(Command::Gui, "Gui.getDocument('%s').%s.FrameLineWidth = %.6f", docName.c_str(), featName.c_str(), frameWidthMM);
            Command::doCommand(Command::Gui, "Gui.getDocument('%s').%s.Font = '%s'", docName.c_str(), featName.c_str(), fontEsc.c_str());
            Command::doCommand(Command::Gui, "Gui.getDocument('%s').%s.FontSize = %.6f", docName.c_str(), featName.c_str(), fontSizeMM);

        }

        if (appDoc->hasPendingTransaction()) {
            appDoc->commitTransaction();
        }
        feat->recomputeFeature();
        feat->purgeTouched();
    }
    else if (appDoc->hasPendingTransaction()) { // Feature was unexpectedly removed while dialog was open
        appDoc->abortTransaction();
    }

    cleanupEditSession();
    Gui::Command::updateActive();
    return true;
}

bool TaskGeomTolerance::reject()
{
    App::Document* appDoc = m_featRef.getDocument();
    if (!appDoc) {
        return true;
    }

    cleanupEditSession();

    if (appDoc->hasPendingTransaction()) {
        appDoc->abortTransaction();
    }

    if (auto* feat = m_featRef.getObjectAs<TechDraw::DrawGeomTolerance>()) { // Non-null only in Edit mode (deleted in Create mode)
        feat->requestPaint();
        feat->purgeTouched();
    }

    Gui::Command::updateActive();
    return true;
}

// ============================================================================
// TaskDlgGeomTolerance
// ============================================================================

TaskDlgGeomTolerance::TaskDlgGeomTolerance(TechDraw::DrawGeomTolerance* feat, bool isCreateMode)
{
    m_widget = new TaskGeomTolerance(feat, isCreateMode);
    addTaskBox(
        Gui::BitmapFactory().pixmap("actions/TechDraw_GeometricTolerance"),
        m_widget,
        true,
        nullptr
    );
    setAutoCloseOnDeletedDocument(true);
    setAutoCloseOnTransactionChange(true);
}

bool TaskDlgGeomTolerance::accept()
{
    return m_widget->accept();
}

bool TaskDlgGeomTolerance::reject()
{
    return m_widget->reject();
}

void TaskDlgGeomTolerance::autoClosedOnTransactionChange()
{
    if (m_widget) {
        m_widget->cleanupEditSession();
    }
}

#include <Mod/TechDraw/Gui/moc_TaskGeomTolerance.cpp>
