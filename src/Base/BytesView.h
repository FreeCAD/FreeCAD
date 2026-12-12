// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2026 The FreeCAD project association AISBL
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

#include <cstddef>
#include <span>
#include <string_view>

namespace Base
{

/// Non-owning view over a byte sequence (may contain embedded NULs).
using BytesView = std::span<const std::byte>;

/// Mutable non-owning view over a byte sequence.
using MutableBytesView = std::span<std::byte>;

/// Construct a byte view over an untyped byte range.
inline BytesView asBytes(const void* data, std::size_t size) noexcept
{
    return {static_cast<const std::byte*>(data), size};
}

/// Construct a byte view over textual storage without taking ownership.
inline BytesView asBytes(std::string_view text) noexcept
{
    return asBytes(text.data(), text.size());
}

/// View bytes as text without copying. The bytes may contain embedded NULs.
inline std::string_view asStringView(BytesView bytes) noexcept
{
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}

inline constexpr std::size_t bytesNpos = std::string_view::npos;

inline std::size_t findBytes(BytesView value, BytesView target, std::size_t start = 0) noexcept
{
    return asStringView(value).find(asStringView(target), start);
}

inline std::size_t rfindBytes(BytesView value, BytesView target, std::size_t start = bytesNpos) noexcept
{
    return asStringView(value).rfind(asStringView(target), start);
}

inline bool equalBytes(BytesView first, BytesView second) noexcept
{
    return asStringView(first) == asStringView(second);
}

inline bool startsWithBytes(BytesView value, BytesView prefix) noexcept
{
    return asStringView(value).starts_with(asStringView(prefix));
}

inline bool endsWithBytes(BytesView value, BytesView suffix) noexcept
{
    return asStringView(value).ends_with(asStringView(suffix));
}

}  // namespace Base
