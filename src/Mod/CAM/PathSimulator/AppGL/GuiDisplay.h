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

#pragma once

#include <QColor>
#include <QWidget>
#include <memory>
#include <utility>
#include <vector>

#include "MillMotion.h"
#include "TimelineWidgets.h"

class QAbstractButton;
class QButtonGroup;
class QPlainTextEdit;
class QSyntaxHighlighter;

namespace CAMSimulator
{
class Ui_GuiDisplay;

class GuiDisplay: public QWidget
{
    Q_OBJECT

public:
    explicit GuiDisplay(QWidget* parent = nullptr);
    ~GuiDisplay();

    void setPlaying(bool b);
    // play or pause, as the play button does
    void togglePlaying();
    void setSpeed(float s);
    void setStage(float f, int total);
    void setTime(float seconds, float totalSeconds);
    // feed in mm/s, 0 when not known; needed: the move cuts, so a feed of 0 is flagged
    void setFeed(float feed, bool rapid, bool needed = false);
    // the feed (mm/s) and spindle speed (rpm) the readouts' bars fill at; 0 for none
    void setRates(float feed, float rpm);
    void setOperationStarts(const std::vector<float>& starts);
    // the current operation, index counted from 0 (-1 for none) of count
    void setOperation(const QString& name, int index, int count);
    // The tool in the spindle, by its name, else its diameter in mm; number < 0 for none. next:
    // the tool the next tool change takes, 0 for none.
    void setTool(int number, const QString& name, float diameter, int next);
    // spindle speed in rpm, 0 when stopped or not known; needed: the tool turns as it cuts, so a
    // speed of 0 is flagged
    void setSpindle(float rpm, bool needed = false);
    // The tool tip in the program's coordinates (mm) and the rotary positions (degrees), as a
    // machine's display shows them, and how far the current move still goes on each; xyz empty
    // for none.
    void setPosition(
        const std::vector<float>& xyz,
        const QStringList& axisNames,
        const std::vector<float>& angles,
        const std::vector<float>& toGo,
        const std::vector<float>& anglesToGo
    );
    // the rotary turns, and the rotary axes' names
    void setRotaryTurns(const std::vector<SimTimeSpan>& spans, const QStringList& names);
    // the axes, the program listing and the timeline in the colors the preferences and the
    // theme have now
    void recolorPanels();
    void showIndexAngles(const QStringList& axisNames, const std::vector<float>& angles);

    void setStockVisible(bool b);
    void setBaseVisible(bool b);
    void setRotateEnabled(bool b);
    // sets the switch that sends changed, without sending it
    void setSwitch(void (GuiDisplay::*changed)(bool), bool on);
    // the part turns with the rotary table, else the tool tilts
    void setTablePose(bool b);
    // the program listing: rows, and each row's line (-1 for an operation's name)
    void setProgram(const QStringList& rows, const std::vector<int>& lines);
    // highlights the current line; -1 for none
    void setProgramLine(int line);
    // the readout box and the program listing show only once the simulation is ready to play
    void setReady(bool b);
    void setDexelEnabled(bool b);
    // playback pauses at program stops and at tool changes, as fractions of the program time
    void setPauses(const std::vector<float>& stops, const std::vector<float>& toolChanges);
    // the frame rate, 0 when none is drawn; shown only with shown (the DebugFps parameter)
    void setFps(float fps, bool shown);

Q_SIGNALS:
    void play(bool b);
    void singleStep();
    // play the rest of the current program line
    void stepLine();
    void nextMark();
    void previousMark();
    void speedChanged(float s);
    void stageChanged(float f);

    void viewAll();
    void stockVisibleChanged(bool b);
    void baseVisibleChanged(bool b);
    void rotateEnableChanged(bool b);
    void pathVisibleChanged(bool b);
    void ssaoEnableChanged(bool b);
    void edgesEnableChanged(bool b);
    void antialiasEnableChanged(bool b);
    void tablePoseEnableChanged(bool b);
    // a program line was clicked
    void programLineClicked(int line);
    void dexelEnableChanged(bool b);
    void axesEnableChanged(bool b);
    void pauseAtStopsChanged(bool b);
    void pauseAtToolChangesChanged(bool b);

protected:
    void resizeEvent(QResizeEvent* event) override;
    void changeEvent(QEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;
    // Clears to transparent first, so a partial repaint never blends over stale pixels.
    void paintEvent(QPaintEvent* event) override;

private Q_SLOTS:
    void on_playButton_clicked();
    void on_singleStepButton_clicked();
    void on_nextOpButton_clicked();
    void on_prevOpButton_clicked();

    void onSlowerFasterButtonClicked();
    void on_stageSlider_sliderMoved(int value);

private:
    // check the button of the current view
    void showView();
    // show the view picked: stock, model or both
    void pickView(int view);
    // the timeline's marks in the color that shows on its groove, as the theme draws it
    void inkTimeline();
    // the readout box and the control bar as solid as the theme wants them (see panelShade)
    void shadePanels();
    // the slider's tooltip: each rotary axis's name in its color
    void showAxisLegend();
    QWidget* consolePanel = nullptr;

    Ui_GuiDisplay* ui;
    // the program, under the readouts
    void showProgram(bool show);
    // sizes the readout box as last left, kept inside the view: narrower and its program
    // shorter while the view is too small
    void fitReadouts();
    void markProgram();
    QWidget* programPanel = nullptr;
    // the readouts: frame rate, operation, position, feed, spindle and tool
    QWidget* infoPanel = nullptr;
    struct Readouts;
    std::unique_ptr<Readouts> readouts;
    // makes the readout box's rows, as a machine's display
    void buildReadouts();
    // the readouts' height as shown, over the program
    int readoutsAbove();
    // the readouts stacked, or the axes beside the rest when the box is wide
    void arrangeReadouts(bool sideBySide);
    bool ready = false;          // the simulation is ready to play: the panels show
    bool programWanted = false;  // the program listing is toggled on
    QPlainTextEdit* programText = nullptr;
    QSyntaxHighlighter* programColors = nullptr;  // colors the program listing's lines
    // switch buttons, by the signal each sends
    std::vector<std::pair<void (GuiDisplay::*)(bool), QAbstractButton*>> switchButtons;
    std::vector<int> programRowLines;  // the line each row is
    std::vector<int> programLineRows;  // the row each line is in
    // the row a click on the program began on
    int programPressRow = -1;
    int programLine = -1;
    // the view buttons, and the settings, one button of each picked
    QButtonGroup* viewGroup = nullptr;
    QButtonGroup* tablePoseGroup = nullptr;
    QButtonGroup* engineGroup = nullptr;
    OperationMarkers* opMarkers = nullptr;
    AxisNames* axisNames;
    // where each time shows on the slider, and the time shown now (0 to 1)
    TimelineScale timeScale;
    float stage = 0;
    // puts the slider's handle at stage
    void showStage();

    bool playing = true;
    float speed = 1;
    bool dexel = false;  // dexel playback, which offers faster speeds

    bool stockVisible = true;
    bool baseVisible = false;
};

}  // namespace CAMSimulator
