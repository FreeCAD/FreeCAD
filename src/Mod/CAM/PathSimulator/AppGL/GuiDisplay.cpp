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
#include <QFontDatabase>
#include <QFontInfo>
#include <QFrame>
#include <QBoxLayout>
#include <QGridLayout>
#include <QFontMetrics>
#include <QLabel>
#include <QMenu>
#include <QMouseEvent>
#include <QPlainTextEdit>
#include <QPainterPath>
#include <QPointer>
#include <QRegularExpression>
#include <QSyntaxHighlighter>
#include <QTextBlock>
#include <QTextCharFormat>
#include <QScreen>
#include <QTimer>
#include <QToolButton>
#include <QHBoxLayout>
#include <QIcon>
#include <QImage>
#include <QSlider>
#include <QVBoxLayout>
#include <QWidgetAction>
#include <QPaintEvent>
#include <QPainter>
#include <App/Application.h>
#include <Base/Color.h>
#include <Base/Unit.h>
#include <Gui/ViewParams.h>
#include <algorithm>
#include <cmath>
#include <functional>
#include <optional>
#include <string>

// include this last as the defines can mess up other includes
#include "OpenGlWrapper.h"
#include "SimUnits.h"

namespace CAMSimulator
{

namespace
{

// The overlay takes the mouse only where its panels are, so the view under it takes the rest; with
// none shown, nowhere: an empty mask would be none, the whole overlay taking it.
void maskToPanels(QWidget* overlay)
{
    const QRegion panels = overlay->childrenRegion();
    overlay->setMask(panels.isEmpty() ? QRegion(-1, -1, 1, 1) : panels);
}

// The panel color a label or line is drawn in, kept on it so shadePanels restyles it when the
// theme changes
const char* const PanelInkProperty = "panelInk";
enum class PanelInk
{
    Ink,
    Dim,
    Amber,
    Rule,       // a thin line between the parts of the readout box
    Separator,  // a thin line between the bar's groups of buttons
};
void setPanelInk(QWidget* widget, PanelInk ink);

// a thin line between the parts of the readout box
QFrame* panelRule(QWidget* parent)
{
    auto line = new QFrame(parent);
    setPanelInk(line, PanelInk::Rule);
    line->setFixedHeight(1);
    return line;
}

// How solid the panels over the view are, in percent, as the settings panel sets it
constexpr int DefaultPanelOpacity = 90;

int panelOpacity()
{
    return (int)SimulatorParams()->GetInt("PanelOpacity", DefaultPanelOpacity);
}

// that as an alpha, 0 to 255
int panelShade()
{
    constexpr int Opaque = 255;
    constexpr int Percent = 100;
    return (int)std::lround(std::clamp(panelOpacity(), 0, Percent) * Opaque / (double)Percent);
}

// A see-through window over the simulation, dragged by its title, fitting its contents, which
// any of its corners sizes, the opposite one staying put, or any of its edges, the other way only.
// What it holds keeps the arrow, so only the title shows the move cursor.
// moved is called after a move or resize, dropped after the user moves or resizes it. Where it
// was put stays where it is wanted, kept inside the view as the view resizes.
class FloatingPanel: public QFrame
{
public:
    FloatingPanel(const QString& title, QWidget* parent, std::function<void()> moved)
        : QFrame(parent)
        , mMoved(std::move(moved))
    {
        setObjectName(QStringLiteral("FloatingPanel"));
        setShade(panelShade());
        auto layout = new QVBoxLayout(this);
        layout->setSpacing(0);
        // the lower corners and the edges in the margin, over neither the readouts nor the program
        layout->setContentsMargins(Edge, 0, Edge, Grip);
        layout->setSizeConstraint(QLayout::SetFixedSize);
        // the panel takes the presses on its title and shows the cursor there, so its upper
        // corners show they size it
        mTitle = new QLabel(title, this);
        mTitle->setObjectName(QStringLiteral("FloatingPanelTitle"));
        mTitle->setAttribute(Qt::WA_TransparentForMouseEvents);
        layout->addWidget(mTitle);
        addBand(mTitle);
        setMouseTracking(true);
    }

protected:
    void mousePressEvent(QMouseEvent* event) override
    {
        const QPoint at = event->position().toPoint();
        mCorner = cornerAt(at);
        mResizing = mCorner != NoCorner;
        mDragging = !mResizing && onTitle(at);
        mFrom = event->globalPosition().toPoint();
        mStart = geometry();
        if (mResizing) {
            mResize({0, 0}, true);
        }
        event->accept();
    }
    void mouseMoveEvent(QMouseEvent* event) override
    {
        const QPoint shift = event->globalPosition().toPoint() - mFrom;
        if (mDragging) {
            moveInside(mStart.topLeft() + shift);
        }
        else if (mResizing) {
            // fitting its contents: they take the change, as wider or taller toward the corner
            mResize(grown(shift), false);
            adjustSize();
            keepOppositeCorner();
        }
        else {
            showCursor(event->position().toPoint());
        }
    }
    void mouseReleaseEvent(QMouseEvent* event) override
    {
        // the corner's cursor is not left on once the corner is let go
        showCursor(event->position().toPoint());
        if (mDragging || mResizing) {
            mWanted = pos();
            if (mDropped) {
                mDropped();
            }
        }
        mDragging = mResizing = false;
        mCorner = NoCorner;
        event->accept();
    }
    void moveEvent(QMoveEvent* event) override
    {
        QFrame::moveEvent(event);
        mMoved();
    }
    void resizeEvent(QResizeEvent* event) override
    {
        QFrame::resizeEvent(event);
        placeMinimizeButton();
        mMoved();
    }
    void paintEvent(QPaintEvent* event) override
    {
        QFrame::paintEvent(event);
        // the bands, the whole width inside the border, its corners rounded
        QPainter painter(this);
        QPainterPath inside;
        inside.addRoundedRect(QRectF(rect()).adjusted(1, 1, -1, -1), BandRadius, BandRadius);
        painter.setClipPath(inside);
        for (const QPointer<QWidget>& band : mBands) {
            if (!band || !band->isVisibleTo(this)) {
                continue;
            }
            const QRect at(0, band->mapTo(this, QPoint(0, 0)).y(), width(), band->height());
            painter.fillRect(at, panelInk(22));
            painter.setPen(panelInk(36));
            painter.drawLine(at.left(), at.bottom(), at.right(), at.bottom());
            if (band != mTitle) {
                painter.drawLine(at.left(), at.top(), at.right(), at.top());
            }
        }
    }

public:
    void setDropped(std::function<void()> dropped)
    {
        mDropped = std::move(dropped);
    }
    // How its corners size its contents: resize is called with start true as a corner is taken,
    // then with how much wider and taller dragging it has made the panel, and sizes the contents
    // for it.
    void setResize(std::function<void(const QPoint& shift, bool start)> resize)
    {
        mResize = std::move(resize);
    }
    // A button at the right of its title minimizes it to the title and restores it; minimize
    // shows or hides what it holds.
    void setMinimize(
        const QString& minimizeTip,
        const QString& restoreTip,
        std::function<void(bool minimized)> minimize
    )
    {
        mMinimizeTip = minimizeTip;
        mRestoreTip = restoreTip;
        mMinimize = std::move(minimize);
        mMinimizeButton = new QToolButton(this);
        styleHeadingButton(mMinimizeButton);
        mMinimizeButton->setCursor(Qt::ArrowCursor);
        connect(mMinimizeButton, &QToolButton::clicked, this, [this] { setMinimized(!mMinimized); });
        // room for it on the title alone
        mTitle->setMinimumWidth(mTitle->sizeHint().width() + mTitle->sizeHint().height() + Grip);
        placeMinimizeButton();
    }
    // how high its title is, for other headings to match
    int titleHeight() const
    {
        // with its style sheet's padding, which it may not have taken on yet
        mTitle->ensurePolished();
        return mTitle->sizeHint().height();
    }
    // A heading's button, as the one minimizing it at the right of its title: small and boxed,
    // a little wider than high, so its hover shows around the sign.
    static void styleHeadingButton(QToolButton* button)
    {
        // larger with a larger text than the default
        button->ensurePolished();
        const int high = std::max(HeadingButtonHeight, QFontMetrics(button->font()).ascent());
        button->setFixedSize(high * HeadingButtonWidth / HeadingButtonHeight, high);
        const QColor ink = panelTheme().ink;
        button->setStyleSheet(QStringLiteral(
                                  "QToolButton { border: 1px solid %1; border-radius: 3px; "
                                  "padding: 0px; }"
                                  "QToolButton:hover { color: %2; background: %3; }"
        )
                                  .arg(styleColor(ink, 60), styleColor(ink, 255), styleColor(ink, 40)));
    }
    void setMinimized(bool minimized)
    {
        mMinimized = minimized;
        mMinimizeButton->setText(minimized ? QStringLiteral("+") : QStringLiteral("\u2212"));
        mMinimizeButton->setToolTip(minimized ? mRestoreTip : mMinimizeTip);
        // the title alone: no lower corners to take
        layout()->setContentsMargins(Edge, 0, Edge, minimized ? 0 : Grip);
        mMinimize(minimized);
    }
    bool minimized() const
    {
        return mMinimized;
    }
    // how solid its background is, 0 to 255 (see panelShade), in the theme's colors
    void setShade(int shade)
    {
        const PanelTheme& theme = panelTheme();
        const QString sheet = QStringLiteral(
                                  // what is inside it shows the panel through, whatever the theme
                                  // gives widgets
                                  "QWidget { background: transparent; }"
                                  "#FloatingPanel { background: %1; border: 1px solid %2; "
                                  "border-radius: 4px; }"
                                  "QLabel { color: %3; padding: 2px 6px; }"
                                  // on a band (see addBand)
                                  "#FloatingPanelTitle { color: %4; padding: 4px 6px; }"
                                  "QPlainTextEdit { background: transparent; color: %5; "
                                  "border: none; }"
                                  "QToolButton { color: %4; border: none; padding: 0; }"
                                  "QToolButton:hover { color: %6; background: %7; }"
        )
                                  .arg(
                                      styleColor(theme.body, shade),
                                      styleColor(theme.ink, 60),
                                      styleColor(theme.ink, 220),
                                      styleColor(theme.ink, 170),
                                      styleColor(theme.ink, 235),
                                      styleColor(theme.ink, 255),
                                      styleColor(theme.ink, 40)
                                  );
        if (styleSheet() != sheet) {
            setStyleSheet(sheet);
        }
    }
    // Behind widget, a band the panel's whole width, edge to edge past its margins: a heading,
    // as its title is.
    void addBand(QWidget* widget)
    {
        mBands.emplace_back(widget);
        update();
    }
    // what it holds, under its title, with the arrow rather than the panel's cursor
    void addContents(QWidget* contents)
    {
        contents->setCursor(Qt::ArrowCursor);
        layout()->addWidget(contents);
    }
    // puts it at, kept inside the view
    void setWanted(const QPoint& at)
    {
        mWanted = at;
        fitInside();
    }
    // back where it is wanted, as far as the view allows
    void fitInside()
    {
        const QRect inside = room();
        if (!mWanted || inside.width() <= 0 || inside.height() <= 0) {
            return;
        }
        moveInside(*mWanted);
    }
    // kept above bar while it shows, as the view's bottom is
    void keepAbove(QWidget* bar)
    {
        mBar = bar;
    }
    // the part of the view it is kept in: the view above the bar
    QRect room() const
    {
        QRect inside = parentWidget()->rect();
        if (mBar && mBar->isVisibleTo(parentWidget())) {
            inside.setBottom(std::min(inside.bottom(), mBar->geometry().top() - BarGap));
        }
        return inside;
    }

private:
    enum Corner
    {
        NoCorner,
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight,
        // an edge: sized that way only
        Left,
        Right,
        Top,
        Bottom,
    };
    // the corner at is in, within Grip of both its edges
    Corner cornerAt(const QPoint& at) const
    {
        if (mMinimized) {
            return NoCorner;
        }
        const bool onLeft = at.x() < Grip;
        const bool onRight = at.x() > width() - Grip;
        const bool onTop = at.y() < Grip;
        const bool onBottom = at.y() > height() - Grip;
        if (onTop && onLeft) {
            return TopLeft;
        }
        if (onTop && onRight) {
            return TopRight;
        }
        if (onBottom && onLeft) {
            return BottomLeft;
        }
        if (onBottom && onRight) {
            return BottomRight;
        }
        if (onLeft) {
            return Left;
        }
        if (onRight) {
            return Right;
        }
        if (onBottom) {
            return Bottom;
        }
        // the top edge only along the title's upper rim: the rest of the title drags the panel
        if (at.y() < Edge) {
            return Top;
        }
        return NoCorner;
    }
    bool onTitle(const QPoint& at) const
    {
        return at.y() <= mTitle->geometry().bottom();
    }
    bool left() const
    {
        return mCorner == TopLeft || mCorner == BottomLeft || mCorner == Left;
    }
    bool top() const
    {
        return mCorner == TopLeft || mCorner == TopRight || mCorner == Top;
    }
    // How much wider and taller dragging the corner by shift makes the panel: toward the corner,
    // never past the view's edge.
    QPoint grown(const QPoint& shift) const
    {
        const QRect inside = room();
        const int roomX = left() ? mStart.x() : inside.width() - mStart.x() - mStart.width();
        const int roomY = top() ? mStart.y() : inside.height() - mStart.y() - mStart.height();
        // an edge sizes one way
        const bool wide = mCorner != Top && mCorner != Bottom;
        const bool tall = mCorner != Left && mCorner != Right;
        return {
            wide ? std::min(left() ? -shift.x() : shift.x(), std::max(0, roomX)) : 0,
            tall ? std::min(top() ? -shift.y() : shift.y(), std::max(0, roomY)) : 0
        };
    }
    // sized from a corner: the corner across from it where it was as the corner was taken, as
    // far as the view allows: stacking its readouts can make it taller than the room above it
    void keepOppositeCorner()
    {
        moveInside(
            {left() ? mStart.x() + mStart.width() - width() : mStart.x(),
             top() ? mStart.y() + mStart.height() - height() : mStart.y()}
        );
    }
    // at the right of its title, clear of the corner
    void placeMinimizeButton()
    {
        if (mMinimizeButton) {
            const int middle = (mTitle->sizeHint().height() - mMinimizeButton->height()) / 2;
            mMinimizeButton->move(width() - ButtonInset - mMinimizeButton->width(), std::max(0, middle));
            mMinimizeButton->raise();
        }
    }
    // puts it at, kept inside the view, so its title can always be reached
    void moveInside(const QPoint& at)
    {
        const QRect inside = room();
        move(
            std::clamp(at.x(), 0, std::max(0, inside.width() - width())),
            std::clamp(at.y(), 0, std::max(0, inside.height() - height()))
        );
    }
    // the panel's own cursor, on its corners and its title
    void showCursor(const QPoint& at)
    {
        const Corner corner = cornerAt(at);
        setCursor(
            corner == TopLeft || corner == BottomRight       ? Qt::SizeFDiagCursor
                : corner == TopRight || corner == BottomLeft ? Qt::SizeBDiagCursor
                : corner == Left || corner == Right          ? Qt::SizeHorCursor
                : corner == Top || corner == Bottom          ? Qt::SizeVerCursor
                : onTitle(at)                                ? Qt::SizeAllCursor
                                                             : Qt::ArrowCursor
        );
    }

    // a corner's size in pixels; the bottom margin is as high
    static constexpr int Grip = 12;
    // the side margins, and the top edge, taken to size it
    static constexpr int Edge = 5;
    // a heading's button (see styleHeadingButton)
    static constexpr int HeadingButtonWidth = 20;
    static constexpr int HeadingButtonHeight = 14;
    // how far in from the right a heading's button is
    static constexpr int ButtonInset = Grip / 2;
    // the bands' corners, inside the panel's rounded border
    static constexpr qreal BandRadius = 3;
    // how far above the bar it is kept
    static constexpr int BarGap = 4;
    std::vector<QPointer<QWidget>> mBands;
    QPointer<QWidget> mBar;
    std::function<void()> mMoved;
    std::function<void()> mDropped;
    std::function<void(const QPoint& shift, bool start)> mResize;
    std::function<void(bool minimized)> mMinimize;
    std::optional<QPoint> mWanted;
    QLabel* mTitle = nullptr;
    QToolButton* mMinimizeButton = nullptr;
    QString mMinimizeTip;
    QString mRestoreTip;
    bool mMinimized = false;
    bool mDragging = false;
    bool mResizing = false;
    Corner mCorner = NoCorner;
    QPoint mFrom;
    QRect mStart;
};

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

// the program under the readouts is never shorter
constexpr int MinProgramHeight = 80;
// the program's height, the readouts' over it, and the box's width until the box is sized
constexpr int DefaultProgramHeight = 360;
constexpr int DefaultReadoutsHeight = 200;
constexpr int DefaultReadoutsWidth = 340;

// The bar's text as high as this share of its icons, beside which it stands: a theme's larger
// text leaves the icons as they are
constexpr qreal BarTextScale = 0.75;

// The colors the readout box and the program listing share, on a dark theme's panels and a light
// one's: the X, Y and Z axes in FreeCAD's axis colors, text, dim text, and amber for rapids and
// tools (a spindle past the machine's fastest too).
QColor readoutAxisColor(int axis)
{
    const Gui::ViewParams* params = Gui::ViewParams::instance();
    const unsigned long packed = axis == 0 ? params->getAxisXColor()
        : axis == 1                        ? params->getAxisYColor()
                                           : params->getAxisZColor();
    return readable(Base::Color(static_cast<uint32_t>(packed)).asValue<QColor>());
}
QColor readoutInk()
{
    return panelTheme().ink;
}
// the text color share of the way toward the panel's
QColor towardPanel(float share)
{
    const PanelTheme& theme = panelTheme();
    return QColor::fromRgbF(
        theme.ink.redF() + (theme.body.redF() - theme.ink.redF()) * share,
        theme.ink.greenF() + (theme.body.greenF() - theme.ink.greenF()) * share,
        theme.ink.blueF() + (theme.body.blueF() - theme.ink.blueF()) * share
    );
}
// dim text, and the program's line numbers, a little less dim
constexpr float DimShare = 0.45F;
constexpr float LineNumberShare = 0.25F;
QColor readoutDim()
{
    return towardPanel(DimShare);
}
QColor readoutAmber()
{
    return onPanel(QColor(255, 200, 87), QColor(176, 110, 0));
}
// pixels over and under the axes' column titles
constexpr int ColumnTitleGap = 3;
// the X, Y and Z rows this many times the digits' cap height apart
constexpr qreal AxisRowCaps = 1.5;

// a color of FreeCAD's code editors (Preferences, General, Editor), as the macro editor and the
// G-code inspector show code; fallback is FreeCAD's own until the user sets it
QColor editorColor(const char* name, const QColor& fallback)
{
    const auto editor = App::GetApplication().GetParameterGroupByPath(
        "User parameter:BaseApp/Preferences/Editor"
    );
    const unsigned long packed = editor->GetUnsigned(name, 0);
    if (packed == 0) {
        return fallback;
    }
    constexpr int Red = 24;
    constexpr int Green = 16;
    constexpr int Blue = 8;
    constexpr unsigned long Byte = 0xFF;
    return {
        (int)((packed >> Red) & Byte),
        (int)((packed >> Green) & Byte),
        (int)((packed >> Blue) & Byte)
    };
}

QTextCharFormat codeFormat(const QColor& color, bool bold = false, bool italic = false)
{
    QTextCharFormat format;
    format.setForeground(color);
    if (bold) {
        format.setFontWeight(QFont::Bold);
    }
    format.setFontItalic(italic);
    return format;
}

// The program listing's lines colored as FreeCAD's code editors color code (see editorColor): G, M
// and tool words in the keyword color, bold, other numbers in the number color; but each axis word
// in its axis's color, as the readout box has it (a rotary one as on the timeline), and F and S
// bold teal. Line numbers and comments are dim, the operations' names bold.
class GCodeHighlighter: public QSyntaxHighlighter
{
public:
    explicit GCodeHighlighter(QTextDocument* document)
        : QSyntaxHighlighter(document)
    {
        color();
    }
    // the rules in the colors as they are now
    void color()
    {
        auto rule = [](const char* pattern) {
            return QRegularExpression(QString::fromLatin1(pattern));
        };
        const QColor keyword = editorColor("Keyword", Qt::blue);
        words = {
            {rule("-?[0-9.]+"), codeFormat(editorColor("Number", Qt::blue))},
            {rule("\\b[GMTHD][0-9]+(\\.[0-9]+)?\\b"), codeFormat(keyword, true)},
            {rule("\\b[FS]-?[0-9.]+"),
             codeFormat(onPanel(QColor(86, 212, 221), QColor(0, 130, 140)), true)},
            {rule("\\bX-?[0-9.]+"), codeFormat(readoutAxisColor(0))},
            {rule("\\bY-?[0-9.]+"), codeFormat(readoutAxisColor(1))},
            {rule("\\bZ-?[0-9.]+"), codeFormat(readoutAxisColor(2))},
        };
        // over the words: line numbers, comments and the operations' names
        marks = {
            {rule("^N[0-9]+"), codeFormat(towardPanel(LineNumberShare))},
            {rule("\\([^)]*\\)"), codeFormat(readoutDim(), false, true)},
            {rule("^== .* ==$"), codeFormat(readoutInk(), true)},
        };
    }
    // the rotary axes' names in the machine's order, which gives their colors
    void setRotaryNames(const QStringList& names)
    {
        rotaryNames = names;
        rotary.clear();
        for (int k = 0; k < names.size(); k++) {
            rotary.emplace_back(
                QRegularExpression(
                    QStringLiteral("\\b%1-?[0-9.]+").arg(QRegularExpression::escape(names[k]))
                ),
                codeFormat(RotaryAxisColor(k))
            );
        }
        rehighlight();
    }
    // the program colored again, as the preferences or the theme have changed
    void recolor()
    {
        color();
        setRotaryNames(rotaryNames);
    }

protected:
    void highlightBlock(const QString& text) override
    {
        for (const auto* rules : {&words, &rotary, &marks}) {
            for (const auto& [pattern, format] : *rules) {
                QRegularExpressionMatchIterator it = pattern.globalMatch(text);
                while (it.hasNext()) {
                    const QRegularExpressionMatch match = it.next();
                    setFormat((int)match.capturedStart(), (int)match.capturedLength(), format);
                }
            }
        }
    }

private:
    using Rules = std::vector<std::pair<QRegularExpression, QTextCharFormat>>;
    Rules words;
    Rules rotary;
    Rules marks;
    QStringList rotaryNames;
};

// pixels above each rotary axis's row, setting the rotaries apart from X, Y and Z
constexpr int RotaryRowGap = 3;
// the feed bar's least level: a feed slower than its scale starts at still shows
constexpr float MinFeedLevel = 0.02F;

// A readout's level as a bar three quarters as high as its row's text: its track, and the share
// of it filled. The fill is at least a dot as wide as the bar is high, once there is any.
class ReadoutBar: public QWidget
{
public:
    ReadoutBar(QWidget* parent, const QFont& font)
        : QWidget(parent)
    {
        setFixedHeight((int)std::lround(QFontMetrics(font).height() * Share));
        setMinimumWidth(MinWidth);
        // as wide as its cell, never widening the box
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    }
    void setLevel(float level, const QColor& color)
    {
        level = std::clamp(level, 0.f, 1.f);
        if (level != mLevel || color != mColor) {
            mLevel = level;
            mColor = color;
            update();
        }
    }

protected:
    void paintEvent(QPaintEvent* /*event*/) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(panelInk(30));
        painter.drawRoundedRect(rect(), Radius, Radius);
        if (mLevel > 0) {
            painter.setBrush(mColor);
            painter.drawRoundedRect(
                QRectF(0, 0, std::max<qreal>(height(), width() * mLevel), height()),
                Radius,
                Radius
            );
        }
    }

private:
    // its height, as a share of its row's text height
    static constexpr qreal Share = 0.75;
    static constexpr int MinWidth = 60;
    // pixels the corners are rounded by: square, the corners softened
    static constexpr qreal Radius = 3;
    float mLevel = 0;
    QColor mColor;
};

QString readoutStyle(const QColor& color)
{
    return QStringLiteral("padding: 0px; color: %1").arg(color.name());
}

// The color of an icon's strokes against background: of its opaque pixels, the quarter that stand
// out from it the most, averaged (an icon's fill can be near the background)
QColor iconInk(const QIcon& icon, const QSize& size, const QColor& background, const QColor& fallback)
{
    const QImage image = icon.pixmap(size).toImage().convertToFormat(QImage::Format_ARGB32);
    constexpr int Opaque = 128;
    std::vector<std::pair<int, QRgb>> pixels;  // how far from the background, the pixel
    for (int y = 0; y < image.height(); y++) {
        for (int x = 0; x < image.width(); x++) {
            const QRgb pixel = image.pixel(x, y);
            if (qAlpha(pixel) > Opaque) {
                pixels.emplace_back(std::abs(qGray(pixel) - qGray(background.rgb())), pixel);
            }
        }
    }
    if (pixels.empty()) {
        return fallback;
    }
    std::ranges::sort(pixels, std::greater {});
    const size_t strokes = std::max<size_t>(1, pixels.size() / 4);
    int red = 0, green = 0, blue = 0;
    for (size_t k = 0; k < strokes; k++) {
        red += qRed(pixels[k].second);
        green += qGreen(pixels[k].second);
        blue += qBlue(pixels[k].second);
    }
    const int count = (int)strokes;
    return {red / count, green / count, blue / count};
}

// The panels' text size in pixels, as the theme gives a widget in them: by the application's
// font or a style sheet, in points or pixels
int panelTextPixels(QWidget* widget)
{
    widget->ensurePolished();
    return QFontInfo(widget->font()).pixelSize();
}

// a font scaled from the panels' text size, in pixels
QFont scaledFont(QFont font, int textPixels, qreal scale, bool bold = false)
{
    font.setPixelSize(std::max(1, (int)std::lround(textPixels * scale)));
    font.setBold(bold);
    return font;
}

// A theme's style sheet font wins over setFont, so a widget sized apart from the panels' text
// names its font in its own style sheet too, which wins over the theme's (see withKeptFont)
const char* const KeptFontProperty = "keptFont";

void keepFont(QWidget* widget, const QFont& font)
{
    widget->setFont(font);
    widget->setProperty(KeptFontProperty, font);
}

// the font kept for the widget as style sheet declarations; empty without one
QString keptFontStyle(const QWidget* widget)
{
    const QVariant kept = widget->property(KeptFontProperty);
    if (!kept.isValid()) {
        return {};
    }
    const QFont font = kept.value<QFont>();
    return QStringLiteral("font-family: \"%1\"; font-size: %2px; font-weight: %3")
        .arg(font.family())
        .arg(font.pixelSize())
        .arg(font.bold() ? QStringLiteral("bold") : QStringLiteral("normal"));
}

// a style with the font kept for the widget, if any
QString withKeptFont(const QWidget* widget, const QString& style)
{
    const QString fontStyle = keptFontStyle(widget);
    if (fontStyle.isEmpty() || style.isEmpty()) {
        return style + fontStyle;
    }
    return style + QStringLiteral("; ") + fontStyle;
}

// how strong the thin lines are: the readout box's faint, the bar's half seen
constexpr int RuleAlpha = 36;
constexpr int SeparatorAlpha = 90;

QString panelInkStyle(PanelInk ink)
{
    switch (ink) {
        case PanelInk::Dim:
            return readoutStyle(readoutDim());
        case PanelInk::Amber:
            return readoutStyle(readoutAmber());
        case PanelInk::Rule:
            return QStringLiteral("background: %1").arg(styleColor(panelTheme().ink, RuleAlpha));
        case PanelInk::Separator:
            return QStringLiteral("background: %1").arg(styleColor(panelTheme().ink, SeparatorAlpha));
        case PanelInk::Ink:
            break;
    }
    return readoutStyle(readoutInk());
}

void setPanelInk(QWidget* widget, PanelInk ink)
{
    widget->setProperty(PanelInkProperty, static_cast<int>(ink));
    const QString style = withKeptFont(widget, panelInkStyle(ink));
    if (widget->styleSheet() != style) {
        widget->setStyleSheet(style);
    }
}

// A label that cuts its text short to fit its width, at elide; it keeps the whole text, so it
// shows more as it is widened.
class ElidedLabel: public QLabel
{
public:
    ElidedLabel(QWidget* parent, Qt::TextElideMode elide)
        : QLabel(QStringLiteral("\u00A0"), parent)
        , mElide(elide)
    {
        // the box's width holds: it does not widen the box
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        // a name is shown as written, markup and all
        setTextFormat(Qt::PlainText);
    }
    void setWholeText(const QString& text)
    {
        if (text != mWhole) {
            mWhole = text;
            fit();
        }
    }

protected:
    void resizeEvent(QResizeEvent* event) override
    {
        QLabel::resizeEvent(event);
        fit();
    }

private:
    void fit()
    {
        const QString shown = fontMetrics().elidedText(mWhole, mElide, contentsRect().width());
        // a blank keeps the row
        const QString text = shown.isEmpty() ? QStringLiteral("\u00A0") : shown;
        if (text != this->text()) {
            setText(text);
        }
    }

    QString mWhole;
    Qt::TextElideMode mElide;
};

// The marks' color on a slider's groove: black on a light groove, white on a dark one. A theme's
// style sheet may draw the groove without telling the palette, so the slider is drawn, without
// the marks on it, over the bar's dark panel and the middle of its groove looked at; the median
// along it, so the handle does not count.
QColor inkOnGroove(QSlider* slider)
{
    const QColor light(255, 255, 255, 220);
    if (slider->width() < 10 || slider->height() < 3) {
        return light;
    }
    QImage image(slider->size(), QImage::Format_ARGB32);
    image.fill(panelTheme().body);
    // all of the groove as yet unplayed: the played part may be in the theme's highlight color
    const int value = slider->value();
    const QSignalBlocker blocker(slider);
    slider->setValue(slider->minimum());
    slider->render(&image, QPoint(), QRegion(), QWidget::DrawWindowBackground);
    slider->setValue(value);
    // (drawing may have resized the slider: the image's size holds)
    std::vector<int> lightness;
    const int y = image.height() / 2;
    for (int x = image.width() / 20; x < image.width() * 19 / 20; x += 2) {
        lightness.push_back(qGray(image.pixel(x, y)));
    }
    std::ranges::nth_element(lightness, lightness.begin() + lightness.size() / 2);
    return lightness[lightness.size() / 2] > 128 ? QColor(0, 0, 0, 200) : light;
}

// a readout box label in font and color, aligned so, blank for now
QLabel* readoutLabel(
    QWidget* parent,
    const QFont& font,
    const QColor& color,
    Qt::Alignment align = Qt::AlignLeft
)
{
    auto label = new QLabel(QStringLiteral("\u00A0"), parent);
    keepFont(label, font);
    label->setStyleSheet(withKeptFont(label, readoutStyle(color)));
    label->setAlignment(align | Qt::AlignVCenter);
    return label;
}
// the same in one of the panel's inks, restyled with the panels
QLabel* readoutLabel(QWidget* parent, const QFont& font, PanelInk ink, Qt::Alignment align = Qt::AlignLeft)
{
    QLabel* label = readoutLabel(parent, font, QColor(), align);
    setPanelInk(label, ink);
    return label;
}

}  // namespace

// The readout box's rows, as a machine's display: the operation, the axes with how far the move
// still goes, the feed and spindle with their levels, and the tool.
struct GuiDisplay::Readouts
{
    struct Axis
    {
        QLabel* name = nullptr;
        QLabel* value = nullptr;
        QLabel* unit = nullptr;
        QLabel* toGo = nullptr;
    };
    ElidedLabel* opName = nullptr;
    QLabel* opCount = nullptr;
    // X, Y, Z, then rows for the rotary axes, shown as the machine has them
    std::vector<Axis> axes;
    ReadoutBar* feedBar = nullptr;
    QLabel* feedValue = nullptr;
    ReadoutBar* spindleBar = nullptr;
    QLabel* spindleValue = nullptr;
    ElidedLabel* tool = nullptr;
    ElidedLabel* next = nullptr;
    // the feed (mm/s) and spindle speed (rpm) the bars fill at; 0 for none
    float feedScale = 0;
    float spindleScale = 0;
    int narrowest = 0;  // the box's narrowest width: the position's longest digits
    // The readouts' width and their height with the program's, as last sized, and as shown as a
    // resize starts; less is shown while the view is smaller. The program gets what the readouts
    // leave, so the box holds its height as they change.
    QSize wanted;
    QSize resizeFrom;
    // Narrow, the readouts are stacked; from sideBySide wide, the axes stand beside the feed,
    // spindle and tool, so the readouts take half the height.
    QBoxLayout* body = nullptr;
    QFrame* split = nullptr;      // between the axes and the rest
    QFrame* toolSplit = nullptr;  // between the rates and the tool, stacked only
    QGridLayout* rates = nullptr;
    struct Rate
    {
        QLabel* title = nullptr;
        ReadoutBar* bar = nullptr;
        QLabel* value = nullptr;
        // the bar and, right after it, the notice of a rate missing
        QWidget* gauge = nullptr;
        QLabel* notice = nullptr;
    };
    Rate rateRows[2];
    int sideBySide = 0;
    int side = -1;  // the arrangement shown: 1 side by side, 0 stacked, -1 none yet
};

GuiDisplay::GuiDisplay(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui_GuiDisplay)
{
    ui->setupUi(this);

    // the readouts, in a box at the upper left that drags by its title anywhere in the view
    const auto moved = [this] {
        maskToPanels(this);
    };
    ui->verticalLayout->removeWidget(ui->infoBox);
    const ParameterGrp::handle params = SimulatorParams();
    auto info = new FloatingPanel(tr("Readouts"), this, moved);
    info->addContents(ui->infoBox);
    info->setWanted(QPoint((int)params->GetInt("ReadoutsX", 8), (int)params->GetInt("ReadoutsY", 8)));
    info->setDropped([this, info, params] {
        params->SetInt("ReadoutsX", info->x());
        params->SetInt("ReadoutsY", info->y());
        // and its size as sized from its corners, not as a small view shows it
        params->SetInt("ProgramWidth", readouts->wanted.width());
        params->SetInt("ReadoutsBoxHeight", readouts->wanted.height());
    });
    infoPanel = info;
    // shown once the program is ready, as is the program listing
    info->hide();
    // size each readout for its longest text, so the box does not jump
    // the speed and the time sized to the bar's icons
    const QFont barText
        = scaledFont(ui->timeLabel->font(), ui->playButton->iconSize().height(), BarTextScale);
    for (QLabel* label : {ui->speedLabel, ui->timeLabel}) {
        keepFont(label, barText);
    }
    const QFontMetrics metrics(barText);
    const int padding = 16;
    ui->timeLabel->setMinimumWidth(
        metrics.horizontalAdvance(QStringLiteral("00:00:00 / 00:00:00")) + padding
    );
    ui->speedLabel->setMinimumWidth(metrics.horizontalAdvance(QStringLiteral("x1000")));
    // the frame rate only with DebugFps on
    ui->fpsLabel->hide();
    buildReadouts();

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
    for (QWidget* choice : {ui->viewChoice, ui->turnPartChoice, ui->engineChoice}) {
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
        // styled with the panels (see shadePanels)
        choice->setProperty("segmented", true);
    }
    // a thin line between the bar's groups of buttons, in place of each spacer
    for (QSpacerItem* spacer : {ui->transportSpacer, ui->viewSpacer, ui->machineSpacer}) {
        const int at = ui->horizontalLayout->indexOf(spacer);
        ui->horizontalLayout->removeItem(spacer);
        delete spacer;
        auto line = new QWidget(this);
        line->setFixedSize(1, 20);
        line->setAttribute(Qt::WA_StyledBackground);
        setPanelInk(line, PanelInk::Separator);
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

    // the slider and the buttons on a see-through panel, so they stand out on any view
    auto console = new QFrame(this);
    console->setObjectName(QStringLiteral("SimConsole"));
    console->setAttribute(Qt::WA_StyledBackground);
    auto consoleLayout = new QVBoxLayout(console);
    consoleLayout->setContentsMargins(6, 4, 6, 2);
    consoleLayout->setSpacing(0);
    consoleLayout->addLayout(row);
    ui->verticalLayout->removeItem(ui->horizontalLayout);
    ui->horizontalLayout->setParent(nullptr);
    consoleLayout->addLayout(ui->horizontalLayout);
    ui->verticalLayout->insertWidget(sliderRow, console);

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
    engineGroup = addChoice({ui->engineDexelButton, ui->engineCsgButton}, [this](int engine) {
        Q_EMIT dexelEnableChanged(engine == 0);
    });

    // how solid the readout box and the control bar are, kept with the simulator's settings; a
    // value typed counts once it is entered, and replaces the one shown (see eventFilter)
    ui->opacityField->setValue(panelOpacity());
    ui->opacityField->setKeyboardTracking(false);
    ui->opacityField->installEventFilter(this);
    connect(ui->opacityField, &QSpinBox::valueChanged, this, [this](int percent) {
        SimulatorParams()->SetInt("PanelOpacity", percent);
        shadePanels();
    });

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

    // a button not in the .ui file, put after the one given
    const auto addButton =
        [this](QWidget* after, const QString& text, const QString& tip, bool checkable) {
            auto button = new QToolButton(this);
            button->setText(text);
            button->setCheckable(checkable);
            button->setAutoRaise(true);
            button->setToolTip(tip);
            ui->horizontalLayout->insertWidget(ui->horizontalLayout->indexOf(after) + 1, button);
            return button;
        };

    // The program under the readouts, in their box, toggled by a button beside the stop at
    // button. (A trial: the program had a window of its own.)
    auto programBox = new QWidget(infoPanel);
    auto programLayout = new QVBoxLayout(programBox);
    programLayout->setContentsMargins(0, 4, 0, 0);
    programLayout->setSpacing(4);
    programLayout->addWidget(panelRule(programBox));
    programText = new QPlainTextEdit(programBox);
    programText->setReadOnly(true);
    // colored as the readout box is; the document owns it
    programColors = new GCodeHighlighter(programText->document());
    programText->setLineWrapMode(QPlainTextEdit::NoWrap);
    programText->setFont(
        scaledFont(QFontDatabase::systemFont(QFontDatabase::FixedFont), panelTextPixels(ui->opLabel), 1)
    );
    programText->setTextInteractionFlags(Qt::NoTextInteraction);
    // the lines show the hand that picks one
    programText->viewport()->setCursor(Qt::PointingHandCursor);
    programText->viewport()->installEventFilter(this);
    // as tall as it was left
    readouts->wanted.setHeight(
        (int)params->GetInt("ReadoutsBoxHeight", DefaultProgramHeight + DefaultReadoutsHeight)
    );
    programLayout->addWidget(programText);
    static_cast<FloatingPanel*>(infoPanel)->addContents(programBox);
    programBox->hide();
    programPanel = programBox;
    // The box's corners size it: both widths, and the program's height while it is shown. The
    // readouts never go narrower than their digits.
    static_cast<FloatingPanel*>(infoPanel)->setResize([this](const QPoint& shift, bool start) {
        Readouts& r = *readouts;
        // from the sizes shown as the corner was taken
        if (start) {
            r.resizeFrom = QSize(ui->infoBox->width(), readoutsAbove() + programText->height());
            return;
        }
        // an edge sizes one way only, the other kept as wanted
        if (shift.x() != 0) {
            r.wanted.setWidth(std::max(r.narrowest, r.resizeFrom.width() + shift.x()));
        }
        if (shift.y() != 0 && programPanel->isVisible()) {
            r.wanted.setHeight(
                std::max(readoutsAbove() + MinProgramHeight, r.resizeFrom.height() + shift.y())
            );
        }
        fitReadouts();
    });
    static_cast<FloatingPanel*>(infoPanel)->setMinimize(
        tr("Minimize the readouts"),
        tr("Restore the readouts"),
        [this, params](bool minimized) {
            ui->infoBox->setVisible(!minimized);
            showProgram(programWanted);
            params->SetBool("ReadoutsMinimized", minimized);
        }
    );
    fitReadouts();
    // step one program line, beside the step button
    auto lineButton = addButton(
        ui->singleStepButton,
        QString(),
        tr("Step one program line: play the rest of the current line's moves and pause where the "
           "next line starts"),
        false
    );
    // an icon as the ones beside it, which every theme and style draws the same way
    lineButton->setIcon(QIcon(QStringLiteral(":/gl_simulator/StepLine.svg")));
    lineButton->setIconSize(ui->singleStepButton->iconSize());
    connect(lineButton, &QToolButton::clicked, this, [this] { Q_EMIT stepLine(); });
    auto programButton = addButton(
        ui->stopAtButton,
        QStringLiteral("N"),
        tr("Show the program the simulator runs, the line playing now highlighted. Click a "
           "line to go there."),
        true
    );
    keepFont(
        programButton,
        scaledFont(programButton->font(), programButton->iconSize().height(), BarTextScale)
    );
    programButton->setObjectName(QStringLiteral("SimProgram"));
    connect(programButton, &QToolButton::toggled, this, [this, params](bool show) {
        showProgram(show);
        params->SetBool("ProgramShown", show);
    });
    // open as it was left
    programButton->setChecked(params->GetBool("ProgramShown", false));
    static_cast<FloatingPanel*>(infoPanel)->setMinimized(params->GetBool("ReadoutsMinimized", false));
    // the panel dark, as the readout box, with light text (see shadePanels)
    consolePanel = console;
    static_cast<FloatingPanel*>(infoPanel)->keepAbove(console);
    // the bar too waits for the simulation to be ready (see setReady)
    console->setVisible(ready);
    shadePanels();
    inkTimeline();
}

void GuiDisplay::showProgram(bool show)
{
    programWanted = show;
    programPanel->setVisible(show && !static_cast<FloatingPanel*>(infoPanel)->minimized());
    // the readout box grows or shrinks with it, kept inside the view
    fitReadouts();
    maskToPanels(this);
    // at the line playing now
    setProgramLine(programLine);
}

void GuiDisplay::fitReadouts()
{
    // Sized as last left, but never wider than the view or taller than the room above the bar,
    // so its corners can always be reached and the bar is never under it: the readouts give up
    // width down to their digits and the program height down to its shortest, and have them back
    // as the view grows.
    Readouts& r = *readouts;
    // What it holds is laid out now, not on the next pass of the event loop: else the box is
    // sized, and kept inside the view, by the heights before the change.
    const auto layOut = [](QWidget* part) {
        if (part != nullptr && part->layout() != nullptr) {
            part->layout()->activate();
        }
    };
    // the program gets the height the readouts, stacked or side by side, leave
    const auto size = [&](int wide, int height) {
        ui->infoBox->setFixedWidth(wide);
        arrangeReadouts(wide >= r.sideBySide);
        layOut(ui->infoBox);
        programText->setFixedSize(wide, std::max(MinProgramHeight, height - readoutsAbove()));
        layOut(programPanel);
        infoPanel->layout()->invalidate();
        infoPanel->layout()->activate();
        infoPanel->adjustSize();
    };
    size(r.wanted.width(), r.wanted.height());
    if (const int over = infoPanel->width() - width(); over > 0) {
        size(std::max(r.narrowest, r.wanted.width() - over), r.wanted.height());
    }
    // the bar where it is now, as it shows or hides
    layOut(this);
    const int room = static_cast<FloatingPanel*>(infoPanel)->room().height();
    if (const int over = infoPanel->height() - room; over > 0 && programPanel->isVisible()) {
        size(ui->infoBox->width(), r.wanted.height() - over);
    }
    static_cast<FloatingPanel*>(infoPanel)->fitInside();
}

void GuiDisplay::setReady(bool b)
{
    if (b == ready) {
        return;
    }
    ready = b;
    infoPanel->setVisible(ready);
    consolePanel->setVisible(ready);
    maskToPanels(this);
    showProgram(programWanted);
}

void GuiDisplay::setProgram(const QStringList& rows, const std::vector<int>& lines)
{
    programRowLines = lines;
    programLineRows.clear();
    for (size_t r = 0; r < lines.size(); r++) {
        if (lines[r] >= 0) {
            if ((int)programLineRows.size() <= lines[r]) {
                programLineRows.resize(lines[r] + 1, -1);
            }
            programLineRows[lines[r]] = (int)r;
        }
    }
    // a line left out of the listing shows as the row listed before it
    for (size_t l = 1; l < programLineRows.size(); l++) {
        if (programLineRows[l] < 0) {
            programLineRows[l] = programLineRows[l - 1];
        }
    }
    programText->setPlainText(rows.join(QLatin1Char('\n')));
    programLine = -1;
    markProgram();
}

void GuiDisplay::setProgramLine(int line)
{
    programLine = line;
    markProgram();
    const int row = line >= 0 && line < (int)programLineRows.size() ? programLineRows[line] : -1;
    if (row < 0 || !programPanel->isVisible()) {
        return;
    }
    QTextCursor cursor(programText->document()->findBlockByNumber(row));
    programText->setTextCursor(cursor);
    programText->centerCursor();
}

void GuiDisplay::markProgram()
{
    // the current line
    QList<QTextEdit::ExtraSelection> marks;
    auto mark = [&](int line, const QColor& color) {
        const int row = line >= 0 && line < (int)programLineRows.size() ? programLineRows[line] : -1;
        if (row < 0) {
            return;
        }
        QTextEdit::ExtraSelection selection;
        selection.cursor = QTextCursor(programText->document()->findBlockByNumber(row));
        selection.format.setBackground(color);
        selection.format.setProperty(QTextFormat::FullWidthSelection, true);
        marks.append(selection);
    };
    QColor playing = panelTheme().accent;
    playing.setAlpha(170);
    mark(programLine, playing);
    programText->setExtraSelections(marks);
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
    // the opacity selects all it shows as it takes the focus, so what is typed replaces it
    if (event->type() == QEvent::FocusIn && watched == ui->opacityField) {
        QTimer::singleShot(0, ui->opacityField, &QAbstractSpinBox::selectAll);
    }
    // a drop-down panel opens a little above the bar, which is at the bottom, its right edge
    // lined up with its button's
    if (event->type() == QEvent::Show) {
        if (auto menu = qobject_cast<QMenu*>(watched); menu && menu->parentWidget()) {
            const int gap = 8;
            const QWidget* button = menu->parentWidget();
            const int right = button->mapToGlobal(QPoint(button->width(), 0)).x();
            const int barTop = consolePanel->mapToGlobal(QPoint(0, 0)).y();
            const QRect screen = button->screen()->availableGeometry();
            menu->move(
                std::max(screen.left(), right - menu->width()),
                std::max(screen.top(), barTop - menu->height() - gap)
            );
        }
    }
    // A left click on a program line, pressed and let go on the same one. A press on the program
    // is no drag of the box it is in.
    if (programText != nullptr && watched == programText->viewport()
        && (event->type() == QEvent::MouseButtonPress || event->type() == QEvent::MouseButtonRelease)) {
        const auto mouse = static_cast<QMouseEvent*>(event);
        const QPoint at = mouse->position().toPoint();
        const QTextCursor cursor = programText->cursorForPosition(at);
        // under the last row the cursor is still in it
        const bool onRow = mouse->button() == Qt::LeftButton
            && at.y() <= programText->cursorRect(cursor).bottom();
        const int row = onRow ? cursor.blockNumber() : -1;
        if (event->type() == QEvent::MouseButtonPress) {
            programPressRow = row;
            return true;
        }
        if (row >= 0 && row == programPressRow && row < (int)programRowLines.size()) {
            int line = programRowLines[row];
            // an operation's name goes to its first line
            for (size_t r = row; line < 0 && r < programRowLines.size(); r++) {
                line = programRowLines[r];
            }
            if (line >= 0) {
                Q_EMIT programLineClicked(line);
            }
        }
        return true;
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
    fitReadouts();
    maskToPanels(this);
    // shown, or the slider sized as the theme draws it; once this resize is done
    QTimer::singleShot(0, this, [this] { inkTimeline(); });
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
        static_cast<GCodeHighlighter*>(programColors)->setRotaryNames(names);
        showAxisLegend();
    }
}

void GuiDisplay::showAxisLegend()
{
    const QStringList& names = axisNames->names();
    QString tip = tr("When the rotary axes turn:");
    for (int k = 0; k < names.size(); k++) {
        tip += QStringLiteral(" <b style='color:%1'>%2</b>").arg(RotaryAxisColor(k).name(), names[k]);
    }
    ui->stageSlider->setToolTip(names.isEmpty() ? QString() : tip);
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

// A rate of 0 where the move needs one: the notice after its bar shows, with why in its tooltip;
// an empty why clears it.
void showMissingRate(QLabel* notice, const QString& why)
{
    if (notice->toolTip() == why) {
        return;
    }
    notice->setToolTip(why);
    if (why.isEmpty()) {
        notice->clear();
    }
    else {
        notice->setPixmap(QIcon(QStringLiteral(":/icons/Warning.svg")).pixmap(notice->size()));
    }
}

// a readout's text; a blank keeps the row, so the box keeps its size
void setReadout(QLabel* label, const QString& text)
{
    setLabelText(label, text.isEmpty() ? QStringLiteral("\u00A0") : text);
}

void setLabelStyle(QLabel* label, const QString& style)
{
    const QString sheet = withKeptFont(label, style);
    if (label->styleSheet() != sheet) {
        label->setStyleSheet(sheet);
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

void GuiDisplay::recolorPanels()
{
    for (int k = 0; k < 3; k++) {
        setLabelStyle(readouts->axes[k].name, readoutStyle(readoutAxisColor(k)));
    }
    static_cast<GCodeHighlighter*>(programColors)->recolor();
    showAxisLegend();
    markProgram();
    opMarkers->update();
    axisNames->update();
}

void GuiDisplay::buildReadouts()
{
    readouts = std::make_unique<Readouts>();
    Readouts& r = *readouts;
    QWidget* box = ui->infoBox;
    auto layout = static_cast<QVBoxLayout*>(box->layout());
    // a machine display's digits: fixed width, the position large, all from the theme's text
    const int text = panelTextPixels(ui->opLabel);
    const QFont plain = ui->opLabel->font();
    const QFont fixed = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    auto sized = [text](const QFont& f, qreal scale, bool bold) {
        return scaledFont(f, text, scale, bold);
    };
    const QFont valueFont = sized(fixed, 1.8, false);
    const QFont letterFont = sized(fixed, 1.4, true);
    const QFont toGoFont = sized(fixed, 1.15, false);
    const QFont rotaryFont = sized(fixed, 1.35, false);
    const QFont rotaryLetterFont = sized(fixed, 1.35, true);
    const QFont rateFont = sized(fixed, 1.1, false);
    const QFont smallFont = sized(plain, 0.85, false);
    const QFont textFont = sized(plain, 0.95, false);
    const QString nine = QStringLiteral("-9999.999");

    // the operation's name, and which of how many it is
    layout->removeWidget(ui->opLabel);
    ui->opLabel->hide();
    // cut short to fit, the whole name shown again as the box widens
    r.opName = new ElidedLabel(box, Qt::ElideRight);
    r.opName->setFont(ui->opLabel->font());
    // its text, and the frame rate's, in line with the axes': no indent past the padding
    r.opName->setIndent(0);
    ui->fpsLabel->setIndent(0);
    r.opName->setToolTip(ui->opLabel->toolTip());
    r.opCount = readoutLabel(box, smallFont, PanelInk::Dim, Qt::AlignRight);
    auto header = new QHBoxLayout;
    header->setContentsMargins(0, 0, 6, 0);
    header->addWidget(r.opName, 1);
    header->addWidget(r.opCount);
    layout->insertLayout(layout->indexOf(ui->fpsLabel) + 1, header);


    // the axes: the letter, where it is, its unit, and how far the move still goes
    auto axesBox = new QWidget(box);
    axesBox->setToolTip(
        tr("Where the tool tip is, in the program's coordinates, and the rotary axes' positions")
    );
    auto axes = new QGridLayout(axesBox);
    // narrow, giving the feed, spindle and tool beside them the room
    axes->setContentsMargins(6, 2, 2, 2);
    axes->setHorizontalSpacing(4);
    axes->setVerticalSpacing(0);
    axes->setColumnStretch(1, 1);
    // the columns' titles: the axis, where it is, how far the move still goes
    auto axisTitle = readoutLabel(axesBox, smallFont, PanelInk::Dim);
    axisTitle->setText(tr("AXIS"));
    // over the letters and into the values' column, not widening the letters'
    axes->addWidget(axisTitle, 0, 0, 1, 2);
    auto positionTitle = readoutLabel(axesBox, smallFont, PanelInk::Dim, Qt::AlignRight);
    positionTitle->setText(tr("POSITION"));
    positionTitle->setToolTip(tr("Where the tool tip is, in the program's coordinates"));
    axes->addWidget(positionTitle, 0, 1);
    auto toGoTitle = readoutLabel(axesBox, smallFont, PanelInk::Dim, Qt::AlignRight);
    toGoTitle->setText(tr("TO GO"));
    toGoTitle->setToolTip(tr("How far the current move still goes on each axis"));
    axes->addWidget(toGoTitle, 0, 3);
    // a little apart from the work offset over them and the axes under them
    for (QLabel* title : {axisTitle, positionTitle, toGoTitle}) {
        title->setContentsMargins(0, ColumnTitleGap, 0, ColumnTitleGap);
    }
    // the X, Y and Z rows close together: the digits have no descenders
    const int axisRow = (int)std::lround(QFontMetrics(valueFont).capHeight() * AxisRowCaps);
    const int toGoWidth = QFontMetrics(toGoFont).horizontalAdvance(nine);
    const int unitWidth = QFontMetrics(smallFont).horizontalAdvance(QStringLiteral("mm"));
    // three linear axes and as many rotary ones as a machine may have, the rotary hidden until
    // the machine has them
    for (int k = 0; k < 3 + 4; k++) {
        const bool linear = k < 3;
        Readouts::Axis axis;
        axis.name = readoutLabel(
            axesBox,
            linear ? letterFont : rotaryLetterFont,
            linear ? readoutAxisColor(k) : readoutInk()
        );
        axis.name->setText(linear ? QString(QLatin1Char("XYZ"[k])) : QString());
        axis.value
            = readoutLabel(axesBox, linear ? valueFont : rotaryFont, PanelInk::Ink, Qt::AlignRight);
        // from the font it is given: until polished, its own font may still be the theme's
        const QFont& valueShown = linear ? valueFont : rotaryFont;
        axis.value->setMinimumWidth(QFontMetrics(valueShown).horizontalAdvance(nine));
        axis.unit = readoutLabel(axesBox, smallFont, PanelInk::Dim);
        axis.unit->setMinimumWidth(unitWidth);
        axis.toGo = readoutLabel(axesBox, toGoFont, PanelInk::Dim, Qt::AlignRight);
        axis.toGo->setMinimumWidth(toGoWidth);
        axis.toGo->setToolTip(toGoTitle->toolTip());
        if (linear) {
            axis.name->setFixedHeight(axisRow);
            axis.value->setFixedHeight(axisRow);
        }
        int column = 0;
        for (QLabel* label : {axis.name, axis.value, axis.unit, axis.toGo}) {
            axes->addWidget(label, 1 + k, column++);
            label->setVisible(linear);
            if (!linear) {
                label->setContentsMargins(0, RotaryRowGap, 0, 0);
            }
        }
        r.axes.push_back(axis);
    }
    // the work offset, the titles and the axes together at the top, beside a taller feed, spindle
    // and tool
    axes->setRowStretch(axes->rowCount(), 1);
    // the axes, a line, then the feed, spindle and tool: stacked or side by side
    r.body = new QBoxLayout(QBoxLayout::TopToBottom);
    r.body->setSpacing(4);
    layout->addLayout(r.body);
    r.body->addWidget(axesBox);
    r.split = panelRule(box);
    r.body->addWidget(r.split);
    auto rest = new QWidget(box);
    auto restLayout = new QVBoxLayout(rest);
    restLayout->setContentsMargins(0, 0, 0, 0);
    restLayout->setSpacing(4);
    r.body->addWidget(rest, 1);

    // the feed and the spindle, each with its level
    auto ratesBox = new QWidget(rest);
    auto rates = new QGridLayout(ratesBox);
    r.rates = rates;
    rates->setContentsMargins(6, 0, 6, 0);
    rates->setHorizontalSpacing(8);
    rates->setVerticalSpacing(4);
    rates->setColumnStretch(1, 1);
    const int rateWidth = QFontMetrics(rateFont).horizontalAdvance(QStringLiteral("25400.0 mm/min"));
    auto rateRow =
        [&](int row, const QString& letter, const QString& tip, ReadoutBar*& bar, QLabel*& value) {
            auto title = readoutLabel(ratesBox, sized(fixed, 1.1, true), PanelInk::Dim);
            title->setText(letter);
            auto gauge = new QWidget(ratesBox);
            gauge->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
            auto gaugeLayout = new QHBoxLayout(gauge);
            gaugeLayout->setContentsMargins(0, 0, 0, 0);
            gaugeLayout->setSpacing(4);
            bar = new ReadoutBar(gauge, rateFont);
            gaugeLayout->addWidget(bar, 1, Qt::AlignVCenter);
            // always its size, empty but for a missing rate: the bar and the value stay put
            auto notice = new QLabel(gauge);
            // without the panel's label padding, which leaves the icon a sliver
            notice->setStyleSheet(QStringLiteral("padding: 0px"));
            const int noticeSize = QFontMetrics(rateFont).ascent();
            notice->setFixedSize(noticeSize, noticeSize);
            gaugeLayout->addWidget(notice);
            value = readoutLabel(ratesBox, rateFont, PanelInk::Ink, Qt::AlignRight);
            value->setMinimumWidth(rateWidth);
            for (QWidget* widget : std::initializer_list<QWidget*> {title, bar, value}) {
                widget->setToolTip(tip);
            }
            r.rateRows[row] = {title, bar, value, gauge, notice};
        };
    rateRow(0, QStringLiteral("F"), tr("Feed rate of the current move"), r.feedBar, r.feedValue);
    rateRow(1, QStringLiteral("S"), tr("Spindle speed"), r.spindleBar, r.spindleValue);
    restLayout->addWidget(ratesBox);
    // side by side the tool is at the bottom
    restLayout->addStretch(1);
    r.toolSplit = panelRule(box);
    restLayout->addWidget(r.toolSplit);

    // the tool and the tool the next change takes
    auto toolBox = new QWidget(rest);
    auto tools = new QGridLayout(toolBox);
    tools->setContentsMargins(6, 0, 6, 4);
    tools->setHorizontalSpacing(10);
    tools->setVerticalSpacing(2);
    tools->setColumnStretch(1, 1);
    auto toolRow = [&](int row, const QString& title, const QString& tip, PanelInk ink) {
        auto name = readoutLabel(toolBox, smallFont, PanelInk::Dim);
        name->setText(title);
        // long names cut short in the middle, shown whole again as the box widens
        auto value = new ElidedLabel(toolBox, Qt::ElideMiddle);
        keepFont(value, textFont);
        setPanelInk(value, ink);
        name->setToolTip(tip);
        value->setToolTip(tip);
        tools->addWidget(name, row, 0);
        tools->addWidget(value, row, 1);
        return value;
    };
    r.tool = toolRow(0, tr("Tool"), tr("Tool in the spindle"), PanelInk::Ink);
    r.next = toolRow(1, tr("Next"), tr("The tool the next tool change takes"), PanelInk::Amber);
    restLayout->addWidget(toolBox);

    // As wide as the position's longest digits, or the program under it, whatever the names,
    // so the box never changes width but as it is sized. Side by side from as wide as that
    // arrangement needs.
    arrangeReadouts(true);
    layout->activate();
    r.sideBySide = box->sizeHint().width();
    arrangeReadouts(false);
    layout->activate();
    r.narrowest = box->sizeHint().width();
    // as wide as it was left
    const auto width = SimulatorParams()->GetInt("ProgramWidth", DefaultReadoutsWidth);
    r.wanted.setWidth(std::max(r.narrowest, (int)width));
}

void GuiDisplay::arrangeReadouts(bool sideBySide)
{
    Readouts& r = *readouts;
    if (r.side == (sideBySide ? 1 : 0)) {
        return;
    }
    r.side = sideBySide ? 1 : 0;
    r.body->setDirection(sideBySide ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    // the line between them: across when stacked, down side by side
    if (sideBySide) {
        r.split->setMinimumSize(1, 0);
        r.split->setMaximumSize(1, QWIDGETSIZE_MAX);
    }
    else {
        r.split->setMinimumSize(0, 1);
        r.split->setMaximumSize(QWIDGETSIZE_MAX, 1);
    }
    r.toolSplit->setVisible(!sideBySide);
    // each rate's bar beside its value when stacked, under it side by side
    for (int k = 0; k < 2; k++) {
        const Readouts::Rate& rate = r.rateRows[k];
        for (QWidget* widget : std::initializer_list<QWidget*> {rate.title, rate.gauge, rate.value}) {
            r.rates->removeWidget(widget);
        }
        if (sideBySide) {
            r.rates->addWidget(rate.title, 2 * k, 0);
            r.rates->addWidget(rate.value, 2 * k, 1);
            r.rates->addWidget(rate.gauge, 2 * k + 1, 1, Qt::AlignVCenter);
        }
        else {
            r.rates->addWidget(rate.title, k, 0);
            r.rates->addWidget(rate.gauge, k, 1, Qt::AlignVCenter);
            r.rates->addWidget(rate.value, k, 2);
        }
    }
}

void GuiDisplay::setRates(float feed, float rpm)
{
    readouts->feedScale = feed;
    readouts->spindleScale = rpm;
}

void GuiDisplay::showIndexAngles(const QStringList& axisNames, const std::vector<float>& angles)
{
    // in place of the feed during an index turn, the turning axes in their colors; the rotary
    // rows show where they are
    Readouts& r = *readouts;
    QStringList turning;
    for (size_t k = 0; k < angles.size() && (int)k < axisNames.size(); k++) {
        turning << QStringLiteral("<span style='color:%1'>%2</span>")
                       .arg(RotaryAxisColor((int)k).name(), axisNames[(int)k]);
    }
    setLabelText(r.feedValue, tr("index %1").arg(turning.join(QLatin1Char(' '))));
    setPanelInk(r.feedValue, PanelInk::Ink);
    showMissingRate(r.rateRows[0].notice, QString());
    r.feedBar->setLevel(0, readoutInk());
}

void GuiDisplay::setOperation(const QString& name, int index, int count)
{
    readouts->opName->setWholeText(name);
    setReadout(
        readouts->opCount,
        index >= 0 && count > 1 ? tr("op %1 of %2").arg(index + 1).arg(count) : QString()
    );
}

void GuiDisplay::setTool(int number, const QString& name, float diameter, int next)
{
    Readouts& r = *readouts;
    QString text;
    if (number >= 0) {
        const QString shown = name.isEmpty() ? QString::fromStdString(simLength(diameter)) : name;
        text = QStringLiteral("T%1 \u00B7 %2").arg(number).arg(shown);
    }
    r.tool->setWholeText(text);
    r.next->setWholeText(next > 0 ? QStringLiteral("T%1").arg(next) : QString());
}

void GuiDisplay::setPosition(
    const std::vector<float>& xyz,
    const QStringList& axisNames,
    const std::vector<float>& angles,
    const std::vector<float>& toGo,
    const std::vector<float>& anglesToGo
)
{
    Readouts& r = *readouts;
    // in the post's length unit, to a thousandth of a mm or a ten-thousandth of an inch
    double factor = 1;
    std::string unit;
    simLengthUnit(factor, unit);
    const int decimals = simLengthDecimals(factor);
    // how far the move still goes: dim when it is done on that axis
    auto showToGo = [](QLabel* label, double value, int places) {
        const bool moving = std::fabs(value) >= 0.5 * std::pow(10.0, -places);
        setLabelText(label, QString::number(moving ? value : 0.0, 'f', places));
        setPanelInk(label, moving ? PanelInk::Ink : PanelInk::Dim);
    };
    const QString blank = QStringLiteral("\u00A0");
    for (int k = 0; k < 3; k++) {
        const Readouts::Axis& axis = r.axes[k];
        if (xyz.size() != 3) {
            setLabelText(axis.value, blank);
            setLabelText(axis.toGo, blank);
            continue;
        }
        setLabelText(axis.value, QString::number(xyz[k] / factor, 'f', decimals));
        setLabelText(axis.unit, QString::fromStdString(unit));
        showToGo(axis.toGo, k < (int)toGo.size() ? toGo[k] / factor : 0.0, decimals);
    }
    // the rotary axes by name, A before B before C, each in its color on the timeline
    std::vector<int> rotary;
    for (int k = 0; k < (int)angles.size() && k < (int)axisNames.size(); k++) {
        rotary.push_back(k);
    }
    std::ranges::sort(rotary, {}, [&axisNames](int k) { return axisNames[k]; });
    for (size_t row = 3; row < r.axes.size(); row++) {
        const Readouts::Axis& axis = r.axes[row];
        const bool shown = row - 3 < rotary.size();
        if (axis.name->isHidden() == shown) {
            for (QLabel* label : {axis.name, axis.value, axis.unit, axis.toGo}) {
                label->setVisible(shown);
            }
            // the box grows or shrinks by the row
            fitReadouts();
        }
        if (!shown) {
            continue;
        }
        const int k = rotary[row - 3];
        setLabelText(axis.name, axisNames[k]);
        setLabelStyle(axis.name, readoutStyle(RotaryAxisColor(k)));
        setLabelText(axis.value, QString::number(angles[k], 'f', 3));
        setLabelText(axis.unit, QStringLiteral("\u00B0"));
        showToGo(axis.toGo, k < (int)anglesToGo.size() ? anglesToGo[k] : 0.0, 3);
    }
}

void GuiDisplay::setSpindle(float rpm, bool needed)
{
    Readouts& r = *readouts;
    // past the machine's fastest: full, in amber
    const bool over = r.spindleScale > 0 && rpm > r.spindleScale * 1.0001f;
    const QColor color = over ? readoutAmber() : readoutInk();
    setPanelInk(r.spindleValue, over ? PanelInk::Amber : PanelInk::Ink);
    showMissingRate(
        r.rateRows[1].notice,
        rpm <= 0 && needed
            ? tr("The spindle is stopped while the tool cuts. A probe or a laser, whose tool "
                 "controller's spindle direction is None, is not flagged.")
            : QString()
    );
    if (rpm <= 0) {
        setReadout(r.spindleValue, needed ? tr("0 rpm") : QString());
        r.spindleBar->setLevel(0, readoutInk());
        return;
    }
    setLabelText(r.spindleValue, tr("%1 rpm").arg(rpm, 0, 'f', 0));
    r.spindleBar->setLevel(r.spindleScale > 0 ? rpm / r.spindleScale : 0.f, color);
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
// dexel playback speeds, as multiples of real time at the programmed feeds
static const std::vector<float> dexelSpeeds = {0.5f, 1, 2, 5, 10, 15, 25, 50, 100, 250, 500, 1000};

void GuiDisplay::onSlowerFasterButtonClicked()
{
    const std::vector<float>& list = dexel ? dexelSpeeds : speeds;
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

void GuiDisplay::inkTimeline()
{
    opMarkers->setInk(inkOnGroove(ui->stageSlider));
}

void GuiDisplay::changeEvent(QEvent* event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::StyleChange || event->type() == QEvent::PaletteChange) {
        // the timeline's ink sampled from the groove in its new style
        QTimer::singleShot(0, this, [this] {
            shadePanels();
            recolorPanels();
            inkTimeline();
        });
    }
}

void GuiDisplay::shadePanels()
{
    refreshPanelTheme();
    const PanelTheme& theme = panelTheme();
    const int shade = panelShade();
    static_cast<FloatingPanel*>(infoPanel)->setShade(shade);
    QString buttonFonts;
    for (QToolButton* button : consolePanel->findChildren<QToolButton*>()) {
        const QString font = keptFontStyle(button);
        if (!font.isEmpty()) {
            buttonFonts += QStringLiteral("#SimConsole > QToolButton#%1 { %2; }")
                               .arg(button->objectName(), font);
        }
    }
    const QString sheet
        = QStringLiteral(
              "#SimConsole { background: %1; border: 1px solid %2; "
              "border-radius: 4px; }"
              // the text buttons' letters in the icons' color beside them, not those
              // in the menus it opens
              "#SimConsole > QToolButton { color: %3; }"
              // and their fonts, in the bar's sheet as the other buttons' look comes from it
              "%4"
        )
              .arg(
                  styleColor(theme.body, shade),
                  styleColor(theme.ink, 60),
                  iconInk(ui->playButton->icon(), ui->playButton->iconSize(), theme.body, theme.ink)
                      .name(),
                  buttonFonts
              );
    if (consolePanel->styleSheet() != sheet) {
        consolePanel->setStyleSheet(sheet);
    }
    // the speed and the time, on the panel
    const QString text = QStringLiteral("color: %1; background: transparent").arg(theme.ink.name());
    setLabelStyle(ui->speedLabel, text);
    setLabelStyle(ui->timeLabel, text + QStringLiteral("; padding-left: 12px"));
    // the labels and lines drawn in the panel's inks
    for (QWidget* widget : findChildren<QWidget*>()) {
        const QVariant ink = widget->property(PanelInkProperty);
        if (ink.isValid()) {
            setPanelInk(widget, static_cast<PanelInk>(ink.toInt()));
        }
    }
    for (QWidget* choice : findChildren<QWidget*>()) {
        if (choice->property("segmented").toBool()) {
            const QString style = segmentedStyle(choice->objectName());
            if (choice->styleSheet() != style) {
                choice->setStyleSheet(style);
            }
        }
    }
    // the playhead square, in the accent color, ringed in the text's, to stand out on any panel;
    // the played part of the groove in the accent too
    const QString slider
        = QStringLiteral(
              "QSlider::groove:horizontal { height: 4px; background: %1; border-radius: 2px; }"
              "QSlider::sub-page:horizontal { background: %2; border-radius: 2px; }"
              "QSlider::handle:horizontal { width: 10px; margin: -5px 0px; border-radius: 3px; "
              "background: %2; border: 1px solid %3; }"
        )
              .arg(styleColor(theme.ink, 60), theme.accent.name(), styleColor(theme.ink, 230));
    if (ui->stageSlider->styleSheet() != slider) {
        ui->stageSlider->setStyleSheet(slider);
    }
}

void GuiDisplay::setFeed(float feed, bool rapid, bool needed)
{
    Readouts& r = *readouts;
    showMissingRate(
        r.rateRows[0].notice,
        !rapid && feed <= 0 && needed
            ? tr("No feed rate on a cutting move: the machine may not move, or may stop with an "
                 "alarm.")
            : QString()
    );
    // a rapid in amber, its bar full
    if (rapid) {
        setLabelText(r.feedValue, tr("rapid"));
        setPanelInk(r.feedValue, PanelInk::Amber);
        r.feedBar->setLevel(1, readoutAmber());
        return;
    }
    setPanelInk(r.feedValue, PanelInk::Ink);
    // feed is in mm/s; shown in the post's unit, to one decimal
    double factor = 1;
    std::string unit;
    simFeedUnit(feed, factor, unit);
    if (feed <= 0) {
        setReadout(
            r.feedValue,
            needed ? QStringLiteral("0 %1").arg(QString::fromStdString(unit)) : QString()
        );
        r.feedBar->setLevel(0, readoutInk());
        return;
    }
    setLabelText(
        r.feedValue,
        QStringLiteral("%1 %2").arg(feed / factor, 0, 'f', 1).arg(QString::fromStdString(unit))
    );
    // On a log scale from 10 mm/min to the fastest, so a slow cutting feed still shows against
    // the rapids.
    const float slowest = 10.f / (float)SecondsPerMinute;
    const float level = r.feedScale > slowest
        ? std::log10(feed / slowest) / std::log10(r.feedScale / slowest)
        : 0.f;
    r.feedBar->setLevel(std::max(level, MinFeedLevel), readoutInk());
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

void GuiDisplay::setDexelEnabled(bool b)
{
    dexel = b;
    setChoice(engineGroup, b ? 0 : 1);
}

void GuiDisplay::setFps(float fps, bool shown)
{
    if (ui->fpsLabel->isHidden() == shown) {
        ui->fpsLabel->setVisible(shown);
        fitReadouts();
    }
    setReadout(
        ui->fpsLabel,
        tr("%1 fps").arg(fps > 0 ? QString::number(fps, 'f', 0) : QStringLiteral("-"))
    );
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

int GuiDisplay::readoutsAbove()
{
    return ui->infoBox->isVisibleTo(infoPanel) ? ui->infoBox->sizeHint().height() : 0;
}
}  // namespace CAMSimulator
