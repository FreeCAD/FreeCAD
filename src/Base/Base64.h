// SPDX-License-Identifier: Zlib

/*
base64.cpp and base64.h

Copyright (C) 2004-2008 René Nyffenegger

This source code is provided 'as-is', without any express or implied
warranty. In no event will the author be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this source code must not be misrepresented; you must not
   claim that you wrote the original source code. If you use this source code
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.

2. Altered source versions must be plainly marked as such, and must not be
   misrepresented as being the original source code.

3. This notice may not be removed or altered from any source distribution.

René Nyffenegger rene.nyffenegger@adp-gmbh.ch


NOTICE: The source code here has been altered from the original to use a provided character buffer
rather than returning a new string for each call.
These modifications are Copyright (c) 2019 Zheng Lei (realthunder.dev@gmail.com)
*/
#pragma once

#include <array>
#include <limits>
#include <stdexcept>
#include <string>
#include <string_view>

#include "FCGlobal.h"

// NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic,
// cppcoreguidelines-pro-bounds-constant-array-index, cppcoreguidelines-avoid-magic-numbers,
// readability-magic-numbers)

namespace Base
{

static constexpr size_t base64DecodeTableSize {256};

/// Returns the maximum number of bytes required for an encoded Base64 string.
inline std::size_t base64_encode_size(std::size_t len)
{
    constexpr auto max = std::numeric_limits<std::size_t>::max();
    const auto completeBlocks = len / 3;
    const std::size_t partialBlock = len % 3 != 0 ? 4 : 0;

    if (completeBlocks > (max - partialBlock) / 4) {
        throw std::length_error("Base64 encoded size exceeds size_t maximum");
    }

    return completeBlocks * 4 + partialBlock;
}

/// Returns the maximum number of bytes required for a decoded Base64 string.
inline std::size_t base64_decode_size(std::size_t len)
{
    // Divide before rounding up so the calculation remains defined at the maximum size_t value.
    const auto completeBlocks = len / 4;
    const std::size_t partialBlockBytes = len % 4 != 0 ? 3 : 0;
    return completeBlocks * 3 + partialBlockBytes;
}

/// Returns @p current + @p required, the size of an output buffer growing by @p required bytes.
inline std::size_t base64_output_size(std::size_t current, std::size_t required)
{
    constexpr auto max = std::numeric_limits<std::size_t>::max();
    if (current > max - required) {
        throw std::length_error("Base64 output size exceeds size_t maximum");
    }
    return current + required;
}

/** Encode input binary with base64
 * @param out: output buffer with minimum size of base64_encode_size(len)
 * appending new data.
 * @param in: input binary data
 * @param len: input length
 * @return The character count written to output.
 */
BaseExport std::size_t base64_encode(char* out, void const* in, std::size_t len);

/** Encode input binary into base64 string
 * @param out: output string. Note that the string is not cleared before
 *             adding new content.
 * @param in: input binary data
 * @param len: input length
 */
BaseExport void base64_encode(std::string& out, void const* in, std::size_t len);

/** Encode input binary into base64 string
 * @param in: input binary data
 * @param len: input length
 * @return Return the base64 string.
 */
BaseExport std::string base64_encode(void const* in, std::size_t len);

/** Return the internal base64 decoding table
 *
 * The table maps from any 8-bit character to the decoded binary bits.
 * Valid base64 characters are mapped to the corresponding 6-bit binary
 * data. White space (space, tab, vtab, CR and LF) characters are mapped
 * to -2. Other invalid characters are mapped to -1.
 */
BaseExport std::array<const signed char, base64DecodeTableSize> base64_decode_table();

/** Decode the input base64 string into binary data
 * @param out: output buffer with minimum size of base64_decode_size(len)
 * @param in: input Base64 string
 * @param len: input length
 * @return Return a pair of output size and input read size. Decoding stops
 * before the first '=' and after the first character outside the Base64
 * alphabet, so comparing the read size with @p len does not tell valid
 * input from invalid.
 */
BaseExport std::pair<std::size_t, std::size_t> base64_decode(void* out, char const*, std::size_t len);

/** Decode input Base64 into a string
 * @param str: input Base64 string
 * @return Return the decoded binary data.
 */
BaseExport std::string base64_decode(std::string const& str);

/** Decode input Base64 the way QByteArray::fromBase64() does by default
 *
 * Any character outside the Base64 alphabet, including padding and white
 * space, is skipped, so decoding never fails. Use it where compatibility
 * with data decoded by QByteArray::fromBase64() matters.
 *
 * The whole of @p str is decoded and an embedded NUL is skipped like any
 * other character. Code that passed a C string to QByteArray::fromBase64()
 * stopped at the first NUL instead, so cut @p str there to match it.
 *
 * @param str: input Base64 string
 * @return Return the decoded binary data.
 */
BaseExport std::string base64_decode_lenient(std::string_view str);

/** Decode base64 string into binary data
 * @param out: output binary data. Note that the data is not cleared before
 *             adding new content.
 * @param in: input base64 string
 * @param len: input length
 * @return Return the processed input length. Decoding stops before the
 * first '=' and after the first character outside the Base64 alphabet, so
 * comparing this with the input size does not tell valid input from invalid.
 */
template<typename T>
inline std::size_t base64_decode(T& out, char const* in, std::size_t len)
{
    std::size_t size = out.size();
    out.resize(base64_output_size(size, base64_decode_size(len)));
    std::pair<std::size_t, std::size_t> res = base64_decode(&out[size], in, len);
    out.resize(size + res.first);
    return res.second;
}

/** Decode base64 string into binary data
 * @param out: output binary data. Note that the data is not cleared before
 *             adding new content.
 * @param str: input base64 string
 * @return Return the processed input length. Decoding stops before the
 * first '=' and after the first character outside the Base64 alphabet, so
 * comparing this with the input size does not tell valid input from invalid.
 */
template<typename T>
inline std::size_t base64_decode(T& out, std::string const& str)
{
    return base64_decode(out, str.c_str(), str.size());
}

}  // namespace Base

// NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic,
// cppcoreguidelines-pro-bounds-constant-array-index, cppcoreguidelines-avoid-magic-numbers,
// readability-magic-numbers)
