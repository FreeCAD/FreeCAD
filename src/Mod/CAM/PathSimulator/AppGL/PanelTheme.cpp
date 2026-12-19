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

#include "PanelTheme.h"

#include <algorithm>

#include <Gui/Application.h>
#include <Gui/StyleParameters/ParameterManager.h>

namespace CAMSimulator
{

namespace
{

// FreeCAD Dark's, for a theme without them: #323232 and #00ABFF
constexpr float DarkGray = 0x32 / 255.F;
constexpr float AccentGreen = 0xAB / 255.F;
DEFINE_STYLE_PARAMETER(GeneralBackgroundColor, Base::Color(DarkGray, DarkGray, DarkGray));
DEFINE_STYLE_PARAMETER(AccentColor, Base::Color(0.F, AccentGreen, 1.F));

// a background lighter than this is a light theme's
constexpr int LightTheme = 128;
// a color picked is never darker than this on a dark theme's panels, nor lighter on a light one's
constexpr int LightestOnLight = 120;
constexpr int DarkestOnDark = 160;

PanelTheme readTheme()
{
    PanelTheme theme;
    const auto* manager = Gui::Application::Instance->styleParameterManager();
    theme.body = manager->resolve(GeneralBackgroundColor).asValue<QColor>();
    theme.accent = manager->resolve(AccentColor).asValue<QColor>();
    // as written, whatever the theme's own opacity: the panels have theirs
    theme.body.setAlpha(255);
    theme.accent.setAlpha(255);
    theme.light = theme.body.lightness() > LightTheme;
    // Over the view the text is as strong as it gets, as the icons are: a theme's own text color
    // can be softer (OpenDark's is a light gray), which reads dull beside them.
    theme.ink = theme.light ? QColor(Qt::black) : QColor(Qt::white);
    return theme;
}

PanelTheme& current()
{
    static PanelTheme theme = readTheme();
    return theme;
}

}  // namespace

const PanelTheme& panelTheme()
{
    return current();
}

void refreshPanelTheme()
{
    current() = readTheme();
}

QColor panelInk(int alpha)
{
    QColor color = current().ink;
    color.setAlpha(alpha);
    return color;
}

QString styleColor(const QColor& color, int alpha)
{
    return QStringLiteral("rgba(%1, %2, %3, %4)")
        .arg(color.red())
        .arg(color.green())
        .arg(color.blue())
        .arg(alpha);
}

QColor onPanel(const QColor& dark, const QColor& light)
{
    return current().light ? light : dark;
}

QColor readable(const QColor& color)
{
    const QColor hsl = color.toHsl();
    const int lightness = current().light ? std::min(hsl.lightness(), LightestOnLight)
                                          : std::max(hsl.lightness(), DarkestOnDark);
    return QColor::fromHsl(hsl.hslHue(), hsl.hslSaturation(), lightness);
}

}  // namespace CAMSimulator
