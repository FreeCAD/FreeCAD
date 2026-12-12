/***************************************************************************
 *   Copyright (c) 2009 Werner Mayer <wmayer@users.sourceforge.net>        *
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


#include <atomic>
#include <mutex>
#include <utility>

#include <QApplication>
#include <QElapsedTimer>
#include <QMessageBox>
#include <QPushButton>
#include <QThread>
#include <QTime>


#include <Base/Tools.h>

#include "ProgressDialog.h"
#include "MainWindow.h"


using namespace Gui;

namespace Gui
{
struct SequencerDialogPrivate
{
    enum class PendingAction
    {
        None,
        ProcessEvents,
        ConfirmAbort
    };

    ProgressDialog* dlg;
    QElapsedTimer measureTime;
    QElapsedTimer progressTime;
    QString text;
    std::mutex mutex;
    std::atomic<bool> guiThread {true};
    bool canabort {false};
    PendingAction pendingAction {PendingAction::None};
    int pendingStep {0};
};

namespace
{
void safeDialogProcessEvents()
{
    static bool inProcessEvents = false;
    if (inProcessEvents) {
        return;
    }
    Base::StateLocker lock(inProcessEvents);
    qApp->processEvents();
}
}  // namespace
}  // namespace Gui

SequencerDialog* SequencerDialog::_pclSingleton = nullptr;

SequencerDialog* SequencerDialog::instance()
{
    // not initialized?
    if (!_pclSingleton) {
        _pclSingleton = new SequencerDialog();
    }
    return _pclSingleton;
}

SequencerDialog::SequencerDialog()
{
    d = new SequencerDialogPrivate;
    d->dlg = new ProgressDialog(this, getMainWindow());
    d->dlg->reset();  // stops the timer to force showing the dialog
    d->dlg->hide();
}

SequencerDialog::~SequencerDialog()
{
    delete d;
}

void SequencerDialog::pause()
{}

void SequencerDialog::resume()
{}

void SequencerDialog::startStep()
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread
    {
        std::lock_guard<std::mutex> lock(d->mutex);
        d->progressTime.start();
        d->measureTime.start();
    }
    if (thr != currentThread) {
        d->guiThread.store(false, std::memory_order_relaxed);
        QMetaObject::invokeMethod(
            d->dlg,
            "setRangeEx",
            Qt::QueuedConnection,
            Q_ARG(int, 0),
            Q_ARG(int, (int)nTotalSteps)
        );
        d->dlg->setModal(false);
        QMetaObject::invokeMethod(d->dlg, "setValueEx", Qt::QueuedConnection, Q_ARG(int, 0));
        QMetaObject::invokeMethod(d->dlg, "aboutToShow", Qt::QueuedConnection);
    }
    else {
        d->guiThread.store(true, std::memory_order_relaxed);
        d->pendingAction = SequencerDialogPrivate::PendingAction::None;
        d->dlg->setRangeEx(0, (int)nTotalSteps);
        d->dlg->setModal(true);
        d->dlg->setValueEx(0);
        d->dlg->aboutToShow();
    }
}

void SequencerDialog::nextStep(bool canAbort)
{
    d->canabort = canAbort;
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread
    if (thr != currentThread) {
        if (wasCanceled() && canAbort) {
            abort();
        }
        else {
            setValue((int)nProgress + 1);
        }
    }
    else {
        if (wasCanceled() && canAbort) {
            d->pendingAction = SequencerDialogPrivate::PendingAction::ConfirmAbort;
            d->pendingStep = (int)nProgress + 1;
        }
        else {
            setValue((int)nProgress + 1);
        }
    }
}

void SequencerDialog::setProgress(size_t step)
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread
    if (thr != currentThread) {
        QMetaObject::invokeMethod(d->dlg, "show", Qt::QueuedConnection);
    }
    else {
        d->dlg->show();
    }

    setValue((int)step);
}

void SequencerDialog::nestedProgress()
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread
    bool shouldUpdate = false;
    {
        std::lock_guard<std::mutex> lock(d->mutex);
        if (d->progressTime.elapsed() > 100) {
            d->progressTime.restart();
            shouldUpdate = true;
        }
    }
    if (!shouldUpdate) {
        return;
    }

    if (thr != currentThread) {
        if (nTotalSteps == 0) {
            QMetaObject::invokeMethod(
                d->dlg,
                "setValueEx",
                Qt::/*Blocking*/ QueuedConnection,
                Q_ARG(int, d->dlg->value() + 1)
            );
        }
    }
    else {
        if (nTotalSteps == 0) {
            d->dlg->setValueEx(d->dlg->value() + 1);
        }
        if (d->pendingAction == SequencerDialogPrivate::PendingAction::None) {
            d->pendingAction = SequencerDialogPrivate::PendingAction::ProcessEvents;
        }
    }
}

bool SequencerDialog::hasPendingActions() const
{
    return d->dlg && d->dlg->thread() == QThread::currentThread()
        && d->pendingAction != SequencerDialogPrivate::PendingAction::None;
}

void SequencerDialog::dispatchPendingActions()
{
    if (!d->dlg || d->dlg->thread() != QThread::currentThread()) {
        return;
    }

    auto action = std::exchange(d->pendingAction, SequencerDialogPrivate::PendingAction::None);
    int step = d->pendingStep;

    if (action == SequencerDialogPrivate::PendingAction::ConfirmAbort) {
        // restore cursor
        pause();
        bool ok = d->dlg->canAbort();
        // continue and show up wait cursor if needed
        resume();

        // force to abort the operation
        if (ok) {
            abort();
        }
        else {
            rejectCancel();
            setValue(step);
            if (d->pendingAction == SequencerDialogPrivate::PendingAction::ProcessEvents) {
                d->pendingAction = SequencerDialogPrivate::PendingAction::None;
                safeDialogProcessEvents();
            }
        }
    }
    else if (action == SequencerDialogPrivate::PendingAction::ProcessEvents) {
        safeDialogProcessEvents();
    }
}

void SequencerDialog::setValue(int step)
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread
    // if number of total steps is unknown then increment only by one
    if (nTotalSteps == 0) {
        bool shouldUpdate = false;
        {
            std::lock_guard<std::mutex> lock(d->mutex);
            // allow an update every 500 milliseconds only
            if (d->progressTime.elapsed() > 500) {
                d->progressTime.restart();
                shouldUpdate = true;
            }
        }
        if (shouldUpdate) {
            if (thr != currentThread) {
                QMetaObject::invokeMethod(
                    d->dlg,
                    "setValueEx",
                    Qt::/*Blocking*/ QueuedConnection,
                    Q_ARG(int, d->dlg->value() + 1)
                );
            }
            else {
                d->dlg->setValueEx(d->dlg->value() + 1);
                if (d->pendingAction == SequencerDialogPrivate::PendingAction::None) {
                    d->pendingAction = SequencerDialogPrivate::PendingAction::ProcessEvents;
                }
            }
        }
    }
    else {
        if (thr != currentThread) {
            QMetaObject::invokeMethod(
                d->dlg,
                "setValueEx",
                Qt::/*Blocking*/ QueuedConnection,
                Q_ARG(int, step)
            );
            if (d->dlg->isVisible()) {
                showRemainingTime();
            }
        }
        else {
            d->dlg->setValueEx(step);
            if (d->dlg->isVisible()) {
                showRemainingTime();
            }
            if (d->pendingAction == SequencerDialogPrivate::PendingAction::None) {
                d->pendingAction = SequencerDialogPrivate::PendingAction::ProcessEvents;
            }
        }
    }
}

void SequencerDialog::showRemainingTime()
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread

    int elapsed = 0;
    QString txt;
    {
        std::lock_guard<std::mutex> lock(d->mutex);
        elapsed = d->measureTime.elapsed();
        txt = d->text;
    }
    int progress = d->dlg->value();
    int totalSteps = d->dlg->maximum() - d->dlg->minimum();
    // More than 5 percent complete or more than 5 secs have elapsed.
    if (progress * 20 > totalSteps || elapsed > 5000) {
        int rest = (int)((double)totalSteps / progress * elapsed) - elapsed;

        // more than 1 secs have elapsed and at least 100 ms are remaining
        if (elapsed > 1000 && rest > 100) {
            QTime time(0, 0, 0);
            time = time.addSecs(rest / 1000);
            QString remain = Gui::ProgressDialog::tr("Remaining: %1").arg(time.toString());
            QString status = QStringLiteral("%1\t[%2]").arg(txt, remain);

            if (thr != currentThread) {
                QMetaObject::invokeMethod(
                    d->dlg,
                    "setLabelText",
                    Qt::/*Blocking*/ QueuedConnection,
                    Q_ARG(QString, status)
                );
            }
            else {
                d->dlg->setLabelText(status);
            }
        }
    }
}

void SequencerDialog::resetData()
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread
    if (thr != currentThread) {
        QMetaObject::invokeMethod(d->dlg, "resetEx", Qt::QueuedConnection);
        QMetaObject::invokeMethod(d->dlg, "hide", Qt::QueuedConnection);
        QMetaObject::invokeMethod(
            d->dlg,
            "setLabelText",
            Qt::/*Blocking*/ QueuedConnection,
            Q_ARG(QString, QString())
        );
    }
    else {
        d->pendingAction = SequencerDialogPrivate::PendingAction::None;
        d->dlg->resetEx();
        // Note: Under Qt 4.1.4 this forces to run QWindowsStyle::eventFilter() twice
        // handling the same event thus a warning is printed. Possibly, this is a bug
        // in Qt. The message is QEventDispatcherUNIX::unregisterTimer: invalid argument.
        d->dlg->hide();
        d->dlg->setLabelText(QString());
    }

    SequencerBase::resetData();
}

bool SequencerDialog::canAbort() const
{
    return d->canabort;
}

void SequencerDialog::abort()
{
    // resets
    resetData();
    Base::AbortException exc("User aborted");
    throw exc;
}

void SequencerDialog::setText(const char* pszTxt)
{
    QThread* currentThread = QThread::currentThread();
    QThread* thr = d->dlg->thread();  // this is the main thread

    // set label text of the dialog
    QString text = pszTxt ? QString::fromUtf8(pszTxt) : QLatin1String("");
    {
        std::lock_guard<std::mutex> lock(d->mutex);
        d->text = text;
    }
    if (thr != currentThread) {
        QMetaObject::invokeMethod(
            d->dlg,
            "setLabelText",
            Qt::/*Blocking*/ QueuedConnection,
            Q_ARG(QString, text)
        );
    }
    else {
        d->dlg->setLabelText(text);
    }
}

bool SequencerDialog::isBlocking() const
{
    return d->guiThread.load(std::memory_order_relaxed);
}

// -------------------------------------------------------

/* TRANSLATOR Gui::ProgressDialog */

ProgressDialog::ProgressDialog(SequencerDialog* s, QWidget* parent)
    : QProgressDialog(parent, Qt::FramelessWindowHint)
    , sequencer(s)
{
#ifdef QT_WINEXTRAS_LIB
    m_taskbarButton = nullptr;
    m_taskbarButton = nullptr;
#endif
    connect(this, &QProgressDialog::canceled, this, &ProgressDialog::onCancel);
}

ProgressDialog::~ProgressDialog() = default;

void ProgressDialog::onCancel()
{
    sequencer->tryToCancel();
}

bool ProgressDialog::canAbort() const
{
    auto ret = QMessageBox::question(
        getMainWindow(),
        tr("Aborting"),
        tr("Abort the operation?"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );

    return (ret == QMessageBox::Yes) ? true : false;
}

void ProgressDialog::showEvent(QShowEvent* ev)
{
    QPushButton* btn = findChild<QPushButton*>();
    if (btn) {
        btn->setEnabled(sequencer->canAbort());
    }
    QProgressDialog::showEvent(ev);
}

void ProgressDialog::hideEvent(QHideEvent* ev)
{
    QProgressDialog::hideEvent(ev);
}

void ProgressDialog::resetEx()
{
    QProgressDialog::reset();
#ifdef QT_WINEXTRAS_LIB
    setupTaskBarProgress();
    m_taskbarProgress->reset();
#endif
}

void ProgressDialog::setRangeEx(int minimum, int maximum)
{
    QProgressDialog::setRange(minimum, maximum);
#ifdef QT_WINEXTRAS_LIB
    setupTaskBarProgress();
    m_taskbarProgress->setRange(minimum, maximum);
#endif
}

void ProgressDialog::setValueEx(int value)
{
    QProgressDialog::setValue(value);
#ifdef QT_WINEXTRAS_LIB
    setupTaskBarProgress();
    m_taskbarProgress->setValue(value);
#endif
}

void ProgressDialog::aboutToShow()
{
#ifdef QT_WINEXTRAS_LIB
    setupTaskBarProgress();
    m_taskbarProgress->show();
#endif
}

void ProgressDialog::aboutToHide()
{
    hide();
#ifdef QT_WINEXTRAS_LIB
    setupTaskBarProgress();
    m_taskbarProgress->hide();
#endif
}

#ifdef QT_WINEXTRAS_LIB
void ProgressDialog::setupTaskBarProgress()
{
    if (!m_taskbarButton || !m_taskbarProgress) {
        m_taskbarButton = new QWinTaskbarButton(this);
        m_taskbarButton->setWindow(MainWindow::getInstance()->windowHandle());
        // m_myButton->setOverlayIcon(QIcon(""));

        m_taskbarProgress = m_taskbarButton->progress();
    }
}
#endif

#include "moc_ProgressDialog.cpp"
