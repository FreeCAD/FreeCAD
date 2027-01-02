// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2024 Shai Seger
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

#include "GuiDisplay.h"
#include "CAMSettings.h"
#include "PanelTheme.h"
#include "TimelineWidgets.h"

#include "ui_GuiDisplay.h"
#include <QButtonGroup>
#include <QFontMetrics>
#include <QLabel>
#include <QMenu>
#include <QScreen>
#include <QToolButton>
#include <QWidgetAction>
#include <QPaintEvent>
#include <QPainter>
#include <Base/Quantity.h>
#include <Base/Unit.h>
#include <algorithm>
#include <cmath>
#include <functional>
#include <string>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"

namespace CAMSimulator
{

namespace
{

// Buttons in a row, one picked, framed as one control (the widget named name): the picked one in
// the theme's accent, the ends rounded as the frame is (segment, set by GuiDisplay), the frame and
// the lines between the buttons in the panels' text color, as the theme has it. (Not the palette's:
// Qt can start FreeCAD with a dark palette or a light one under the same theme.)
QString segmentedStyle(const QString& name)
{
    const PanelTheme& theme = panelTheme();
    return QStringLiteral(
               "QToolButton { border: none; border-left: 1px solid %1; border-radius: 0px; "
               "background: transparent; padding: 2px 8px; margin: 0px; }"
               "QToolButton[segment=\"first\"] { border-left: none; border-top-left-radius: 3px; "
               "border-bottom-left-radius: 3px; }"
               "QToolButton[segment=\"last\"] { border-top-right-radius: 3px; "
               "border-bottom-right-radius: 3px; }"
               "QToolButton:checked { background: %2; color: white; }"
               "QToolButton:hover:!checked { background: %3; }"
               "QToolButton:disabled { color: %4; }"
               "QWidget#%5 { border: 1px solid %1; border-radius: 4px; }"
    )
        .arg(
            styleColor(theme.ink, 180),
            theme.accent.name(),
            styleColor(theme.ink, 40),
            styleColor(theme.ink, 120),
            name
        );
}

}  // namespace

GuiDisplay::GuiDisplay(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui_GuiDisplay)
{
    ui->setupUi(this);

    // Give each readout the width of its longest text, so the row does not shift as values change.
    const QFontMetrics metrics(ui->timeLabel->font());
    const int padding = 16;
    ui->timeLabel->setMinimumWidth(
        metrics.horizontalAdvance(QStringLiteral("00:00:00 / 00:00:00")) + padding
    );
    ui->feedLabel->setMinimumWidth(
        metrics.horizontalAdvance(tr("Rapid %1").arg(QStringLiteral("00000.0 mm/min"))) + padding
    );
    ui->fpsLabel->setMinimumWidth(
        metrics.horizontalAdvance(tr("%1 fps").arg(QStringLiteral("000"))) + padding
    );
    // The readouts keep fixed widths; the operation name, which can be long, takes the remaining
    // space.
    ui->speedLabel->setMinimumWidth(metrics.horizontalAdvance(QStringLiteral("x1000")));
    for (QLabel* label : {ui->speedLabel, ui->timeLabel, ui->feedLabel, ui->fpsLabel}) {
        label->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    }
    ui->opLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    // a row of buttons, one picked: each button's value is its place in the row
    const auto addChoice = [this](
                               std::initializer_list<QAbstractButton*> buttons,
                               const std::function<void(int)>& picked
                           ) {
        auto group = new QButtonGroup(this);
        int value = 0;
        for (QAbstractButton* button : buttons) {
            group->addButton(button, value++);
        }
        connect(group, &QButtonGroup::idClicked, this, picked);
        return group;
    };
    // the views, one picked: stock, model, both
    viewGroup = addChoice(
        {ui->stockViewButton, ui->modelViewButton, ui->bothViewButton},
        [this](int view) { pickView(view); }
    );
    showView();
    for (QWidget* choice : {ui->viewChoice, ui->turnPartChoice}) {
        // the buttons inside the frame, as tall as it is
        QLayout* row = choice->layout();
        row->setContentsMargins(1, 1, 1, 1);
        for (int i = 0; i < row->count(); ++i) {
            QWidget* button = row->itemAt(i)->widget();
            button->setSizePolicy(button->sizePolicy().horizontalPolicy(), QSizePolicy::Preferred);
            if (i == 0) {
                button->setProperty("segment", QStringLiteral("first"));
            }
            else if (i == row->count() - 1) {
                button->setProperty("segment", QStringLiteral("last"));
            }
        }
        choice->setAttribute(Qt::WA_StyledBackground);
        choice->setStyleSheet(segmentedStyle(choice->objectName()));
    }
    // a thin line between the bar's groups of buttons, in place of each spacer
    for (QSpacerItem* spacer : {ui->transportSpacer, ui->viewSpacer, ui->machineSpacer}) {
        const int at = ui->horizontalLayout->indexOf(spacer);
        ui->horizontalLayout->removeItem(spacer);
        delete spacer;
        auto line = new QWidget(this);
        line->setFixedSize(1, 20);
        line->setAttribute(Qt::WA_StyledBackground);
        // half seen
        line->setStyleSheet(QStringLiteral("background: %1").arg(styleColor(panelTheme().ink, 90)));
        ui->horizontalLayout->insertSpacing(at, 6);
        ui->horizontalLayout->insertWidget(at + 1, line);
        ui->horizontalLayout->insertSpacing(at + 2, 6);
    }

    opMarkers = new OperationMarkers(ui->stageSlider, timeScale);
    ui->stageSlider->installEventFilter(this);

    // the rotary axes' names left of the slider, beside their lanes
    const int sliderRow = ui->verticalLayout->indexOf(ui->stageSlider);
    ui->verticalLayout->removeWidget(ui->stageSlider);
    auto row = new QHBoxLayout();
    row->setSpacing(0);
    axisNames = new AxisNames(this);
    row->addWidget(axisNames);
    row->addWidget(ui->stageSlider);
    ui->verticalLayout->insertLayout(sliderRow, row);

    // the frame rate goes in the top left corner, away from the control bar
    ui->horizontalLayout->removeWidget(ui->fpsLabel);
    ui->verticalLayout->insertWidget(0, ui->fpsLabel, 0, Qt::AlignLeft | Qt::AlignTop);

    playing = true;
    setPlaying(false);

    speed = 0;
    setSpeed(1);

    connect(ui->slowerButton, &QToolButton::clicked, this, &GuiDisplay::onSlowerFasterButtonClicked);
    connect(ui->fasterButton, &QToolButton::clicked, this, &GuiDisplay::onSlowerFasterButtonClicked);
    connect(ui->viewAllButton, &QToolButton::clicked, this, &GuiDisplay::viewAll);
    connect(ui->rotateButton, &QToolButton::toggled, this, &GuiDisplay::rotateEnableChanged);
    // a switch button, found again by setSwitch through its signal
    const auto addSwitch = [this](QAbstractButton* button, void (GuiDisplay::*changed)(bool)) {
        connect(button, &QAbstractButton::toggled, this, changed);
        switchButtons.emplace_back(changed, button);
    };
    addSwitch(ui->pathButton, &GuiDisplay::pathVisibleChanged);
    addSwitch(ui->axesButton, &GuiDisplay::axesEnableChanged);
    addSwitch(ui->edgesCheck, &GuiDisplay::edgesEnableChanged);
    addSwitch(ui->ssaoCheck, &GuiDisplay::ssaoEnableChanged);
    addSwitch(ui->antialiasCheck, &GuiDisplay::antialiasEnableChanged);
    addSwitch(ui->pauseAtStopsCheck, &GuiDisplay::pauseAtStopsChanged);
    addSwitch(ui->pauseAtToolChangesCheck, &GuiDisplay::pauseAtToolChangesChanged);

    tablePoseGroup = addChoice({ui->turnPartOffButton, ui->turnPartOnButton}, [this](int pose) {
        Q_EMIT tablePoseEnableChanged(pose != 0);
    });
    setTablePose(true);

    // the stop at and settings panels drop down from their buttons (opened above them by
    // eventFilter)
    const auto addPopup = [this](QToolButton* button, QWidget* panel) {
        ui->verticalLayout->removeWidget(panel);
        auto menu = new QMenu(button);
        auto action = new QWidgetAction(menu);
        action->setDefaultWidget(panel);
        menu->addAction(action);
        menu->installEventFilter(this);
        button->setMenu(menu);
        button->setPopupMode(QToolButton::InstantPopup);
    };
    addPopup(ui->stopAtButton, ui->stopPanel);
    addPopup(ui->settingsButton, ui->settingsPanel);
    // the drop-down arrow would cover the settings icon
    ui->settingsButton->setStyleSheet(
        QStringLiteral("QToolButton::menu-indicator { image: none; width: 0px; }")
    );
}

GuiDisplay::~GuiDisplay()
{
    delete ui;
}

void GuiDisplay::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setCompositionMode(QPainter::CompositionMode_Source);
    painter.fillRect(event->rect(), Qt::transparent);
}

bool GuiDisplay::eventFilter(QObject* watched, QEvent* event)
{
    // a drop-down panel opens a little above its button, right edges lined up: the bar is at
    // the bottom
    if (event->type() == QEvent::Show) {
        if (auto menu = qobject_cast<QMenu*>(watched); menu && menu->parentWidget()) {
            const int gap = 8;
            const QWidget* button = menu->parentWidget();
            const QPoint corner = button->mapToGlobal(QPoint(button->width(), 0));
            const int left = button->screen()->availableGeometry().left();
            menu->move(std::max(left, corner.x() - menu->width()), corner.y() - menu->height() - gap);
        }
    }
    // keep the markers the same size as the slider they cover
    if (watched == ui->stageSlider && event->type() == QEvent::Resize) {
        opMarkers->setGeometry(ui->stageSlider->rect());
        // the turns' room is in pixels
        if (timeScale.fit(ui->stageSlider)) {
            showStage();
        }
    }
    return QWidget::eventFilter(watched, event);
}

void GuiDisplay::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    setMask(childrenRegion());
}

void GuiDisplay::setPlaying(bool b)
{
    if (b == playing) {
        return;
    }

    playing = b;

    const auto icon = playing ? ":/gl_simulator/Pause.png" : ":/gl_simulator/Play.png";
    ui->playButton->setIcon(QIcon(QString::fromUtf8(icon)));
}

void GuiDisplay::togglePlaying()
{
    if (ui->playButton->isEnabled()) {
        on_playButton_clicked();
    }
}

void GuiDisplay::on_playButton_clicked()
{
    setPlaying(!playing);
    Q_EMIT play(playing);
}

void GuiDisplay::on_singleStepButton_clicked()
{
    setPlaying(false);
    Q_EMIT singleStep();
}

void GuiDisplay::on_nextOpButton_clicked()
{
    Q_EMIT nextMark();
}

void GuiDisplay::on_prevOpButton_clicked()
{
    Q_EMIT previousMark();
}

void GuiDisplay::setRotaryTurns(const std::vector<SimTimeSpan>& spans, const QStringList& names)
{
    opMarkers->setSpans(spans);
    if (timeScale.set(spans, ui->stageSlider)) {
        showStage();
    }
    if (names != axisNames->names()) {
        axisNames->setNames(names);
        // the slider's tooltip is the legend: each axis name in its color
        QString tip = tr("When the rotary axes turn:");
        for (int k = 0; k < names.size(); k++) {
            tip += QStringLiteral(" <b style='color:%1'>%2</b>")
                       .arg(RotaryAxisColor(k).name(), names[k]);
        }
        ui->stageSlider->setToolTip(names.isEmpty() ? QString() : tip);
    }
}

void GuiDisplay::showIndexAngles(const QStringList& axisNames, const std::vector<float>& angles)
{
    // shown in place of the feed during an index turn, each axis name in its color
    QString text = tr("Index");
    for (size_t k = 0; k < angles.size() && (int)k < axisNames.size(); k++) {
        text += QStringLiteral(" &nbsp;<b style='color:%1'>%2</b> %3°")
                    .arg(RotaryAxisColor((int)k).name(), axisNames[(int)k])
                    .arg(angles[k], 0, 'f', 1);
    }
    setFeedLabel(text, false);
}

void GuiDisplay::setOperationStarts(const std::vector<float>& starts)
{
    opMarkers->setStarts(starts);
}

namespace
{

// set a label's text or style only when it changes, to avoid relayouts
void setLabelText(QLabel* label, const QString& text)
{
    if (label->text() != text) {
        label->setText(text);
    }
}

void setLabelStyle(QLabel* label, const QString& style)
{
    if (label->styleSheet() != style) {
        label->setStyleSheet(style);
    }
}

// check a button without signaling
void setQuietly(QAbstractButton* button, bool checked)
{
    QSignalBlocker blocker(button);
    button->setChecked(checked);
}

// a choice's button for a value
void setChoice(QButtonGroup* group, int value)
{
    if (QAbstractButton* button = group->button(value)) {
        button->setChecked(true);
    }
}

// style for readouts spaced from their left neighbor
QString paddedLabelStyle(const QString& color)
{
    return QStringLiteral("color:%1; padding-left:12px").arg(color);
}

QString formatTime(float seconds)
{
    const int s = (int)std::lround(seconds);
    if (s >= 3600) {
        return QStringLiteral("%1:%2:%3")
            .arg(s / 3600)
            .arg((s / 60) % 60, 2, 10, QLatin1Char('0'))
            .arg(s % 60, 2, 10, QLatin1Char('0'));
    }
    return QStringLiteral("%1:%2").arg(s / 60).arg(s % 60, 2, 10, QLatin1Char('0'));
}

}  // namespace

void GuiDisplay::setOperation(const QString& name)
{
    setLabelText(ui->opLabel, name);
}

void GuiDisplay::setSpeed(float s)
{
    if (s == speed) {
        return;
    }

    speed = s;
    ui->speedLabel->setText(tr("x%1").arg(speed));
}

// CSG playback speeds; 1 is 60 path steps a second
static const std::vector<float> speeds = {0.5f, 1, 2, 5, 10, 15, 25, 50};

void GuiDisplay::onSlowerFasterButtonClicked()
{
    const std::vector<float>& list = speeds;
    // the listed speed nearest the current one
    auto it = std::ranges::min_element(list, {}, [this](float s) { return std::fabs(s - speed); });

    const bool slower = sender() == ui->slowerButton;
    const bool faster = !slower;

    if (slower && it != list.begin()) {
        it--;
    }
    else if (faster && it != (list.end() - 1)) {
        it++;
    }

    setSpeed(*it);
    Q_EMIT speedChanged(*it);
}

void GuiDisplay::setStage(float f, int total)
{
    stage = f;
    ui->stageSlider->setMaximum(total);
    showStage();
}

void GuiDisplay::showStage()
{
    const int total = ui->stageSlider->maximum();
    ui->stageSlider->setValue((int)std::lround(timeScale.toSlider(stage) * (float)total));
}

void GuiDisplay::setTime(float seconds, float totalSeconds)
{
    setLabelText(
        ui->timeLabel,
        QStringLiteral("%1 / %2").arg(formatTime(seconds), formatTime(totalSeconds))
    );
}

void GuiDisplay::setFeedLabel(const QString& text, bool rapid)
{
    setLabelText(ui->feedLabel, text);
    // rapid moves are shown in red
    feedRapid = rapid;
    setLabelStyle(ui->feedLabel, paddedLabelStyle((rapid ? rapidInk : ink).name()));
}

void GuiDisplay::setBackgroundColor(const QColor& background)
{
    // perceived brightness (Rec. 601 luma); above lightLuma the readouts use dark text
    const double luma = 0.299 * background.redF() + 0.587 * background.greenF()
        + 0.114 * background.blueF();
    const double lightLuma = 0.55;
    const bool light = luma > lightLuma;
    ink = light ? QColor(25, 25, 25) : QColor(Qt::white);
    rapidInk = light ? QColor(200, 30, 30) : QColor(255, 80, 80);
    restyle();
}

void GuiDisplay::restyle()
{
    const QString color = ink.name();
    setLabelStyle(ui->speedLabel, QStringLiteral("color:%1").arg(color));
    const QString padded = paddedLabelStyle(color);
    for (QLabel* label : {ui->timeLabel, ui->fpsLabel, ui->opLabel}) {
        setLabelStyle(label, padded);
    }
    setFeedLabel(ui->feedLabel->text(), feedRapid);
    QColor mark = ink;
    mark.setAlpha(200);
    opMarkers->setInk(mark);
}

void GuiDisplay::setFeed(float feed, bool rapid)
{
    if (feed <= 0) {
        setFeedLabel(rapid ? tr("Rapid") : QString(), rapid);
        return;
    }
    // feed is in mm/s; shown in the user's unit schema, to one decimal
    double factor = 1;
    std::string unit;
    Base::Quantity(feed, Base::Unit::Velocity).getUserString(factor, unit);
    const QString rate = QStringLiteral("%1 %2")
                             .arg(feed / (factor != 0 ? factor : 1.0), 0, 'f', 1)
                             .arg(QString::fromStdString(unit));
    setFeedLabel(rapid ? tr("Rapid %1").arg(rate) : tr("F %1").arg(rate), rapid);
}

void GuiDisplay::on_stageSlider_sliderMoved(int value)
{
    const float f = timeScale.toTime((float)value / (float)ui->stageSlider->maximum());
    Q_EMIT stageChanged(f);
}

void GuiDisplay::setStockVisible(bool b)
{
    stockVisible = b;

    showView();
}

void GuiDisplay::setBaseVisible(bool b)
{
    baseVisible = b;

    showView();
}

void GuiDisplay::showView()
{
    int view = 0;
    if (stockVisible && baseVisible) {
        view = 2;
    }
    else if (baseVisible) {
        view = 1;
    }
    setChoice(viewGroup, view);
}

void GuiDisplay::pickView(int view)
{
    // stock, model, both
    const bool sv = view == 0 || view == 2;
    const bool bv = view != 0;

    if (sv != stockVisible) {
        setStockVisible(sv);
        Q_EMIT stockVisibleChanged(sv);
    }

    if (bv != baseVisible) {
        setBaseVisible(bv);
        Q_EMIT baseVisibleChanged(bv);
    }
}

void GuiDisplay::setRotateEnabled(bool b)
{
    ui->rotateButton->setChecked(b);
}

void GuiDisplay::setPauses(const std::vector<float>& stops, const std::vector<float>& toolChanges)
{
    opMarkers->setPauses(stops, toolChanges);
}

void GuiDisplay::setFps(float fps, bool shown)
{
    if (ui->fpsLabel->isHidden() == shown) {
        ui->fpsLabel->setVisible(shown);
        // only what the mask covers shows over the view
        layout()->activate();
        setMask(childrenRegion());
    }
    setLabelText(ui->fpsLabel, fps > 0 ? tr("%1 fps").arg(fps, 0, 'f', 0) : QString());
}

void GuiDisplay::setSwitch(void (GuiDisplay::*changed)(bool), bool on)
{
    for (const auto& [signal, button] : switchButtons) {
        if (signal == changed) {
            setQuietly(button, on);
        }
    }
}

void GuiDisplay::setTablePose(bool b)
{
    setChoice(tablePoseGroup, b ? 1 : 0);
}

}  // namespace CAMSimulator
