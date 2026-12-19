// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QApplication>
#include <QEvent>
#include <QOffscreenSurface>
#include <QOpenGLContext>
#include <QScreen>
#include <QTimer>
#include <QWidget>
#include <QWindow>

namespace Gui
{

// A display can disappear and return during closed-lid wake (#26144).
// Cocoa may keep presenting a stale drawable even after normal context updates.
class MacDisplayRecovery
{
public:
    void observe(QWidget& window)
    {
        timer.setSingleShot(true);
        timer.setInterval(1000);
        QObject::connect(qApp, &QGuiApplication::screenRemoved, &timer, [this] { screenRemoved(); });
        QObject::connect(qApp, &QGuiApplication::screenAdded, &timer, [this] {
            if (pending) {
                timer.start();
            }
        });
        QObject::connect(&timer, &QTimer::timeout, &window, [&window] { window.update(); });
    }

    void screenRemoved()
    {
        pending = true;
        timer.start();
    }

    // After Qt composites the widgets the current context can belong to the
    // top-level window. Never switch surfaces on the viewport's own context.
    bool afterEvent(QWidget& window, QEvent::Type type)
    {
        if (!pending || timer.isActive() || !window.isVisible()) {
            return false;
        }
        if (type == QEvent::Show) {
            // A hidden widget ignores update(). Request a frame once shown.
            timer.start();
            return false;
        }
        if (type != QEvent::UpdateRequest) {
            return false;
        }
        auto* context = QOpenGLContext::currentContext();
        auto* surface = window.windowHandle();
        if (!context || !surface || context->surface() != surface) {
            return false;
        }

        // QCocoaGLContext clears the drawable for an offscreen surface.
        // Switching back reattaches the same NSView without replacing the window.
        QOffscreenSurface offscreen(surface->screen());
        offscreen.setFormat(context->format());
        offscreen.create();
        if (!offscreen.isValid() || !context->makeCurrent(&offscreen)) {
            return false;
        }
        if (!context->makeCurrent(surface)) {
            context->doneCurrent();
            return false;
        }
        pending = false;
        window.update();
        return true;
    }

private:
    QTimer timer;
    bool pending = false;
};

}  // namespace Gui
