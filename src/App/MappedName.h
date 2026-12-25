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

#pragma once

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <functional>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#include <Base/ByteBuffer.h>
#include <Base/BytesView.h>
#include <utility>
#include <boost/algorithm/string/predicate.hpp>
#include <Base/Profiler.h>

#include "Base/Tools.h"
#include "ElementNamingUtils.h"
#include "IndexedName.h"
#include "StringHasher.h"


namespace Data
{

// NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic)

class AppExport DecodedMappedSection {
    public:
        /// Definitions for these entries can be found in `ElementNamingUtils.h`
        std::vector<std::string> referenceIDs;
        std::vector<std::string> linkedNames;
        std::string iterationTag = Data::EMPTY_VALUE;
        std::string opCode = Data::EMPTY_VALUE;
        std::string index = Data::EMPTY_VALUE;
        char elementType = (*Data::EMPTY_VALUE);
        std::string duplicateCount = Data::EMPTY_VALUE;
        std::vector<std::string> mapperFlags;
        std::vector<std::string> connectedElements;
    
        inline bool hasMapperFlag(std::string flag) const {
            return (std::find(mapperFlags.begin(), mapperFlags.end(), flag) != mapperFlags.end());
        };

        inline bool operator==(const DecodedMappedSection& other) const {
            return (
                referenceIDs == other.referenceIDs &&
                linkedNames == other.linkedNames &&
                iterationTag == other.iterationTag &&
                opCode == other.opCode &&
                index == other.index &&
                elementType == other.elementType &&
                duplicateCount == other.duplicateCount &&
                mapperFlags == other.mapperFlags &&
                connectedElements == other.connectedElements
            );
        };
};

class AppExport DecodedMappedName {
    public:
        /// Definitions for these entries can be found in `ElementNamingUtils.h`
        std::string ownerTag = Data::EMPTY_VALUE;
        std::vector<DecodedMappedSection> sections;
    
        inline bool operator==(const DecodedMappedName& other) const {
            return (
                ownerTag == other.ownerTag &&
                sections == other.sections
            );
        };
};

static std::unordered_map<std::string, DecodedMappedName> decodedMappedNameCache;

/**
 * @brief A class for managing element map names.
 * @ingroup ElementMapping
 *
 * The MappedName class maintains a two-part name: the first part ("data") is
 * considered immutable once created, while the second part ("postfix") can be
 * modified/appended to by later operations.  It uses shared data when possible
 * (see the fromRawData() members). Despite storing data and postfix
 * separately, they can be accessed via calls to size(), operator[], etc. as
 * though they were a single array.
 * 
 * MappedNames can utilize either the V1 or the V2 Topological Naming system.
 * If it uses the V1 system, it has no methods to simply and efficiently decode
 * its contents into a datatype which is easy to use and
 * understand in the FreeCAD codebase.
 * 
 * The V2 includes a method to do so: `getDecodedMappedName()`.
 * This returns a `DecodedMappedName` (or a `std::vector<DecodedMappedSection>`).
 * 
 */

class AppExport MappedName
{
public:
    /**
     * @brief Create a MappedName from text.
     *
     * Create a MappedName from text, optionally prefixed by an element map
     * prefix, which will be omitted from the stored MappedName. All bytes of
     * @p name are used, including embedded null characters.
     *
     * @param[in] name The new name. A deep copy is made.
     */
    explicit MappedName(std::string_view name);

    /**
     * @brief Create a MappedName from an IndexedName.
     *
     * Create a MappedName from an IndexedName. If non-zero, the numerical part
     * of the IndexedName is appended as text to the MappedName. In that case
     * the memory is *not* shared between the original IndexedName and the
     * MappedName.
     */
    explicit MappedName(const IndexedName& element)
        : data(Base::ByteBuffer::borrow(
              Base::asBytes(element.getType(), std::strlen(element.getType()))
          ))
    {
        if (element.getIndex() > 0) {
            const std::string index = std::to_string(element.getIndex());
            this->data.append(Base::asBytes(index));
        }
    }


    /// Create a MappedName from a StringIdRef.
    explicit MappedName(const App::StringIDRef& sid)
    {
        this->data = sid.toBytes();
    }

    MappedName() = default;

    MappedName(const MappedName& other) = default;

    /**
     * @brief Copy constructor with start position offset and size.
     *
     * Copy constructor with start position offset and optional size. The data
     * is *not* reused.
     *
     * @param[in] other The MappedName to copy.
     * @param[in] startPosition An integer offset to start the copy from.
     * @param[in] size The number of bytes to copy.
     *
     * @see append() for details about how the copy behaves for various sizes
     * and start positions
     */
    MappedName(const MappedName& other, int startPosition, int size = -1)
    {
        append(other, startPosition, size);
    }

    /**
     * @brief Copy constructor with additional postfix
     *
     * @param[in] other The mapped name to copy. Its data and postfix become
     * the new MappedName's data.
     *
     * @param postfix The postfix for the new MappedName.
     */
    MappedName(const MappedName& other, std::string_view postfix)
        : data(other.toBytes())
    {
        this->data.makeOwning();
        if (!postfix.empty()) {
            this->postfix = Base::ByteBuffer::copy(Base::asBytes(postfix));
        }
    }

    MappedName(MappedName&& other) noexcept = default;

    ~MappedName() = default;

    /**
     * @brief Construct a MappedName from raw character data.
     *
     * Construct a MappedName from raw character data (including null characters).
     * No copy is made: the data is used in place and must outlive the result.
     *
     * @param name The raw data to use.
     *
     * @return a new MappedName with name as its data.
     */
    static MappedName fromRawData(std::string_view name)
    {
        MappedName res;
        if (!name.empty()) {
            res.data = Base::ByteBuffer::borrow(Base::asBytes(name));
        }
        return res;
    }

    /// The data of a temporary container is gone before the borrowed data can
    /// be used. Pointers are not ranges and stay accepted.
    template<typename T>
        requires(std::ranges::range<T> && !std::ranges::borrowed_range<T>)
    static MappedName fromRawData(T&& name) = delete;

    /**
     * @brief Construct a MappedName from byte view data.
     *
     * Construct a MappedName from byte view data (including any embedded null
     * characters).
     *
     * @param[in] bytes The original data. No copy is made: the returned object
     * borrows the provided memory.
     *
     * @return a new MappedName with bytes as its data.
     */
    static MappedName fromRawData(Base::BytesView bytes)
    {
        return fromRawData(
            std::string_view(reinterpret_cast<const char*>(bytes.data()), bytes.size()));
    }

    /**
     * @brief Construct a MappedName from another MappedName.
     *
     * @param[in] other The MappedName to copy from. The data is usually not
     * copied, but in some cases a partial copy may be made to support a slice
     * that extends across other's data into its postfix.
     * @param[in] startPosition The position to start the reference at.
     * @param[in] size The number of bytes to access. If omitted, continues
     * from startPosition to the end of available data (including postfix).
     *
     * @return a new MappedName sharing (possibly a subset of) data with other.
     *
     * @see append() For details about how the copy behaves for various sizes
     * and start positions.
     */
    static MappedName fromRawData(const MappedName& other, int startPosition, int size = -1)
    {
        if (startPosition < 0) {
            startPosition = 0;
        }

        if (startPosition >= other.size()) {
            return {};
        }

        if (startPosition >= static_cast<int>(other.data.size())) {
            return {other, startPosition, size};
        }

        MappedName res;
        if (size < 0 || size > other.size() - startPosition) {
            size = other.size() - startPosition;
        }

        const int dataSize = static_cast<int>(other.data.size());
        if (size < dataSize - startPosition) {
            res.data = Base::ByteBuffer::borrow(
                Base::asBytes(other.data.data() + startPosition, static_cast<std::size_t>(size))
            );
        }
        else {
            res.data = Base::ByteBuffer::borrow(
                Base::asBytes(other.data.data() + startPosition,
                                static_cast<std::size_t>(dataSize - startPosition))
            );
            size -= dataSize - startPosition;
            const int postfixSize = static_cast<int>(other.postfix.size());
            if (size == postfixSize) {
                res.postfix = other.postfix;
            }
            else if (size != 0) {
                res.postfix = Base::ByteBuffer::copy(
                    Base::asBytes(other.postfix.data(), static_cast<std::size_t>(size))
                );
            }
        }
        return res;
    }

    /// Share data with another MappedName.
    MappedName& operator=(const MappedName& other) = default;

    /// Create a new MappedName from text: the character data is copied.
    MappedName& operator=(std::string_view other)
    {
        *this = MappedName(other);
        return *this;
    }

    /// Move-construct a MappedName.
    MappedName& operator=(MappedName&& other) noexcept = default;

    /**
     * @brief Write to a stream as the name with postfix directly appended to it.
     *
     * Note that there is no special handling for null or non-ASCII characters,
     * they are simply written to the stream.
     */
    friend std::ostream& operator<<(std::ostream& stream, const MappedName& mappedName)
    {
        return stream << mappedName.data << mappedName.postfix;
    }

    /**
     * @brief Two MappedNames are equal if the concatenation of their data and postfix is equal.
     *
     * The individual data and postfix may NOT be equal in this case.
     */
    bool operator==(const MappedName& other) const
    {
        if (this->size() != other.size()) {
            return false;
        }

        if (this->data.size() == other.data.size()) {
            return this->data == other.data && this->postfix == other.postfix;
        }

        const auto& smaller = this->data.size() < other.data.size() ? *this : other;
        const auto& larger = this->data.size() < other.data.size() ? other : *this;

        if (!Base::startsWithBytes(larger.data.view(), smaller.data.view())) {
            return false;
        }

        Base::BytesView tmp = Base::asBytes(
            larger.data.data() + smaller.data.size(),
            larger.data.size() - smaller.data.size()
        );

        if (!Base::startsWithBytes(smaller.postfix.view(), tmp)) {
            return false;
        }

        Base::BytesView remaining = Base::asBytes(
            smaller.postfix.data() + tmp.size(),
            smaller.postfix.size() - tmp.size()
        );

        return Base::equalBytes(remaining, larger.postfix.view());
    }

    /// Check if two mapped names are inequal.
    bool operator!=(const MappedName& other) const
    {
        return !(this->operator==(other));
    }

    /**
     * @brief Concatenate two mapped names.
     *
     * @param[in] other The mapped name to append.
     *
     * @return A new MappedName whose data is the LHS argument's data and whose
     * postfix is the LHS argument's postfix with the RHS argument's data and
     * postfix appended to it.
     */
    MappedName operator+(const MappedName& other) const
    {
        MappedName res(*this);
        res += other;
        return res;
    }

    /**
     * @brief Concatenate two mapped names.
     *
     * @param[in] other The mapped name as a string to append.
     *
     * @return A new MappedName whose data is the LHS argument's data and whose
     * postfix is the LHS argument's postfix with the RHS argument appended to
     * it. The character data is copied.
     */
    MappedName operator+(std::string_view other) const
    {
        MappedName res(*this);
        res += other;
        return res;
    }

    /**
     * @brief Concatenate two mapped names.
     *
     * @param[in] other The byte view to append.
     *
     * @return A new MappedName whose data is the LHS argument's data and whose
     * postfix is the LHS argument's postfix with the RHS argument appended to
     * it.
     */
    MappedName operator+(Base::BytesView other) const
    {
        MappedName res(*this);
        res += other;
        return res;
    }

    MappedName operator+(const Base::ByteBuffer& other) const
    {
        MappedName res(*this);
        res += other;
        return res;
    }

    /**
     * @brief Appends other to this instance's postfix.
     *
     * The character data, including any embedded null characters, is copied.
     *
     * @param[in] other The mapped name as a string.
     *
     * @return This with the other's postfix appended.
     */
    MappedName& operator+=(std::string_view other)
    {
        if (!other.empty()) {
            this->postfix.append(Base::asBytes(other));
        }
        return *this;
    }

    MappedName& operator+=(Base::BytesView other)
    {
        this->postfix.append(other);
        return *this;
    }

    MappedName& operator+=(const Base::ByteBuffer& other)
    {
        if (this->postfix.empty() && !other.isBorrowed()) {
            // Share the owned storage instead of copying it.
            this->postfix = other;
            return *this;
        }
        return (*this) += other.view();
    }

    /**
     * @brief Appends other to this instance's postfix.
     *
     * Appends other to this instance's postfix, unless this is empty, in which
     * case this acts like operator=, and makes this instance's data equal to
     * other's data, and this instance's postfix equal to the other instance's
     * postfix.
     *
     * @param[in] other The mapped name to append.
     * @return This with the other's data appended.
     */
    MappedName& operator+=(const MappedName& other)
    {
        append(other);
        return *this;
    }

    /**
     * @brief Append to this mapped name.
     *
     * Add @p dataToAppend to this mapped name. If the current name is empty,
     * this becomes the new data element. If this MappedName already has data,
     * then the data is appended to the postfix.
     *
     * @param[in] dataToAppend The data to add. A deep copy is made.
     */
    void append(std::string_view dataToAppend)
    {
        if (!dataToAppend.empty()) {
            if (empty()) {
                this->data = Base::ByteBuffer::copy(Base::asBytes(dataToAppend));
            }
            else {
                this->postfix.append(Base::asBytes(dataToAppend));
            }
        }
    }

    /**
     * @brief Append to this mapped name.
     *
     * Treating both this and other as single continuous byte arrays, append
     * other to this. If this is empty, then other's data is shared with this
     * instance's data beginning at @p startPosition.  If this is *not* empty,
     * then all data is appended to the postfix. If the copy crosses the
     * boundary between other's data and its postfix, then if this instance was
     * empty, the new data stops where other's data stops, and the remainder of
     * the copy is placed in the suffix.  Otherwise the copy simply continues
     * as though there was no distinction between other's data and suffix.
     *
     * @param[in] other The MappedName to obtain the data from. The data is
     * shared when possible, depending on the details of startPosition, size,
     * and this->empty().
     *
     * @param startPosition The byte to start the copy at. Must be a positive
     * non-zero integer less than the length of other's combined data +
     * postfix.
     *
     * @param size The number of bytes to copy. Must not overrun the end of
     * other's combined data storage when taking @p startPosition into
     * consideration.
     */
    void append(const MappedName& other, int startPosition = 0, int size = -1)
    {
        if (&other == this) {
            // Appending changes the sizes read below, so work from a (shared) copy.
            const MappedName copy(other);
            append(copy, startPosition, size);
            return;
        }

        // enforce 0 <= startPosition <= other.size
        if (startPosition < 0) {
            startPosition = 0;
        }
        else if (startPosition > other.size()) {
            return;
        }

        // enforce 0 <= size <= other.size - startPosition
        if (size < 0 || size > other.size() - startPosition) {
            size = other.size() - startPosition;
        }


        const int otherDataSize = static_cast<int>(other.data.size());
        const int otherPostfixSize = static_cast<int>(other.postfix.size());

        if (startPosition < otherDataSize)  // if starting inside data
        {
            int count = size;
            // make sure count doesn't exceed data size and end up in postfix
            if (count > otherDataSize - startPosition) {
                count = otherDataSize - startPosition;
            }

            // if this is empty append in data else append in postfix
            if (startPosition == 0 && count == otherDataSize && this->empty()) {
                this->data = other.data;
            }
            else {
                append(std::string_view(reinterpret_cast<const char*>(other.data.data() + startPosition),
                                        static_cast<std::size_t>(count)));
            }

            // setup startPosition and count to continue appending the remainder to postfix
            startPosition = 0;
            size -= count;
        }
        else  // else starting inside postfix
        {
            startPosition -= otherDataSize;
        }

        // if there is still data to be added to postfix
        if (size != 0) {
            if (startPosition == 0 && size == otherPostfixSize) {
                if (this->empty()) {
                    // Postfix storage is always owned
                    this->data = other.postfix;
                }
                else if (this->postfix.empty()) {
                    this->postfix = other.postfix;
                }
                else {
                    this->postfix.append(other.postfix.view());
                }
            }
            else {
                append(std::string_view(reinterpret_cast<const char*>(other.postfix.data() + startPosition),
                                        static_cast<std::size_t>(size)));
            }
        }
    }

    /**
     * @brief Create a string representation.
     *
     * Create a std::string from this instance, starting at startPosition, and
     * extending len bytes.
     *
     * @param[in] startPosition The offset into the data.
     * @param[in] len The number of bytes to output.
     *
     * @return A new std::string containing the bytes copied from this
     * instance's data and postfix (depending on startPosition and len).
     *
     * @note No effort is made to ensure that these are valid ASCII characters,
     * and it is possible the data includes embedded null characters, non-ASCII
     * data, etc.
     */
    std::string toString(int startPosition = 0, int len = -1) const
    {
        std::string res;
        appendToBuffer(res, startPosition, len);
        return res;
    }

    /**
     * @brief Append this mapped name to a buffer.
     *
     * Given a (possibly non-empty) std::string buffer, append this instance to it, starting at a
     * specified position, and continuing for a specified number of bytes.
     *
     * @param[in,out] buffer The string buffer to append to.
     *
     * @param[in] startPosition The position in this instance's data/postfix to
     * start at (defaults to * zero). Must be less than the total length of the
     * data plus the postfix.
     *
     * @param[in] len The number of bytes to append. If omitted, defaults to
     * appending all available data starting at startPosition.
     *
     * @return A pointer to the beginning of the appended data within buffer.
     *
     * @note No effort is made to ensure that these are valid ASCII characters,
     * and it is possible the data includes embedded null characters, non-ASCII
     * data, etc.
     */
    const char* appendToBuffer(std::string& buffer, int startPosition = 0, int len = -1) const
    {
        ZoneScoped;

        std::size_t offset = buffer.size();
        int count = this->size();
        if (startPosition < 0) {
            startPosition = 0;
        }
        else if (startPosition >= count) {
            return buffer.c_str() + buffer.size();
        }
        if (len < 0 || len > count - startPosition) {
            len = count - startPosition;
        }
        buffer.reserve(buffer.size() + len);
        const int dataSize = static_cast<int>(this->data.size());
        if (startPosition < dataSize) {
            count = dataSize - startPosition;
            if (len < count) {
                count = len;
            }
            buffer.append(reinterpret_cast<const char*>(this->data.data() + startPosition), count);
            len -= count;
            startPosition = dataSize;
        }
        buffer.append(reinterpret_cast<const char*>(this->postfix.data() + (startPosition - dataSize)),
                      len);
        return buffer.c_str() + offset;
    }

    /**
     * @brief Convert this mapped name to raw bytes.
     *
     * Get access to raw byte data. When possible, data is borrowed from this
     * instance. If the combination of offset and size results in data that
     * crosses the boundary between this->data and this->postfix, the data must
     * be copied in order to provide access as a continuous array of bytes.
     *
     * @param[in] offset The start position of the raw data access.
     *
     * @param[in] size The number of bytes to access. If omitted, the resulting
     * byte buffer includes everything starting from offset to the end,
     * including any postfix data.
     *
     * @return A new buffer that borrows from this instance if possible, or is a
     * new copy if required by offset and size.
     */
    Base::ByteBuffer toRawBytes(int offset = 0, int size = -1) const
    {
        if (offset < 0) {
            offset = 0;
        }
        if (offset >= this->size()) {
            return {};
        }
        if (size < 0 || size > this->size() - offset) {
            size = this->size() - offset;
        }
        const int dataSize = static_cast<int>(this->data.size());
        if (offset >= dataSize) {
            offset -= dataSize;
            return Base::ByteBuffer::borrow(
                Base::asBytes(this->postfix.data() + offset, static_cast<std::size_t>(size))
            );
        }
        if (size <= dataSize - offset) {
            return Base::ByteBuffer::borrow(
                Base::asBytes(this->data.data() + offset, static_cast<std::size_t>(size))
            );
        }

        const int remaining = size - (dataSize - offset);
        Base::ByteBuffer res;
        res.reserve(static_cast<std::size_t>(size));
        res.append(Base::asBytes(this->data.data() + offset,
                                 static_cast<std::size_t>(dataSize - offset)));
        res.append(Base::asBytes(this->postfix.data(), static_cast<std::size_t>(remaining)));
        return res;
    }

    /// Direct access to the stored data bytes (no copy).
    Base::BytesView dataBytes() const
    {
        return this->data.view();
    }

    /// Direct access to the stored postfix bytes (no copy).
    Base::BytesView postfixBytes() const
    {
        return this->postfix.view();
    }

    /// The stored data buffer. It may borrow external memory (see ByteBuffer::isBorrowed()).
    const Base::ByteBuffer& dataBuffer() const
    {
        return this->data;
    }

    /// The stored postfix buffer, which always owns its storage.
    const Base::ByteBuffer& postfixBuffer() const
    {
        return this->postfix;
    }

    // No constData() because 'data' is allowed to contain raw data, which may not end with 0.

    /**
     * @brief Provide access to the content of this instance.
     *
     * If either postfix or data is empty, no copy is made and the original
     * buffer is returned. If this instance contains both data and postfix, a
     * new buffer is created and stores a copy of the data and postfix
     * concatenated together.
     *
     * @return Either a new or the current byte buffer.
     */
    Base::ByteBuffer toBytes() const
    {
        if (this->postfix.empty()) {
            return this->data;
        }
        if (this->data.empty()) {
            return this->postfix;
        }
        Base::ByteBuffer res;
        res.reserve(this->data.size() + this->postfix.size());
        res.append(this->data.view());
        res.append(this->postfix.view());
        return res;
    }

    /**
     * @brief Create an IndexedName from the mapped name.
     *
     * Create an IndexedName from the data portion of this MappedName. If this
     * data has a postfix, the function returns an empty IndexedName. The
     * function will fail if this->data contains anything other than the ASCII
     * letter a-z, A-Z, and the underscore, with an optional integer suffix,
     * returning an empty IndexedName (e.g. an IndexedName that evaluates to
     * boolean false and isNull() == true).
     *
     * @return a new IndexedName that shares its data with this instance's data
     * member.
     */
    IndexedName toIndexedName() const
    {
        if (this->postfix.empty()) {
            return IndexedName(Base::asBytes(this->data.data(), this->data.size()));
        }
        return IndexedName();
    }

    /**
     * @brief Create a prefixed string from the mapped name.
     *
     * Create and return a string version of this MappedName prefixed by the
     * ComplexGeoData element map prefix, if this MappedName cannot be
     * converted to an indexed name.
     */
    std::string toPrefixedString() const
    {
        std::string res;
        appendToBufferWithPrefix(res);
        return res;
    }

    /**
     * @brief Append this mapped name to a string buffer.
     *
     * Append this MappedName to a provided string buffer, including the
     * ComplexGeoData element map prefix if the MappedName cannot be converted
     * to an IndexedName.
     *
     * @param[in,out] buf A (possibly non-empty) string to append this
     * MappedName to.
     *
     * @return A pointer to the beginning of the buffer.
     */
    const char* appendToBufferWithPrefix(std::string& buf) const
    {
        if (!toIndexedName()) {
            buf += ELEMENT_MAP_PREFIX;
        }
        appendToBuffer(buf);
        return buf.c_str();
    }

    /**
     * @brief Compare two mapped names.
     *
     * Equivalent to C++20 operator<=>. Performs byte-by-byte comparison of
     * this and other, starting at the first byte and continuing through both
     * data and postfix, ignoring which is which. If the combined data and
     * postfix members are of unequal size but start with the same data, the
     * shorter array is considered "less than" the longer.
     *
     * @param[in] other The mapped name to compare.
     *
     * @return < 0 if this is less than other, 0 if they are equal and > 0 if
     * this is greater than other.
     */
    int compare(const MappedName& other) const;

    /// Check if this mapped name is less than @p other.
    bool operator<(const MappedName& other) const
    {
        return compare(other) < 0;
    }

    /**
     * @brief Index into the mapped name.
     *
     * Treat this MappedName as a single continuous array of bytes, beginning
     * with data and continuing through postfix.
     *
     * @param index The byte offset to access.
     *
     * @return The byte at the specified offset, or 0 if the offset is out of
     * range.
     */
    char operator[](int index) const
    {
        if (this->empty()) {
            return '\0';
        }
        if (index < 0) {
            index = 0;
        }
        const std::size_t dataSize = this->data.size();
        const std::size_t postfixSize = this->postfix.size();
        std::size_t idx = static_cast<std::size_t>(index);
        if (idx >= dataSize) {
            if (postfixSize == 0U) {
                return std::to_integer<char>(this->data.data()[dataSize - 1U]);
            }
            idx -= dataSize;
            if (idx >= postfixSize) {
                idx = postfixSize - 1U;
            }
            return std::to_integer<char>(this->postfix.data()[idx]);
        }
        return std::to_integer<char>(this->data.data()[idx]);
    }

    /**
     * @brief Get the combined size of data and postfix.
     *
     * Treat this MappedName as a single continuous array of bytes, returning the combined size
     * of the data and postfix.
     *
     * @return The total number of bytes in data + postfix.
     */
    int size() const
    {
        return static_cast<int>(this->data.size() + this->postfix.size());
    }

    /**
     * @brief Check if the mapped name is empty.
     *
     * Treat this MappedName as a single continuous array of bytes, returning true only if both
     * data and prefix are empty.
     *
     * @return true if there are no bytes in data or postfix.
     */
    bool empty() const
    {
        return this->data.empty() && this->postfix.empty();
    }

    /**
     * @brief Check whether this mapped name is shared data.
     *
     * It is safe to access data only if it has been copied prior. To force a copy
     * please \see compact().
     *
     * @return True if this is shared data, or false if a unique copy has been made.
     */
    bool isRaw() const
    {
        return this->data.isBorrowed() || this->postfix.isBorrowed();
    }

    /**
     * @brief Copy the mapped name.
     *
     * If this is shared data, a new unshared copy is made and returned. If it
     * is already unshared no new copy is made, a new instance is returned that
     * shares is data with the current instance.
     */
    MappedName copy() const
    {
        MappedName res(*this);
        res.compact();
        return res;
    }

    /// Ensure that this data is unshared, making a copy if necessary.
    void compact() const;

    /**
     * @brief Boolean conversion is the inverse of empty().
     *
     * @return True if there is data in either the data or postfix, and false
     * if there is nothing in either.
     */
    explicit operator bool() const
    {
        return !empty();
    }

    /**
     * @brief Reset this instance.
     *
     * Clear anything in data and postfix.
     */
    void clear()
    {
        this->data.clear();
        this->postfix.clear();
    }

    /**
     * @brief Find a string of characters in this mapped name.
     *
     * Find a string of characters in this mapped name, searching data
     * followed by postfix as one string.
     *
     * @param[in] searchTarget The bytes to search for.
     * @param[in] startPosition A byte offset to start the search at.
     *
     * @return The position of the target in this instance, or -1 if the target
     * is not found.
     */
    int find(Base::BytesView searchTarget, int startPosition = 0) const
    {
        if (startPosition < 0) {
            startPosition = 0;
        }
        const std::size_t dataSize = this->data.size();
        if (static_cast<std::size_t>(startPosition) < dataSize) {
            const std::size_t found = Base::findBytes(
                this->data.view(), searchTarget, static_cast<std::size_t>(startPosition));
            if (found != Base::bytesNpos) {
                return static_cast<int>(found);
            }
            // A match starting in data and ending in postfix comes before any in postfix.
            const int dataEnd = static_cast<int>(dataSize);
            const int firstAcross = dataEnd - static_cast<int>(searchTarget.size()) + 1;
            for (int position = std::max(startPosition, firstAcross); position < dataEnd;
                 ++position) {
                if (matchesAcrossPostfix(searchTarget, position)) {
                    return position;
                }
            }
            startPosition = 0;
        }
        else {
            startPosition -= static_cast<int>(dataSize);
        }
        const std::size_t found = Base::findBytes(
            this->postfix.view(), searchTarget, static_cast<std::size_t>(startPosition));
        if (found == Base::bytesNpos) {
            return -1;
        }
        return static_cast<int>(found + dataSize);
    }

    /// @copydoc find(Base::BytesView,int) const
    int find(std::string_view text, int startPosition = 0) const
    {
        return find(Base::asBytes(text), startPosition);
    }

    /**
     * @brief Reverse find a string of characters in this mapped name.
     *
     * Find a string of characters in this mapped name, starting at the back of
     * postfix and proceeding in reverse through the data, searching them as
     * one string.
     *
     * @param[in] searchTarget The bytes to search for.
     *
     * @param[in] startPosition A byte offset to start the search at. Negative
     * numbers are supported and count back from the end of the concatenated
     * data.
     *
     * @return The position of the target in this instance, or -1 if the target
     * is not found.
     */
    int rfind(Base::BytesView searchTarget, int startPosition = -1) const
    {
        const int totalSize = this->size();
        if (searchTarget.empty()) {
            if (startPosition < 0) {
                return totalSize;
            }
            return std::min(startPosition, totalSize);
        }

        if (totalSize == 0) {
            return -1;
        }

        if (startPosition < 0) {
            startPosition = totalSize + startPosition;
        }
        if (startPosition >= totalSize) {
            startPosition = totalSize - 1;
        }
        if (startPosition < 0) {
            return -1;
        }

        // Matches in postfix come last, then those starting in data and ending
        // in postfix, then those entirely in data.
        const int dataSize = static_cast<int>(this->data.size());
        if (startPosition >= dataSize) {
            const auto from = static_cast<std::size_t>(startPosition - dataSize);
            const std::size_t found = Base::rfindBytes(this->postfix.view(), searchTarget, from);
            if (found != Base::bytesNpos) {
                return static_cast<int>(found) + dataSize;
            }
        }
        const int lastInData = std::min(startPosition, dataSize - 1);
        for (int position = lastInData;
             position > dataSize - static_cast<int>(searchTarget.size()) && position >= 0;
             --position) {
            if (matchesAcrossPostfix(searchTarget, position)) {
                return position;
            }
        }
        if (lastInData < 0) {
            return -1;
        }
        const std::size_t found =
            Base::rfindBytes(this->data.view(), searchTarget, static_cast<std::size_t>(lastInData));
        if (found == Base::bytesNpos) {
            return -1;
        }
        return static_cast<int>(found);
    }

    /// @copydoc rfind(Base::BytesView,int) const
    int rfind(std::string_view text, int startPosition = -1) const
    {
        return rfind(Base::asBytes(text), startPosition);
    }

    /**
     * @brief Check if this mapped name ends with the search target.
     *
     * Data followed by postfix is matched as one string.
     *
     * @param[in] searchTarget The bytes to search for at the end of this mapped name.
     *
     * @return true if this MappedName ends with the search target.
     */
    bool endsWith(Base::BytesView searchTarget) const
    {
        if (searchTarget.size() > static_cast<std::size_t>(size())) {
            return false;
        }
        if (this->postfix.size() >= searchTarget.size()) {
            return Base::endsWithBytes(this->postfix.view(), searchTarget);
        }
        if (this->postfix.empty()) {
            return Base::endsWithBytes(this->data.view(), searchTarget);
        }
        return matchesAcrossPostfix(searchTarget, size() - static_cast<int>(searchTarget.size()));
    }

    /// @copydoc endsWith(Base::BytesView) const
    bool endsWith(std::string_view text) const
    {
        return endsWith(Base::asBytes(text));
    }

    /**
     * @brief Check if this mapped name starts with the search target.
     *
     * Data followed by postfix is matched as one string.
     *
     * @param[in] searchTarget The search target to match.
     * @param[in] offset An offset to perform the match at.
     *
     * @return True if this MappedName begins with the target bytes.
     */
    bool startsWith(Base::BytesView searchTarget, int offset = 0) const
    {
        if (offset < 0) {
            offset = 0;
        }
        if (offset > size() || searchTarget.size() > static_cast<std::size_t>(size() - offset)) {
            return false;
        }
        if ((offset != 0) || (!this->data.empty() && this->data.size() < searchTarget.size())) {
            return Base::equalBytes(
                toRawBytes(offset, static_cast<int>(searchTarget.size())).view(), searchTarget);
        }
        if (!this->data.empty()) {
            return Base::startsWithBytes(this->data.view(), searchTarget);
        }
        return Base::startsWithBytes(this->postfix.view(), searchTarget);
    }

    /// @copydoc startsWith(Base::BytesView,int) const
    bool startsWith(std::string_view text, int offset = 0) const
    {
        return startsWith(Base::asBytes(text), offset);
    }

    /**
     * @brief Extract information from an encoded element name.
     *
     * Extract tagOut and other information from an encoded element name.
     *
     * @param[out] tagOut: optional pointer to receive the extracted tagOut
     * @param[out] lenOut: optional pointer to receive the length field after
     * the tagOut field.  This gives the length of the previous hashed element
     * name starting from the beginning of the give element name.
     * @param[out] postfixOut: optional pointer to receive the postfixOut
     * starting at the found tagOut field.
     * @param[out] typeOut: optional pointer to receive the element typeOut character
     * @param[in] negative: return negative tagOut as it is. If disabled, then
     * always return positive tagOut. Negative tagOut is sometimes used for
     * element disambiguation.
     * @param[in] recursive: recursively find the last non-zero tagOut
     *
     * @return Return the end position of the tagOut field, or return -1 if not
     * found.
     */
    int findTagInElementName(long* tagOut = nullptr,
                             int* lenOut = nullptr,
                             std::string* postfixOut = nullptr,
                             char* typeOut = nullptr,
                             bool negative = false,
                             bool recursive = true) const;

private:
    /// Whether @p text occurs at @p position, starting in data and ending in postfix.
    bool matchesAcrossPostfix(Base::BytesView text, int position) const
    {
        const Base::BytesView dataView = this->data.view();
        const Base::BytesView postfixView = this->postfix.view();
        const auto inData = dataView.size() - static_cast<std::size_t>(position);
        return inData < text.size() && text.size() - inData <= postfixView.size()
            && Base::equalBytes(dataView.subspan(static_cast<std::size_t>(position)),
                                text.first(inData))
            && Base::startsWithBytes(postfixView, text.subspan(inData));
    }

public:
    // we use a static here for caching reasons.
    static DecodedMappedName& getDecodedMappedName(const std::string& mappedNameString);

    DecodedMappedName& getDecodedMappedName();

    static std::string escapeString(const std::string& stringToEscape);

    static DecodedMappedSection makeDecodedSection(
        const std::vector<std::string>& referenceIDs = {},
        const std::vector<std::string>& linkedNames = {},
        const std::string& iterationTag = "0",
        const char* opCode = "MKR",
        const std::string& index = "0",
        const char& elementType = 'E',
        const std::string& duplicateCount = "0",
        const std::vector<std::string>& mapperFlags = {},
        const std::vector<std::string>& connectedElements = {}
    );

    static DecodedMappedSection makeDecodedSection(
        const std::vector<std::string>& referenceIDs = {},
        const std::vector<MappedName>& linkedNames = {},
        const long& iterationTag = 0,
        const char* opCode = "MKR",
        const int& index = 0,
        const char& elementType = 'E',
        const int& duplicateCount = 0,
        const std::vector<std::string>& mapperFlags = {},
        const std::vector<MappedName>& connectedElements = {}
    );

    static std::string makeEncodedSection(
        const std::vector<std::string>& referenceIDs = {},
        const std::vector<MappedName>& linkedNames = {},
        const int&  iterationTag = 0,
        const char* opCode = "MKR",
        const int& index = 0,
        const char& elementType = 'E',
        const int& duplicateCount = 0,
        const std::vector<std::string>& mapperFlags = {},
        const std::vector<MappedName>& connectedElements = {}
    );
    
    static std::string makeEncodedSection(
        const std::vector<std::string>& referenceIDs = {},
        const std::vector<MappedName>& linkedNames = {},
        const std::string& iterationTag = "0",
        const char* opCode = "MKR",
        const std::string& index = "0",
        const char& elementType = 'E',
        const std::string& duplicateCount = "0",
        const std::vector<std::string>& mapperFlags = {},
        const std::vector<MappedName>& connectedElements = {}
    );

    static std::string makeEncodedSection(
        const std::vector<std::string>& referenceIDs = {},
        const std::vector<std::string>& linkedNames = {},
        const std::string& iterationTag = "0",
        const char* opCode = "MKR",
        const std::string& index = "0",
        const char& elementType = 'E',
        const std::string& duplicateCount = "0",
        const std::vector<std::string>& mapperFlags = {},
        const std::vector<std::string>& connectedElements = {}
    );

    static MappedName fromEncodedMappedSection(
        const std::string& section,
        const std::string& ownerTag = Data::EMPTY_VALUE
    );

    static MappedName fromDecodedMappedSection(
        const DecodedMappedSection& section,
        const std::string& ownerTag = Data::EMPTY_VALUE
    );

    static std::string makeEncodedName(
        const std::string& section,
        const std::string& ownerTag = Data::EMPTY_VALUE
    );

    static std::string makeEncodedName(const DecodedMappedName& name);

    static MappedName fromDecodedMappedName(const DecodedMappedName& name);

    static std::string makeEncodedSection(const DecodedMappedSection& decodedSection);

    static MappedName makeUnmappedName(
        const std::vector<std::string>& indexedNames = {},
        const long& iterationTag = 0,
        const long& ownerTag = 0,
        const char* opCode = "MKR",
        const char& elementType = 'E'
    );

    /// This method splices a V2 name by the provided section and sub-section indexes.
    /// Inputting a number less than 0 into `sectionIndex` will cause a wrap-around
    /// (e.g. `-1` will select the last section of a name)
    void spliceNameBySubSections(
        int sectionIndex,
        int subSectionIndex,
        std::string* beforeSubSectionString,
        std::string* subSectionDataString,
        std::string* afterSubSectionString
    ) const;

    /// This method splices a V2 name by the provided section and sub-section indexes.
    /// Inputting a number less than 0 into `sectionIndex` will cause a wrap-around
    /// (e.g. `-1` will select the last section of a name)
    void spliceNameBySubSections(
        int sectionIndex,
        int subSectionIndex,
        Base::BytesView* dataBeforeSubSectionString,
        Base::BytesView* postfixBeforeSubSectionString,
        Base::BytesView* subSectionString,
        Base::BytesView* dataAfterSubSectionString,
        Base::BytesView* postfixAfterSubSectionString
    ) const;

    /// This method sets the data of a sub-section. Only use this with V2 names.
    /// 'sectionIndex' is needed to determine where to find the `subSectionIndex`.
    /// Inputting a number less than 0 into `sectionIndex` will cause a wrap-around
    /// (e.g. `-1` will select the last section of a name)
    void setSubSectionData(
        int sectionIndex,
        int subSectionIndex,
        const std::string& newData
    );

    /// This method sets the owner tag of a V2 name.
    void setOwnerTag(
        const std::string& newTag
    );

    /// This method gets the owner tag of a V2 name.
    std::string getOwnerTag() const;

    void setNameBySplicedData(
        const Base::BytesView& dataBeforeSubSectionString,
        const Base::BytesView& postfixBeforeSubSectionString,
        const Base::BytesView& subSectionString,
        const Base::BytesView& dataAfterSubSectionString,
        const Base::BytesView& postfixAfterSubSectionString
    );
    
private:
    Base::ByteBuffer data;
    Base::ByteBuffer postfix;
};

class AppExport MappedNameHasher {
public:
    std::size_t operator()(const MappedName& name) const {
        // not performant :/ ?
        std::size_t seed = 2;

        Base::hash_combine(seed, hashByteBuffer(name.dataBuffer()));
        Base::hash_combine(seed, hashByteBuffer(name.postfixBuffer()));

        return seed;
    };

    std::size_t operator()(const std::vector<MappedName>& names) const {
        std::size_t seed = names.size();

        for (const MappedName& name : names) {
            Base::hash_combine(seed, this->operator()(name));
        }

        return seed;
    };
private:
    static std::size_t hashByteBuffer(const Base::ByteBuffer& buffer) {
        // don't want to use `Base::asStringView(buffer.view())` to avoid unnecessary construction
        return std::hash<std::string_view>{}({reinterpret_cast<const char*>(buffer.data()), buffer.size()});
    }
};

using ElementIDRefs = std::vector<::App::StringIDRef>;

struct MappedNameRef
{
    MappedName name;
    ElementIDRefs sids;
    std::unique_ptr<MappedNameRef> next;

    MappedNameRef() = default;

    ~MappedNameRef() = default;

    MappedNameRef(MappedName name, ElementIDRefs sids = ElementIDRefs())
        : name(std::move(name))
        , sids(std::move(sids))
    {
        compact();
    }

    MappedNameRef(const MappedNameRef& other)
        : name(other.name)
        , sids(other.sids)
    {}

    MappedNameRef(MappedNameRef&& other) noexcept
        : name(std::move(other.name))
        , sids(std::move(other.sids))
        , next(std::move(other.next))
    {}

    MappedNameRef& operator=(const MappedNameRef& other) noexcept
    {
        name = other.name;
        sids = other.sids;
        return *this;
    }

    MappedNameRef& operator=(MappedNameRef&& other) noexcept
    {
        name = std::move(other.name);
        sids = std::move(other.sids);
        next = std::move(other.next);
        return *this;
    }

    explicit operator bool() const
    {
        return !name.empty();
    }

    void append(const MappedName& _name, ElementIDRefs _sids = ElementIDRefs())
    {
        if (!_name) {
            return;
        }
        if (!this->name) {
            this->name = _name;
            this->sids = std::move(_sids);
            compact();
            return;
        }
        std::unique_ptr<MappedNameRef> mappedName(new MappedNameRef(_name, std::move(_sids)));
        if (!this->next) {
            this->next = std::move(mappedName);
        }
        else {
            this->next.swap(mappedName);
            this->next->next = std::move(mappedName);
        }
    }

    void compact()
    {
        if (sids.size() > 1U) {
            std::sort(sids.begin(), sids.end());
            sids.erase(std::unique(sids.begin(), sids.end()), sids.end());
        }
    }

    bool erase(const MappedName& _name)
    {
        if (this->name == _name) {
            this->name.clear();
            this->sids.clear();
            if (this->next) {
                this->name = std::move(this->next->name);
                this->sids = std::move(this->next->sids);
                std::unique_ptr<MappedNameRef> tmp;
                tmp.swap(this->next);
                this->next = std::move(tmp->next);
            }
            return true;
        }

        for (std::unique_ptr<MappedNameRef>* ptr = &this->next; *ptr; ptr = &(*ptr)->next) {
            if ((*ptr)->name == _name) {
                std::unique_ptr<MappedNameRef> tmp;
                tmp.swap(*ptr);
                *ptr = std::move(tmp->next);
                return true;
            }
        }
        return false;
    }

    void clear()
    {
        this->name.clear();
        this->sids.clear();
        this->next.reset();
    }
};


// NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic)


}  // namespace Data
