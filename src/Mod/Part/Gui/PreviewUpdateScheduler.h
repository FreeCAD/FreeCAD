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

#pragma once

#include "App/DocumentObserver.h"


#include <QObject>
#include <QSet>

#include <fastsignals/connection.h>

#include <unordered_map>
#include <unordered_set>

#include <Mod/Part/App/PreviewExtension.h>
#include <Mod/Part/PartGlobal.h>

namespace PartGui
{

/**
 * Qt-based implementation of the PreviewUpdateScheduler.
 *
 * This implementation uses the Qt Event Loop to debounce recompute requests.
 * Requests are queued and a flush is triggered via a queued connection,
 * ensuring that the actual update happens once the control returns to the
 * event loop after all pending property changes are processed.
 *
 * A progress update also runs the event loop, in the middle of the operation that
 * reports it. The update is then left pending until that operation has ended. The same
 * applies to a recompute of the document, which can run in another thread.
 *
 * An object whose preview has been switched off in the meantime is skipped. Its preview stays
 * stale and is computed when it is switched on again.
 */
class PartGuiExport QtPreviewUpdateScheduler final: public QObject, public Part::PreviewUpdateScheduler
{
    Q_OBJECT

public:
    explicit QtPreviewUpdateScheduler(QObject* parent = nullptr);

    /**
     * Schedules a preview recompute using the Qt Event Loop.
     *
     * Adds the object to a unique set to avoid duplicate work and schedules
     * a call to flush() using Qt::QueuedConnection if one isn't already pending.
     */
    void schedulePreviewRecompute(App::DocumentObject* object) override;

private Q_SLOTS:
    void flush();

private:
    std::unordered_set<App::DocumentObjectWeakPtrT> toBeUpdated;
    bool scheduled = false;
    fastsignals::scoped_connection operationFinished;
    std::unordered_map<const App::Document*, fastsignals::scoped_connection> documentsStable;

    void queueFlush();
    bool waitsForRecompute(App::DocumentObject* object);
};

}  // namespace PartGui
