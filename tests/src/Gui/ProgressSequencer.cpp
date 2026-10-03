#include <QCoreApplication>
#include <QScopeGuard>
#include <QTest>

#include <chrono>
#include <semaphore>
#include <thread>

#include <Gui/ProgressBar.h>

class TestSequencerBar: public Gui::SequencerBar
{
public:
    using Base::SequencerBase::start;
    using Base::SequencerBase::stop;
    using Gui::SequencerBar::setProgress;
};

class ProgressSequencerTest: public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void progressDoesNotDeadlock()
    {
        QWidget owner;
        TestSequencerBar sequencer;
        auto* bar = sequencer.getProgressBar(&owner);
        sequencer.start("Progress regression", 100);
        const auto stop = qScopeGuard([&sequencer]() { sequencer.stop(); });

        std::binary_semaphore resource(0);
        bool ran = false;
        QObject queuedWork;
        QMetaObject::invokeMethod(
            &queuedWork,
            [&]() {
                resource.acquire();
                ran = true;
            },
            Qt::QueuedConnection
        );

        // The queued work needs a resource that the current operation still holds.
        // Wait out the progress throttle without delivering the queued work.
        std::this_thread::sleep_for(std::chrono::milliseconds(101));
        sequencer.setProgress(1);
        resource.release();

        QCOMPARE(bar->value(), 1);
        QVERIFY(!ran);
        QCoreApplication::sendPostedEvents(&queuedWork);
        QVERIFY(ran);
    }
};

QTEST_MAIN(ProgressSequencerTest)

#include "ProgressSequencer.moc"
