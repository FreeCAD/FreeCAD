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

#pragma once

#include <QElapsedTimer>
#include <QSplashScreen>
#include <QStringList>

namespace Gui
{

class SplashObserver;

/** This widget provides a splash screen that can be shown during application startup.
 *
 * \author Werner Mayer
 */
class SplashScreen: public QSplashScreen
{
    Q_OBJECT

public:
    explicit SplashScreen(const QPixmap& pixmap = QPixmap(), Qt::WindowFlags f = Qt::WindowFlags());
    ~SplashScreen() override;

    void finish(QWidget* w);

    void show();
    void setShowMessages(bool on);
    void pushMessage(const QString& msg);

    static QPixmap defaultSplashImage();
    static QPixmap splashImage();

    static inline thread_local bool qtIsLogging {};  // NOLINT

protected:
    bool event(QEvent* e) override;
    bool eventFilter(QObject* o, QEvent* e) override;
    void drawContents(QPainter* painter) override;

private:
    void updateLayout();

    SplashObserver* messages;
    QStringList lines;
    int lineCount {};
    int messageAreaPercent;
    bool painting {};
    bool processingEvents {};
    QElapsedTimer eventTimer;
    QRect textRect;
    Qt::Alignment alignment;
    QColor textColor;
};

}  // namespace Gui
