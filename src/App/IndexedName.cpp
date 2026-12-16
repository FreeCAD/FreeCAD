// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2022 Zheng Lei
// SPDX-FileCopyrightText: 2023 FreeCAD Project Association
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

// NOLINTNEXTLINE

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cstring>
#include <memory>
#include <string_view>
#include <system_error>
#include <unordered_set>

#include "IndexedName.h"
#include "ByteArray.h"

using namespace Data;

/// Check whether the input character is an underscore or an ASCII letter a-Z or A-Z
inline bool isInvalidChar(char test)
{
    return test != '_' && (test < 'a' || test > 'z') && (test < 'A' || test > 'Z');
}

/// Get the integer suffix of name. Returns a tuple of (suffix, suffixPosition). Calling code
/// should check to ensure that suffixPosition is not equal to name.size() (in which case there was
/// no suffix). suffixPosition is -1 if the suffix does not fit in an int.
///
/// \param name The name to check
/// \returns An integer pair of the suffix itself and the position of that suffix in name
std::pair<int, int> getIntegerSuffix(std::string_view name)
{
    const auto it = std::find_if_not(name.rbegin(), name.rend(), [](char c) {
        return std::isdigit(static_cast<unsigned char>(c));
    });
    const auto suffixPosition = static_cast<int>(name.rend() - it);
    int suffix {0};
    const auto digits = name.substr(suffixPosition);
    if (!digits.empty()
        && std::from_chars(digits.data(), std::to_address(digits.end()), suffix).ec != std::errc {}) {
        return std::make_pair(0, -1);
    }
    return std::make_pair(suffix, suffixPosition);
}

IndexedName::IndexedName(const QByteArray& data)
    : type("")
    , index(0)
{
    set(data.constData(), data.size());
}

void IndexedName::set(const char* name,
                      int length,
                      const std::vector<const char*>& allowedNames,
                      bool allowOthers)
{
    // Storage for names that we weren't given external storage for
    static std::unordered_set<ByteArray, ByteArrayHasher> NameSet;

    if (length < 0) {
        length = static_cast<int>(std::strlen(name));
    }
    const std::string_view nameView(name, length);
    // Name typically ends with an integer: find that integer; reject an index that
    // does not fit, instead of aliasing it with another name
    auto [suffix, suffixPosition] = getIntegerSuffix(nameView);
    if (suffixPosition < 0) {
        this->type = "";
        this->index = 0;
        return;
    }
    if (suffixPosition < length) {
        this->index = suffix;
    }

    // Make sure that every character is either an ASCII letter (upper or lowercase), or an
    // underscore. If any other character appears, or there is no type at all (a bare number),
    // reject the entire string.
    const auto typePart = nameView.substr(0, suffixPosition);
    if (typePart.empty() || std::ranges::any_of(typePart, isInvalidChar)) {
        this->type = "";
        this->index = 0;
        return;
    }

    // If a list of allowedNames was provided, see if our set name matches one of those
    // allowedNames: if it does, reference that memory location and return.
    for (const auto* typeName : allowedNames) {
        if (typePart == typeName) {
            this->type = typeName;
            return;
        }
    }

    // If the type was NOT in the list of allowedNames, but the caller has set the allowOthers flag
    // to true, then add the new type to the static NameSet (if it is not already there).
    if (allowOthers) {
        auto res = NameSet.insert(ByteArray(QByteArray::fromRawData(name, suffixPosition)));
        if (res.second /*The insert succeeded (the type was new)*/) {
            // Make sure that the data in the set is a unique (unshared) copy of the text
            res.first->ensureUnshared();
        }
        this->type = res.first->bytes.constData();
    }
    else {
        // The passed-in type is not in the allowed list, and allowOthers was not true, so don't
        // store the type, nor the index that came with it
        this->type = "";
        this->index = 0;
    }
}
