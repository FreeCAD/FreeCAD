// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 Billy Huddleston <billy@ivdc.com>
// SPDX-FileNotice: Part of the FreeCAD project.

/******************************************************************************
 *                                                                            *
 *   FreeCAD is free software: you can redistribute it and/or modify          *
 *   it under the terms of the GNU Lesser General Public License as           *
 *   published by the Free Software Foundation, either version 2.1            *
 *   of the License, or (at your option) any later version.                   *
 *                                                                            *
 *   FreeCAD is distributed in the hope that it will be useful,               *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty              *
 *   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                  *
 *   See the GNU Lesser General Public License for more details.              *
 *                                                                            *
 *   You should have received a copy of the GNU Lesser General Public         *
 *   License along with FreeCAD. If not, see https://www.gnu.org/licenses     *
 *                                                                            *
 ******************************************************************************/

#pragma once

#include <QColor>
#include <QString>

namespace CAMSimulator
{

// The colors of the panels over the simulation, from FreeCAD's theme: the theme's background
// under the panels' own opacities, black or white as the theme is light or dark for their text and
// for the bands, borders and lines laid over them, at their own opacities, and its accent. Colors
// that mean something (the axes, the program's words, the timeline's marks) have a darker set for a
// light theme.
struct PanelTheme
{
    QColor body;
    QColor ink;
    QColor accent;
    bool light = false;
};

// the theme the panels were last colored for (see refreshPanelTheme)
const PanelTheme& panelTheme();
// reads the theme's colors again, as FreeCAD's theme changes
void refreshPanelTheme();

// the theme's text color at alpha, 0 to 255
QColor panelInk(int alpha);
// a color, at alpha, as a style sheet writes it
QString styleColor(const QColor& color, int alpha);
// dark on a dark theme's panels, light on a light one's
QColor onPanel(const QColor& dark, const QColor& light);
// a color picked in the preferences, lightened on a dark theme's panels or darkened on a light
// one's as far as it takes to read on them
QColor readable(const QColor& color);

}  // namespace CAMSimulator
