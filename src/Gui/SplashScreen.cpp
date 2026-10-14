/***************************************************************************
 *   Copyright (c) 2004 Werner Mayer <wmayer[at]users.sourceforge.net>     *
 *                                                                         *
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This library is free software; you can redistribute it and/or         *
 *   modify it under the terms of the GNU Library General Public           *
 *   License as published by the Free Software Foundation; either          *
 *   version 2 of the License, or (at your option) any later version.      *
 *                                                                         *
 *   This library  is distributed in the hope that it will be useful,      *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with this library; see the file COPYING.LIB. If not,    *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,         *
 *   Suite 330, Boston, MA  02111-1307, USA                                *
 *                                                                         *
 ***************************************************************************/

#include <format>
#include <string_view>
#include <utility>
#include <QApplication>
#include <QClipboard>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QGuiApplication>
#include <QLibrary>
#include <QPainter>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QStyle>
#include <QThread>
#include <QTimer>
#include <QWindow>
#ifdef Q_OS_MACOS
# include <objc/message.h>
# include <objc/runtime.h>
#endif

#include <App/Application.h>
#include <App/Metadata.h>
#include <Base/Console.h>
#include <Base/Tools.h>

#include "BitmapFactory.h"
#include "MainWindow.h"
#include "SplashScreen.h"
#include "Tools.h"

using namespace Gui;

namespace Gui
{

/** Displays all messages at startup inside the splash screen.
 * \author Werner Mayer
 */
class SplashObserver: public Base::ILogger
{
public:
    SplashObserver(const SplashObserver&) = delete;
    SplashObserver(SplashObserver&&) = delete;
    SplashObserver& operator=(const SplashObserver&) = delete;
    SplashObserver& operator=(SplashObserver&&) = delete;

    explicit SplashObserver(SplashScreen* splasher)
        : splash(splasher)
    {
        Base::Console().attachObserver(this);
    }
    ~SplashObserver() override
    {
        Base::Console().detachObserver(this);
    }
    const char* name() override
    {
        return "SplashObserver";
    }
    void sendLog(
        const std::string& notifiername,
        const std::string& msg,
        Base::LogStyle level,
        Base::IntendedRecipient recipient,
        Base::ContentType content
    ) override
    {
        Q_UNUSED(notifiername)
        Q_UNUSED(recipient)
        Q_UNUSED(content)

#ifdef FC_DEBUG
        Q_UNUSED(level)
        Log(msg);
#else
        if (level == Base::LogStyle::Log) {
            Log(msg);
        }
#endif
    }
    void Log(const std::string& text)
    {
        // ignore 'Init:' and 'Mod:' prefixes
        static const QRegularExpression rxPrefix(QLatin1String("^\\s*(Init:|Mod:)\\s*"));
        // ignore activation of commands
        static const QRegularExpression rxCommand(
            QLatin1String(R"(^\s*(\+App::|Create|CmdC:|CmdG:|Act:)\s*)")
        );

        QString msg(QString::fromStdString(text));
        auto match = rxPrefix.match(msg);
        if (match.hasMatch()) {
            msg = msg.mid(match.capturedLength());
        }
        else {
            match = rxCommand.match(msg);
            if (match.hasMatch() && match.capturedStart() == 0) {
                return;
            }
        }

        msg.remove(QLatin1Char('\n'));
        QMetaObject::invokeMethod(splash, [splash = splash, msg]() { splash->pushMessage(msg); });
    }

private:
    SplashScreen* splash;
};

/**
 * Displays a warning about this being a developer build. Designed for display in the Splashscreen.
 * \param painter The painter to draw the warning into
 * \param startPosition The painter-space coordinates to start the warning box at.
 * \param maxSize The maximum extents for the box that is drawn. If the text exceeds this size it
 * will be scaled down to fit.
 * \note The text string is translatable, so its length is somewhat unpredictable. It is always
 * displayed as two lines, regardless of the length of the text (e.g. no wrapping is done). Only the
 * width is considered, the height simply follows from the font size.
 */
static void renderDevBuildWarning(
    QPainter& painter,
    const QPoint startPosition,
    const QSize maxSize,
    QColor color
)
{
    // Create a background box that fades out the artwork for better legibility
    QColor fader(Qt::white);
    constexpr float halfDensity(0.65F);
    fader.setAlphaF(halfDensity);
    QBrush fillBrush(fader, Qt::BrushStyle::SolidPattern);
    painter.setBrush(fillBrush);

    // Construct the lines of text and figure out how much space they need
    const auto devWarningLine1 = QObject::tr("WARNING: This is a development version.");
    const auto devWarningLine2 = QObject::tr("Do not use it in a production environment.");
    const QString devWarning = QStringLiteral("%1\n%2").arg(devWarningLine1, devWarningLine2);
    QFontMetrics fontMetrics(painter.font());  // Try to use the existing font
    int padding = QtTools::horizontalAdvance(fontMetrics, QLatin1String("M"));  // Arbitrary
    int line1Width = QtTools::horizontalAdvance(fontMetrics, devWarningLine1);
    int line2Width = QtTools::horizontalAdvance(fontMetrics, devWarningLine2);
    int boxWidth = std::max(line1Width, line2Width) + 2 * padding;
    int lineHeight = fontMetrics.lineSpacing();
    if (boxWidth > maxSize.width()) {
        // Especially if the text was translated, there is a chance that using the existing font
        // will exceed the width of the Splashscreen graphic. Resize down so that it fits, no matter
        // how long the text strings are.
        float reductionFactor = static_cast<float>(maxSize.width()) / static_cast<float>(boxWidth);
        QFont newFont = painter.font();
        if (newFont.pixelSize() > 0) {
            const int newFontSize = static_cast<int>(newFont.pixelSize() * reductionFactor);
            newFont.setPixelSize(std::max(1, newFontSize));
        }
        else {
            newFont.setPointSizeF(newFont.pointSizeF() * reductionFactor);
        }
        padding = static_cast<int>(padding * reductionFactor);
        painter.setFont(newFont);
        lineHeight = painter.fontMetrics().lineSpacing();
        boxWidth = maxSize.width();
    }
    constexpr float lineExpansionFactor(2.3F);
    int boxHeight = static_cast<int>(lineHeight * lineExpansionFactor);

    // Draw the background rectangle and center the text within it
    painter.setPen(color);
    const QRect box(startPosition, QSize(boxWidth, boxHeight));
    painter.drawRect(box);
    painter.drawText(box, Qt::AlignCenter, devWarning);
}

QPixmap SplashScreen::defaultSplashImage()
{
    constexpr QSizeF splashSize(480.0, 220.0);
    return BitmapFactory().pixmapFromSvg(":/icons/freecadsplash.svg", splashSize);
}

static QFont defaultSplashFont(const QFont& fallback)
{
    const auto fontFamily = QStringLiteral("URW Gothic");
    QFont font(fallback);
    if (QFontDatabase::hasFamily(fontFamily)) {
        font.setFamily(fontFamily);
        font.setStyleName(QStringLiteral("Demi"));
    }
    return font;
}

/// Sends the painted frame to the compositor. Qt leaves that to the event loop on Wayland and
/// macOS, the other platforms do it while painting. Returns false if only the event loop can do it.
static bool flushDisplay()
{
#if defined(Q_OS_MACOS)
    // [CATransaction flush]: the frame was handed to the layer, which is otherwise presented
    // when the run loop turns. Sent through the runtime to keep this file plain C++.
    using Send = void (*)(Class, SEL);
    reinterpret_cast<Send>(objc_msgSend)(  // NOLINT
        objc_getClass("CATransaction"),
        sel_registerName("flush")
    );
#endif
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0) && QT_CONFIG(wayland)
    if (auto* app = qGuiApp->nativeInterface<QNativeInterface::QWaylandApplication>()) {
        // the platform plugin has already loaded the library, so there is no need to link to it
        using Flush = int (*)(wl_display*);
        static const Flush flush = reinterpret_cast<Flush>(  // NOLINT
            QLibrary::resolve(QStringLiteral("wayland-client"), 0, "wl_display_flush")
        );
        if (!flush) {
            return false;
        }
        flush(app->display());
    }
#elif QT_VERSION < QT_VERSION_CHECK(6, 5, 0)
    if (QGuiApplication::platformName().startsWith(QLatin1String("wayland"))) {
        return false;
    }
#endif
    return true;
}

}  // namespace Gui

// ------------------------------------------------------------------------------

/**
 * Constructs a splash screen that will display the pixmap.
 */
SplashScreen::SplashScreen(const QPixmap& pixmap, Qt::WindowFlags f)
    : QSplashScreen(pixmap, f | Qt::NoDropShadowWindowHint)
    , messageAreaPercent(25)
    , textColor(Qt::black)
{
    const std::map<std::string, std::string>& cfg = App::Application::Config();
    auto tc = cfg.find("SplashTextColor");
    if (tc != cfg.end()) {
        QColor col(QString::fromStdString(tc->second));
        if (col.isValid()) {
            textColor = col;
        }
    }

    auto al = cfg.find("SplashAlignment");
    const std::string position = al != cfg.end() ? al->second : std::string();
    if (position.starts_with("Top")) {
        alignment = Qt::AlignTop;
    }
    else if (position.starts_with("VCenter")) {
        alignment = Qt::AlignVCenter;
    }
    else {
        alignment = Qt::AlignBottom;
    }
    if (position.ends_with("HCenter")) {
        alignment |= Qt::AlignHCenter;
    }
    else if (position.ends_with("Right")) {
        alignment |= Qt::AlignRight;
    }
    else {
        alignment |= Qt::AlignLeft;
    }

    // Height of the message area in percent of the splash height
    auto mh = cfg.find("SplashMessageAreaPercent");
    if (mh != cfg.end()) {
        bool ok {};
        const int value = QString::fromStdString(mh->second).toInt(&ok);
        if (ok && value > 0 && value <= 100) {
            messageAreaPercent = value;
        }
    }

    setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

    // write the messages to splasher
    messages = new SplashObserver(this);
}

void SplashScreen::updateLayout()
{
    const int xMargin = width() / 50;
    const int yMargin = height() / 50;
    const QRect area = rect().adjusted(xMargin, yMargin, -xMargin, -yMargin);
    const int spacing = fontMetrics().lineSpacing();
    lineCount = std::max(1, area.height() * messageAreaPercent / 100 / spacing);
    const QSize size(area.width(), lineCount * spacing);
    textRect = QStyle::alignedRect(Qt::LeftToRight, alignment, size, area);
}

/** Destruction. */
SplashScreen::~SplashScreen()
{
    delete messages;
}

void SplashScreen::finish(QWidget* w)
{
    delete std::exchange(messages, nullptr);
    QWindow* window = w ? w->windowHandle() : nullptr;
    if (!window || window->isExposed()) {
        close();
    }
    else {
        window->installEventFilter(this);
        constexpr int TimeOut = 1000;
        QTimer::singleShot(TimeOut, this, &SplashScreen::close);
    }
}

bool SplashScreen::eventFilter(QObject* o, QEvent* e)
{
    if (e->type() == QEvent::Expose && static_cast<QWindow*>(o)->isExposed()) {
        o->removeEventFilter(this);
        QTimer::singleShot(0, this, &SplashScreen::close);
    }
    return QSplashScreen::eventFilter(o, e);
}

bool SplashScreen::event(QEvent* e)
{
    switch (e->type()) {
        case QEvent::Show:
            // Bypass QSplashScreen::event for Show events specifically
            return QWidget::event(e);  // NOLINT(bugprone-parent-virtual-call)
        case QEvent::FontChange:
            updateLayout();
            break;
        case QEvent::WindowActivate:
            QT_WARNING_PUSH
            QT_WARNING_DISABLE_DEPRECATED
            QApplication::setActiveWindow(nullptr);
            QT_WARNING_POP
            break;
        case QEvent::WindowBlocked:
            hide();
            break;
        case QEvent::WindowUnblocked:
            if (messages) {
                show();
            }
            break;
        default:
            break;
    }
    return QSplashScreen::event(e);
}

void SplashScreen::show()
{
    QSplashScreen::show();

    // Our repaint will call processEvents later on, no need to waste time here
    if (messages && messages->bErr) {
        return;
    }

    // Show events are bypassed and splash window is already created by the above show()
    // call. Now process pending events from underlying OS which actually brings splash
    // into existence (such as X' MapNotify/Expose events or Wayland's xdg_surface
    // configuration acknowledgement)
    constexpr int TimeOut = 250;
    constexpr int TimeSlice = 20;
    QElapsedTimer timer;
    timer.start();
    while (timer.elapsed() < TimeOut) {
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents, TimeSlice);
        QCoreApplication::sendPostedEvents();
        if (windowHandle()->isExposed()) {
            break;
        }
        QThread::msleep(TimeSlice);
    }
}

/**
 * Draws the contents of the splash screen using painter.
 */
void SplashScreen::drawContents(QPainter* painter)
{
    const Base::StateLocker guard(painting);
    painter->setPen(textColor);
    painter->drawText(textRect, alignment, lines.join(QLatin1Char('\n')));
}

void SplashScreen::setShowMessages(bool on)
{
    if (messages) {
        messages->bErr = on;
        messages->bMsg = on;
        messages->bLog = on;
        messages->bWrn = on;
        messages->bCritical = on;
    }
}

void SplashScreen::pushMessage(const QString& msg)
{
    lines.append(fontMetrics().elidedText(msg, Qt::ElideMiddle, textRect.width()));
    while (lines.size() > lineCount) {
        lines.removeFirst();
    }

    if (qtIsLogging) {
        return;
    }

    if (!painting) {
        QWidget::repaint(textRect);
        const QWindow* window = windowHandle();
        const bool exposed = window && window->isExposed();
        const bool flushed = exposed && flushDisplay();
        constexpr int EventInterval = 100;
        const bool timeIsUp = !eventTimer.isValid() || eventTimer.hasExpired(EventInterval);
        const bool eventsDue = exposed ? !flushed || timeIsUp
                                       : isVisible() && (!getMainWindow() || timeIsUp);
        if (eventsDue && !processingEvents) {
            const Base::StateLocker guard(processingEvents);
            QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
            eventTimer.start();
        }
    }
    else {
        update(textRect);
    }
}

QPixmap SplashScreen::splashImage()
{
    constexpr std::string_view developmentSuffix = "dev";
    // search in the UserAppData dir as very first
    QPixmap splash_image;
    bool usingDefaultSplash = false;
    QFileInfo fi(QStringLiteral("images:splash_image.png"));
    if (fi.isFile() && fi.exists()) {
        splash_image.load(fi.filePath(), "PNG");
    }

    // if no image was found try the config
    std::string splash_path = App::Application::Config()["SplashScreen"];
    if (splash_image.isNull()) {
        QString path = QString::fromStdString(splash_path);
        if (QDir(path).isRelative()) {
            QString home = QString::fromStdString(App::Application::getHomePath());
            path = QFileInfo(QDir(home), path).absoluteFilePath();
        }

        splash_image.load(path);
    }

    // now try the icon paths
    if (splash_image.isNull()) {
        if (splash_path == "freecadsplash") {
            splash_image = defaultSplashImage();
            usingDefaultSplash = !splash_image.isNull();
        }
        else {
            splash_image = Gui::BitmapFactory().pixmap(splash_path.c_str());
        }
    }

    // include application name and version number
    std::map<std::string, std::string>::const_iterator tc = App::Application::Config().find(
        "SplashInfoColor"
    );
    std::map<std::string, std::string>::const_iterator wc = App::Application::Config().find(
        "SplashWarningColor"
    );
    if (tc != App::Application::Config().end() && wc != App::Application::Config().end()) {
        QString title = qApp->applicationName();
        const std::string major = App::Application::Config()["BuildVersionMajor"];
        const std::string minor = App::Application::Config()["BuildVersionMinor"];
        const std::string point = App::Application::Config()["BuildVersionPoint"];
        const std::string suffix = App::Application::Config()["BuildVersionSuffix"];
        std::string version = std::format("{}.{}.{}{}", major, minor, point, suffix);
        QString position, fontFamily;

        std::map<std::string, std::string>::const_iterator te = App::Application::Config().find(
            "SplashInfoExeName"
        );
        std::map<std::string, std::string>::const_iterator tv = App::Application::Config().find(
            "SplashInfoVersion"
        );
        std::map<std::string, std::string>::const_iterator tp = App::Application::Config().find(
            "SplashInfoPosition"
        );
        std::map<std::string, std::string>::const_iterator tf = App::Application::Config().find(
            "SplashInfoFont"
        );
        if (te != App::Application::Config().end()) {
            title = QString::fromStdString(te->second);
        }
        if (tv != App::Application::Config().end()) {
            version = tv->second;
        }
        if (tp != App::Application::Config().end()) {
            position = QString::fromStdString(tp->second);
        }
        if (tf != App::Application::Config().end()) {
            fontFamily = QString::fromStdString(tf->second);
        }
        const QString versionText = QString::fromStdString(version);

        QPainter painter;
        painter.begin(&splash_image);
        bool customFontApplied = false;
        if (!fontFamily.isEmpty()) {
            QFont font = painter.font();
            if (font.fromString(fontFamily)) {
                painter.setFont(font);
                customFontApplied = true;
            }
        }

        QColor color(QString::fromStdString(tc->second));
        QColor warningColor(QString::fromStdString(wc->second));
        if (usingDefaultSplash && title == QStringLiteral("FreeCAD") && color.isValid()) {
            QFont numberFont = painter.font();
            if (!customFontApplied) {
                numberFont = defaultSplashFont(numberFont);
            }
            numberFont.setPixelSize(20);
            painter.setPen(color);

            const QFontMetricsF numberMetrics(numberFont);
            const QRectF numberBounds = numberMetrics.boundingRect(versionText);
            // Match the version line to the wordmark geometry in freecadsplash.svg.
            constexpr qreal versionRight = 418;
            constexpr qreal versionBaseline = 158;
            const qreal numberPosition = versionRight - numberBounds.right();
            painter.setFont(numberFont);
            painter.drawText(QPointF(numberPosition, versionBaseline), versionText);

            if (suffix == developmentSuffix && warningColor.isValid()) {
                numberFont.setPixelSize(10);
                numberFont.setHintingPreference(QFont::PreferVerticalHinting);
                painter.setFont(numberFont);
                const QFontMetrics warningMetrics(numberFont);
                const int lineHeight = warningMetrics.lineSpacing();
                constexpr int padding = 12;
                const qreal pixelRatio = splash_image.devicePixelRatio();
                const int width = qRound(splash_image.width() / pixelRatio);
                const int height = qRound(splash_image.height() / pixelRatio);
                const int boxHeight = static_cast<int>(lineHeight * 2.3F);
                const QPoint startPosition(padding, height - boxHeight - padding);
                const QSize maxSize(width - 2 * padding, boxHeight);
                renderDevBuildWarning(painter, startPosition, maxSize, warningColor);
            }

            painter.end();
            return splash_image;
        }

        QFont fontExe = painter.font();
        fontExe.setPointSizeF(20.0);
        QFontMetrics metricExe(fontExe);
        int l = QtTools::horizontalAdvance(metricExe, title);
        if (title == QLatin1String("FreeCAD")) {
            l = 0.0;  // "FreeCAD" text is already part of the splashscreen, version goes below it
        }
        int w = splash_image.width();
        int h = splash_image.height();

        QFont fontVer = painter.font();
        fontVer.setPointSizeF(11.0);
        QFontMetrics metricVer(fontVer);
        int v = QtTools::horizontalAdvance(metricVer, versionText);

        int x = -1, y = -1;
        QRegularExpression rx(QLatin1String("(\\d+).(\\d+)"));
        auto match = rx.match(position);
        if (match.hasMatch()) {
            x = match.captured(1).toInt();
            y = match.captured(2).toInt();
        }
        else {
            x = w - (l + v + 10);
            y = h - 20;
        }

        if (color.isValid()) {
            painter.setPen(color);
            painter.setFont(fontExe);
            if (title != QLatin1String("FreeCAD")) {
                // FreeCAD's Splashscreen already contains the EXE name, no need to draw it
                painter.drawText(x, y, title);
            }
            painter.setFont(fontVer);
            painter.drawText(x + (l + 235), y - 7, versionText);
            if (suffix == developmentSuffix && warningColor.isValid()) {
                fontVer.setPointSizeF(14.0);
                fontVer.setHintingPreference(QFont::PreferVerticalHinting);
                painter.setFont(fontVer);
                const QFontMetrics warningMetrics(fontVer);
                const int lineHeight = warningMetrics.lineSpacing();
                const int padding {45};  // Distance from the edge of the graphic's bounding box
                QPoint startPosition(padding, y + lineHeight * 2);
                QSize maxSize(w / splash_image.devicePixelRatio() - 2 * padding, lineHeight * 3);
                renderDevBuildWarning(painter, startPosition, maxSize, warningColor);
            }
            painter.end();
        }
    }

    return splash_image;
}
