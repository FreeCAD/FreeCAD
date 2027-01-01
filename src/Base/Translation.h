// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2026                                                   *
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
 *   write to the Free Software Foundation, Inc., 51 Franklin Street,      *
 *   Fifth Floor, Boston, MA  02110-1301, USA                              *
 *                                                                         *
 ***************************************************************************/

#ifndef BASE_TRANSLATION_H
#define BASE_TRANSLATION_H

#include <format>
#include <string>
#include <string_view>
#include <vector>

#ifndef FC_GLOBAL_H
# include <FCGlobal.h>
#endif

#ifndef QT_TRANSLATE_NOOP
# define QT_TRANSLATE_NOOP(scope, x) x
#endif

namespace Base::Translation
{

class BaseExport Translator
{
public:
    virtual ~Translator() = default;

    virtual std::string translate(
        std::string_view context,
        std::string_view sourceText,
        std::string_view disambiguation,
        int n
    ) const = 0;

    virtual bool installTranslator(std::string_view filename) const = 0;
    virtual bool removeTranslators(const std::vector<std::string>& filenames) const = 0;
};

BaseExport void setTranslator(const Translator* translator);
BaseExport const Translator* getTranslator();

BaseExport std::string translate(
    std::string_view context,
    std::string_view sourceText,
    std::string_view disambiguation = {},
    int n = -1
);

/// Replaces the placeholders %1, %2, ... by the arguments; those without an argument are kept
BaseExport std::string substitute(std::string_view text, const std::vector<std::string>& args);

/// Translates the pattern and fills in its placeholders %1, %2, ... as used by the catalogs
template<typename... Args>
std::string format(std::string_view context, std::string_view pattern, const Args&... args)
{
    return substitute(translate(context, pattern), {std::format("{}", args)...});
}

BaseExport bool installTranslator(std::string_view filename);
BaseExport bool removeTranslators(const std::vector<std::string>& filenames);

}  // namespace Base::Translation

#endif  // BASE_TRANSLATION_H
