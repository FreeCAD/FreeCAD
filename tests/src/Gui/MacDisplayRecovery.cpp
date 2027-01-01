// SPDX-License-Identifier: LGPL-2.1-or-later

#include <QMainWindow>
#include <QOpenGLWidget>
#include <QPointer>
#include <QtTest/QtTest>

#include <Gui/MacDisplayRecovery.h>

namespace
{
class RecoveryWindow: public QMainWindow
{
public:
    RecoveryWindow()
    {
        recovery.observe(*this);
    }

    Gui::MacDisplayRecovery recovery;
    int repairs = 0;
    QPointer<QOpenGLContext> compositor;

protected:
    bool event(QEvent* event) override
    {
        const bool handled = QMainWindow::event(event);
        if (recovery.afterEvent(*this, event->type())) {
            compositor = QOpenGLContext::currentContext();
            ++repairs;
        }
        return handled;
    }
};
}  // namespace

class TestMacDisplayRecovery: public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void ignoresUnrelatedSurfaces()
    {
        RecoveryWindow window;
        window.show();
        window.recovery.screenRemoved();
        window.recovery.screenRemoved();
        QTest::qWait(1200);
        QCOMPARE(window.repairs, 0);
        QVERIFY(!window.recovery.afterEvent(window, QEvent::UpdateRequest));
    }

    void rebindsOnce_data()
    {
        QTest::addColumn<bool>("hidden");
        QTest::newRow("visible") << false;
        QTest::newRow("hidden until after timeout") << true;
    }

    void rebindsOnce()
    {
        if (QGuiApplication::platformName() != QStringLiteral("cocoa")) {
            QSKIP("Requires a native Cocoa OpenGL window");
        }
        RecoveryWindow window;
        auto* viewport = new QOpenGLWidget(&window);
        window.setCentralWidget(viewport);
        window.show();
        QTRY_VERIFY(viewport->isValid());
        QPointer<QWindow> original = window.windowHandle();
        QPointer<QOpenGLContext> viewportContext = viewport->context();
        const auto geometry = window.geometry();
        QFETCH(bool, hidden);
        if (hidden) {
            window.hide();
        }
        window.recovery.screenRemoved();
        window.recovery.screenRemoved();
        if (hidden) {
            QTest::qWait(1200);
            QCOMPARE(window.repairs, 0);
            window.show();
        }
        QTRY_COMPARE(window.repairs, 1);
        QVERIFY(original && window.windowHandle() == original);
        QVERIFY(viewportContext && viewport->context() == viewportContext);
        QVERIFY(window.compositor && window.compositor != viewportContext);
        QCOMPARE(window.geometry(), geometry);
        QSignalSpy frames(viewport, &QOpenGLWidget::frameSwapped);
        viewport->update();
        QTRY_VERIFY(!frames.isEmpty());
        QCOMPARE(window.repairs, 1);
    }
};

QTEST_MAIN(TestMacDisplayRecovery)
#include "MacDisplayRecovery.moc"
