// SPDX-License-Identifier: LGPL-2.1-or-later
/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 Kacper Donat <kacper@kadet.net>                     *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

#include "PreviewUpdateScheduler.h"

#include <chrono>

#include <QTimer>

#include <Base/Console.h>
#include <Base/Exception.h>
#include <Base/Sequencer.h>

#include <Standard_Failure.hxx>

FC_LOG_LEVEL_INIT("Part", true, true);

using namespace PartGui;

namespace
{
// Matches the interval at which Gui::SequencerBar runs the event loop during an operation.
constexpr std::chrono::milliseconds deferredFlushDelay {100};
}  // namespace

QtPreviewUpdateScheduler::QtPreviewUpdateScheduler(QObject* parent)
    : QObject(parent)
{}

void QtPreviewUpdateScheduler::schedulePreviewRecompute(App::DocumentObject* object)
{
    if (!object) {
        return;
    }

    toBeUpdated.emplace(object);

    // if method call was already scheduled there is no need to queue another one
    if (scheduled) {
        return;
    }

    scheduled = true;

    QMetaObject::invokeMethod(this, &QtPreviewUpdateScheduler::flush, Qt::QueuedConnection);
}

void QtPreviewUpdateScheduler::flush()
{
    // Progress updates of a running operation (e.g. an OCC boolean during recompute) run the
    // event loop, which delivers this flush before the operation has returned. Computing a
    // preview there would act on a half-recomputed object, and its OCC worker threads block on
    // the sequencer lock that the progress update holds, freezing the application (#34510).
    // Keep the pending objects and retry after a delay: a queued call would be redelivered on
    // every iteration of an event loop running inside the operation, such as a modal dialog.
    if (Base::Sequencer().isRunning()) {
        QTimer::singleShot(deferredFlushDelay, this, &QtPreviewUpdateScheduler::flush);
        return;
    }

    scheduled = false;

    // use std::exchange to prevent race conditions on updates that could occur during a flush
    for (auto objects = std::exchange(this->toBeUpdated, {}); auto& object : objects) {
        if (object.expired()) {
            continue;
        }

        if (auto* previewExtension = object->getExtensionByType<Part::PreviewExtension>(true)) {
            try {
                previewExtension->updatePreview();
            }
            catch (Standard_Failure& e) {
                FC_ERR("Preview update failed: " << e.GetMessageString());
            }
            catch (Base::Exception& e) {
                FC_ERR("Preview update failed: " << e.what());
            }
        }
    }
}

#include "moc_PreviewUpdateScheduler.cpp"
