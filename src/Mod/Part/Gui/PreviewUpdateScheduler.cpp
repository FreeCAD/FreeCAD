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
#include "ViewProviderPreviewExtension.h"

#include <App/Document.h>
#include <Base/Console.h>
#include <Base/Exception.h>
#include <Base/Sequencer.h>
#include <Gui/Application.h>
#include <Gui/ViewProvider.h>

#include <Standard_Failure.hxx>

FC_LOG_LEVEL_INIT("Part", true, true);

using namespace PartGui;

namespace
{

bool isPreviewSwitchedOff(const App::DocumentObject* object)
{
    if (!Gui::Application::Instance) {
        return false;
    }
    auto* viewProvider = Gui::Application::Instance->getViewProvider(object);
    if (!viewProvider) {
        return false;
    }
    auto* extension = viewProvider->getExtensionByType<ViewProviderPreviewExtension>(true);
    return extension && (!extension->isPreviewEnabled() || extension->arePreviewUpdatesBlocked());
}

}  // namespace

QtPreviewUpdateScheduler::QtPreviewUpdateScheduler(QObject* parent)
    : QObject(parent)
{
    operationFinished = Base::SequencerBase::signalFinished().connect([this] { queueFlush(); });
}

void QtPreviewUpdateScheduler::queueFlush()
{
    QMetaObject::invokeMethod(this, &QtPreviewUpdateScheduler::flush, Qt::QueuedConnection);
}

bool QtPreviewUpdateScheduler::waitsForRecompute(App::DocumentObject* object)
{
    App::Document* document = object->getDocument();
    if (!document || !document->testStatus(App::Document::Recomputing)) {
        return false;
    }

    if (!documentsStable.contains(document)) {
        documentsStable[document] = document->signalBecameStable.connect(
            [this](const App::Document&) { queueFlush(); }
        );
    }
    // the recompute may have ended in its thread before the signal was connected
    return document->testStatus(App::Document::Recomputing);
}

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

    queueFlush();
}

void QtPreviewUpdateScheduler::flush()
{
    if (Base::Sequencer().isRunning()) {
        return;
    }

    scheduled = false;
    documentsStable.clear();

    // use std::exchange to prevent race conditions on updates that could occur during a flush
    for (auto objects = std::exchange(this->toBeUpdated, {}); auto& object : objects) {
        if (object.expired()) {
            continue;
        }

        auto* changed = object.get<App::DocumentObject>();
        if (waitsForRecompute(changed)) {
            toBeUpdated.emplace(changed);
            continue;
        }

        if (isPreviewSwitchedOff(changed)) {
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
