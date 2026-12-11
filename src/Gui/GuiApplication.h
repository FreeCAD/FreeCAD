/***************************************************************************
 *   Copyright (c) 2015 Werner Mayer <wmayer[at]users.sourceforge.net>     *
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


#pragma once

#include "GuiApplicationNativeEventAware.h"
#include <Base/Interpreter.h>  // For Base::SystemExitException
#include <Base/Parameter.h>
#include <QList>
#include <QPalette>

#include <memory>

class QSessionManager;
class QWidget;

namespace Gui
{
/** Override QCoreApplication::notify() to fetch exceptions in Qt widgets
 * properly that are not handled in the event handler or slot.
 */
class GUIApplication: public GUIApplicationNativeEventAware
{
    Q_OBJECT

public:
    explicit GUIApplication(int& argc, char** argv);
    ~GUIApplication() override;

    /**
     * Make forwarding events exception-safe and get more detailed information
     * where an unhandled exception comes from.
     */
    bool notify(QObject* receiver, QEvent* event) override;

    /// Pointer to exceptions caught in Qt event handler
    std::shared_ptr<Base::SystemExitException> caughtException;

    /// Application palette as resolved by the active theme stylesheet
    QPalette themePalette() const;

Q_SIGNALS:
    /**
     * Emitted when the application palette changes.
     *
     * This exists using setPalette() on a parent widget
     * doesn't guarantee that every descendant gets
     * a native PaletteChange event.
     */
    void applicationPaletteChanged(const QPalette& palette);


public Q_SLOTS:
    void commitData(QSessionManager& manager);

protected:
    bool event(QEvent* event) override;
};

class GUISingleApplication: public GUIApplication
{
    Q_OBJECT

public:
    explicit GUISingleApplication(int& argc, char** argv);
    ~GUISingleApplication() override;

    bool isRunning() const;
    bool sendMessage(const QString& message, int timeout = 5000);

private Q_SLOTS:
    void receiveConnection();
    void processMessages();
    void readFromSocket();

Q_SIGNALS:
    void messageReceived(const QList<QString>&);

private:
    class Private;
    QScopedPointer<Private> d_ptr;
};

class WheelEventFilter: public QObject
{
    Q_OBJECT

public:
    explicit WheelEventFilter(QObject* parent);
    bool eventFilter(QObject* obj, QEvent* ev) override;

private:
    bool isEnabled() const;
    void updateFocusPolicy(QWidget* widget) const;

    ParameterGrp::handle hGrp;
};

}  // namespace Gui
