// SPDX-License-Identifier: LGPL-2.1-or-later
// SPDX-FileCopyrightText: 2020 Zheng Lei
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

#include <cmath>
#include <cstddef>
#include <string_view>
#include <unordered_set>

#include "MappedName.h"

#include <Base/BytesView.h>
#include "Base/ByteBuffer.h"
#include "Base/Console.h"
#include "ElementNamingUtils.h"
#include "IndexedName.h"
#include "StringHasher.h"

#include <boost/iostreams/device/array.hpp>
#include <boost/iostreams/stream.hpp>
#include <unordered_set>


FC_LOG_LEVEL_INIT("MappedName", true, 2);  // NOLINT

namespace Data
{

int MappedName::compare(const MappedName& other) const
{
    ZoneScoped;

    const std::byte* thisArray = data.data();
    bool thisArrayIsConst = true;

    const std::byte* otherArray = other.data.data();
    bool otherArrayIsConst = true;

    int thisArraySize = data.size();
    int otherArraySize = other.data.size();
    int minimumArraySize;
    int comparisonValue;

    while (thisArraySize && otherArraySize) {
        minimumArraySize = std::min(thisArraySize, otherArraySize);
        comparisonValue = std::memcmp(thisArray, otherArray, minimumArraySize);

        if (comparisonValue > 0) {
            return 1;
        } else if (comparisonValue < 0) {
            return -1;
        }

        thisArray += minimumArraySize;
        thisArraySize -= minimumArraySize;

        if (!thisArraySize && thisArrayIsConst) {
            thisArray = postfix.data();
            thisArraySize = postfix.size();
            thisArrayIsConst = false;
        }

        otherArray += minimumArraySize;
        otherArraySize -= minimumArraySize;

        if (!otherArraySize && otherArrayIsConst) {
            otherArray = other.postfix.data();
            otherArraySize = other.postfix.size();
            otherArrayIsConst = false;
        }
    }

    if (thisArraySize < otherArraySize) {
        return -1;
    } else if (thisArraySize > otherArraySize) {
        return 1;
    }

    return 0;
}

void MappedName::compact() const
{
    ZoneScoped;

    auto self = const_cast<MappedName*>(
        this);  // FIXME this is a workaround for a single call in ElementMap::addName()

    self->data.makeOwning();
    self->postfix.makeOwning();
}

DecodedMappedName& MappedName::getDecodedMappedName(const std::string& mappedNameString) {
    ZoneScoped;

    auto it = decodedMappedNameCache.find(mappedNameString);

    if (it == decodedMappedNameCache.end()) {
        std::vector<std::string> stringVectorBuffer;
        DecodedMappedSection section;
        DecodedMappedName name;
        std::string* stringVectorBufferFront;
        std::string emptyValueLocal = Data::EMPTY_VALUE;
        std::string stringBuffer;
        size_t mappedNameStringSize = mappedNameString.size();
        bool updateNameSection = false;
        bool updateNameData = false;
        bool postSection = false;
        int nameDataIndex = 0;
        int subSectionIndex = 0;
        int escapeLevel = 0;

        for (size_t i = 0; i < mappedNameStringSize; i++) {
            const char& currentChar = mappedNameString[i];

            if (escapeLevel == 0) {
                updateNameSection = false;
                updateNameData = false;
                postSection = false;
                
                if (currentChar == Data::SECTION_SUB_DELIMINATOR[0]) {
                    updateNameSection = true;
                } else if (currentChar == Data::NAME_SECTION_DELIMINATOR[0]) {
                    updateNameSection = true;
                    postSection = true;
                } else if (currentChar == Data::NAME_DATA_DELIMINATOR[0]) {
                    updateNameData = true;
                } else if (currentChar == Data::SUB_SECTION_LIST_DELIMINATOR[0]) {
                    stringVectorBuffer.push_back(stringBuffer);
                    stringBuffer.clear();
                    
                    continue;
                } else if ((i + 1) == mappedNameStringSize) {
                    stringBuffer += currentChar;

                    updateNameSection = true;
                    postSection = true;
                }

                if (updateNameData) {
                    if (nameDataIndex == 0) {
                        name.ownerTag = stringBuffer;
                    }

                    stringBuffer.clear();
                    nameDataIndex++;

                    continue;
                } else if (updateNameSection) {
                    nameDataIndex = 1;

                    if (stringBuffer.size() && stringBuffer != emptyValueLocal) {
                        stringVectorBuffer.push_back(stringBuffer);
                    }

                    if (stringVectorBuffer.size()) {
                        stringVectorBufferFront = &stringVectorBuffer.front();
                    } else {
                        stringVectorBufferFront = &emptyValueLocal;
                    }

                    switch (subSectionIndex) {
                        case Data::SECTION_REFERENCE_ID_INDEX:
                            section.referenceIDs = stringVectorBuffer;
                            break;
                        case Data::SECTION_LINKED_NAME_INDEX:
                            section.linkedNames = stringVectorBuffer;
                            break;
                        case Data::SECTION_ITERATION_TAG_INDEX:
                            section.iterationTag = *stringVectorBufferFront;
                            break;
                        case Data::SECTION_OPCODE_INDEX:
                            section.opCode = *stringVectorBufferFront;
                            break;
                        case Data::SECTION_INDEX_NUM_INDEX:
                            section.index = *stringVectorBufferFront;
                            break;
                        case Data::SECTION_ELEMENT_TYPE_INDEX:
                            section.elementType = stringVectorBufferFront->front();
                            break;
                        case Data::SECTION_DUPLICATE_COUNT_INDEX:
                            section.duplicateCount = *stringVectorBufferFront;
                            break;
                        case Data::SECTION_MAPPER_FLAGS_INDEX:
                            section.mapperFlags = stringVectorBuffer;
                            break;
                        case Data::SECTION_CONNECTED_ELEMENTS_INDEX:
                            section.connectedElements = stringVectorBuffer;
                            break;
                    }
                    
                    stringVectorBufferFront = nullptr;
                    stringVectorBuffer.clear();
                    stringBuffer.clear();

                    if (postSection) {
                        name.sections.push_back(section);
                        subSectionIndex = 0;
                    } else {
                        subSectionIndex++;
                    }

                    continue;
                }
            }

            if (currentChar == Data::SUB_SECTION_ESCAPE_CHAR[0]) {
                if (++escapeLevel == 1) {
                    continue;
                }
            } else {
                escapeLevel = 0;
            }

            stringBuffer += currentChar;
        }

        auto emplacedCacheIterator = decodedMappedNameCache.try_emplace(mappedNameString, name);

        return emplacedCacheIterator.first->second;
    } else {
        return it->second;
    }
}

DecodedMappedName& MappedName::getDecodedMappedName() {
    ZoneScoped;

    return MappedName::getDecodedMappedName(toString());
}

std::string MappedName::escapeString(const std::string& stringToEscape) {
    ZoneScoped;

    std::stringstream ss;
    std::unordered_set<char> charsToEscape {
        Data::NAME_SECTION_DELIMINATOR[0],
        Data::SECTION_SUB_DELIMINATOR[0],
        Data::SUB_SECTION_LIST_DELIMINATOR[0],
        Data::NAME_DATA_DELIMINATOR[0]
    };

    for (size_t i = 0; i < stringToEscape.size(); i++) {
        char currentChar = stringToEscape[i];

        if (charsToEscape.contains(currentChar)) {
            ss << Data::SUB_SECTION_ESCAPE_CHAR;
        }

        ss << currentChar;
    }

    return ss.str();
}


DecodedMappedSection MappedName::makeDecodedSection(
    const std::vector<std::string>& referenceIDs,
    const std::vector<std::string>& linkedNames,
    const std::string& iterationTag,
    const char* opCode,
    const std::string& index,
    const char& elementType,
    const std::string& duplicateCount,
    const std::vector<std::string>& mapperFlags,
    const std::vector<std::string>& connectedElements
)
{
    ZoneScoped;
    Data::DecodedMappedSection section;

    section.referenceIDs = referenceIDs;
    section.linkedNames = linkedNames;
    section.iterationTag = iterationTag;

    if (opCode != nullptr && strlen(opCode)) {
        section.opCode = opCode;
    } else {
        section.opCode = "MKR";
    }

    section.index = index;
    section.elementType = elementType;
    section.duplicateCount = duplicateCount;
    section.mapperFlags = mapperFlags;
    section.connectedElements = connectedElements;

    return section;
}

DecodedMappedSection MappedName::makeDecodedSection(
    const std::vector<std::string>& referenceIDs,
    const std::vector<MappedName>& linkedNames,
    const long& iterationTag,
    const char* opCode,
    const int& index,
    const char& elementType,
    const int& duplicateCount,
    const std::vector<std::string>& mapperFlags,
    const std::vector<MappedName>& connectedElements
)
{
    ZoneScoped;

    std::vector<std::string> formattedLinkedNames { };
    std::vector<std::string> formattedConnectedElements { };

    for (const MappedName& name : linkedNames) {
        if (name) {
            formattedLinkedNames.push_back(name.toString());
        }
    }

    for (const MappedName& name : connectedElements) {
        if (name) {
            formattedConnectedElements.push_back(name.toString());
        }
    }

    return MappedName::makeDecodedSection(
        referenceIDs,
        formattedLinkedNames,
        std::to_string(iterationTag),
        opCode,
        std::to_string(index),
        elementType,
        std::to_string(duplicateCount),
        mapperFlags,
        formattedConnectedElements
    );
}

// IMPORTANT: make sure the placement of the sub-sections in the return
// string matches what is described in ElementNamingUtils.h
std::string MappedName::makeEncodedSection(
    const std::vector<std::string>& referenceIDs,
    const std::vector<MappedName>& linkedNames,
    const int& iterationTag,
    const char* opCode,
    const int& index,
    const char& elementType,
    const int& duplicateCount,
    const std::vector<std::string>& mapperFlags,
    const std::vector<MappedName>& connectedElements
)
{
    ZoneScoped;

    return MappedName::makeEncodedSection(
        referenceIDs,
        linkedNames,
        std::to_string(iterationTag),
        opCode,
        std::to_string(index),
        elementType,
        std::to_string(duplicateCount),
        mapperFlags,
        connectedElements
    );
}

// IMPORTANT: make sure the placement of the sub-sections in the return
// string matches what is described in ElementNamingUtils.h
std::string MappedName::makeEncodedSection(
    const std::vector<std::string>& referenceIDs,
    const std::vector<MappedName>& linkedNames,
    const std::string& iterationTag,
    const char* opCode,
    const std::string& index,
    const char& elementType,
    const std::string& duplicateCount,
    const std::vector<std::string>& mapperFlags,
    const std::vector<MappedName>& connectedElements
)
{
    ZoneScoped;

    std::vector<std::string> formattedLinkedNames { };
    std::vector<std::string> formattedConnectedElements { };

    for (const MappedName& name : linkedNames) {
        if (name) {
            formattedLinkedNames.push_back(name.toString());
        }
    }

    for (const MappedName& name : connectedElements) {
        if (name) {
            formattedConnectedElements.push_back(name.toString());
        }
    }

    return MappedName::makeEncodedSection(
        referenceIDs,
        formattedLinkedNames,
        iterationTag,
        opCode,
        index,
        elementType,
        duplicateCount,
        mapperFlags,
        formattedConnectedElements
    );
}

// IMPORTANT: make sure the placement of the sub-sections in the return
// string matches what is described in ElementNamingUtils.h
std::string MappedName::makeEncodedSection(
    const std::vector<std::string>& referenceIDs,
    const std::vector<std::string>& linkedNames,
    const std::string& iterationTag,
    const char* opCode,
    const std::string& index,
    const char& elementType,
    const std::string& duplicateCount,
    const std::vector<std::string>& mapperFlags,
    const std::vector<std::string>& connectedElements
)
{
    ZoneScoped;

    std::string sectionString;
    std::string opCodeString = (opCode == nullptr || strlen(opCode) == 0) ? "MKR" : opCode;

    if (referenceIDs.empty()) {
        sectionString += Data::EMPTY_VALUE;
    } else {
        for (size_t i = 0; i < referenceIDs.size(); i++) {
            if (i != 0) {
                sectionString += Data::SUB_SECTION_LIST_DELIMINATOR;
            }

            sectionString += referenceIDs[i];
        }
    }

    sectionString += Data::SECTION_SUB_DELIMINATOR;

    if (linkedNames.empty()) {
        sectionString += Data::EMPTY_VALUE;
    } else {
        for (size_t i = 0; i < linkedNames.size(); i++) {
            if (i != 0) {
                sectionString += Data::SUB_SECTION_LIST_DELIMINATOR;
            }

            sectionString += MappedName::escapeString(linkedNames[i]);
        }
    }

    sectionString += (
          Data::SECTION_SUB_DELIMINATOR
        + iterationTag
        + Data::SECTION_SUB_DELIMINATOR
        + opCodeString
        + Data::SECTION_SUB_DELIMINATOR
        + index
        + Data::SECTION_SUB_DELIMINATOR
        + elementType
        + Data::SECTION_SUB_DELIMINATOR
        + duplicateCount
        + Data::SECTION_SUB_DELIMINATOR
    );

    if (mapperFlags.empty()) {
        sectionString += Data::EMPTY_VALUE;
    } else {
        for (size_t i = 0; i < mapperFlags.size(); i++) {
            if (i != 0) {
                sectionString += Data::SUB_SECTION_LIST_DELIMINATOR;
            }

            sectionString += mapperFlags[i];
        }
    }
    
    sectionString += Data::SECTION_SUB_DELIMINATOR;

    if (connectedElements.empty()) {
        sectionString += Data::EMPTY_VALUE;
    } else {
        for (size_t i = 0; i < connectedElements.size(); i++) {
            if (i != 0) {
                sectionString += Data::SUB_SECTION_LIST_DELIMINATOR;
            }

            sectionString += MappedName::escapeString(connectedElements[i]);
        }
    }
    
    return sectionString;
}

std::string MappedName::makeEncodedSection(const DecodedMappedSection& decodedSection)
{
    ZoneScoped;

    return MappedName::makeEncodedSection(
        decodedSection.referenceIDs,
        decodedSection.linkedNames,
        decodedSection.iterationTag,
        decodedSection.opCode.c_str(),
        decodedSection.index,
        decodedSection.elementType,
        decodedSection.duplicateCount,
        decodedSection.mapperFlags,
        decodedSection.connectedElements
    );
}

MappedName MappedName::fromEncodedMappedSection(
    const std::string& section,
    const std::string& ownerTag
)
{
    return MappedName(
        MappedName::makeEncodedName(section, ownerTag)
    );
}

MappedName MappedName::fromDecodedMappedSection(
    const DecodedMappedSection& section,
    const std::string& ownerTag
)
{
    return MappedName::fromEncodedMappedSection(
        MappedName::makeEncodedSection(section),
        ownerTag
    );
}

std::string MappedName::makeEncodedName(
    const std::string& section,
    const std::string& ownerTag
)
{
    std::string encodedName = ownerTag;

    encodedName += Data::NAME_DATA_DELIMINATOR;
    encodedName += section;

    return encodedName;
}

MappedName MappedName::fromDecodedMappedName(const DecodedMappedName& name) {
    ZoneScoped;

    return MappedName(makeEncodedName(name));
}

std::string MappedName::makeEncodedName(const DecodedMappedName& name) {
    ZoneScoped;

    std::string newNameString = name.ownerTag;

    newNameString += Data::NAME_DATA_DELIMINATOR;

    for (size_t i = 0; i < name.sections.size(); ++i) {
        newNameString += MappedName::makeEncodedSection(name.sections[i]);

        if ((i + 1) < name.sections.size()) {
            newNameString += Data::NAME_SECTION_DELIMINATOR;
        }
    }

    return newNameString;
}

MappedName MappedName::makeUnmappedName(
    const std::vector<std::string>& indexedNames,
    const long& iterationTag,
    const long& ownerTag,
    const char* opCode,
    const char& elementType
) 
{
    ZoneScoped;

    return {
        MappedName::fromEncodedMappedSection(
            MappedName::makeEncodedSection(
                indexedNames,
                {},
                iterationTag,
                opCode,
                0,
                elementType,
                0,
                {Data::MAPPER_FLAG_INDEX, Data::MAPPER_FLAG_SOURCE}
            ),
            std::to_string(ownerTag)
        )
    };
}

void MappedName::spliceNameBySubSections(
    int sectionIndex,
    int subSectionIndex,
    std::string* beforeSubSectionString,
    std::string* subSectionString,
    std::string* afterSubSectionString
) const
{
    ZoneScoped;
    
    // subSectionData can safely be `nullptr`.
    if (!beforeSubSectionString || !afterSubSectionString) {
        return;
    }

    Base::BytesView dataBeforeSubSectionStringArray;
    Base::BytesView postfixBeforeSubSectionStringArray;
    Base::BytesView subSectionStringArray;
    Base::BytesView dataAfterSubSectionStringArray;
    Base::BytesView postfixAfterSubSectionStringArray;

    spliceNameBySubSections(
        sectionIndex,
        subSectionIndex,
        &dataBeforeSubSectionStringArray,
        &postfixBeforeSubSectionStringArray,
        &subSectionStringArray,
        &dataAfterSubSectionStringArray,
        &postfixAfterSubSectionStringArray
    );

    size_t dataBeforeSubSectionStringArraySize = dataBeforeSubSectionStringArray.size();
    size_t postfixBeforeSubSectionStringArraySize = postfixBeforeSubSectionStringArray.size();
    size_t subSectionStringArraySize = subSectionStringArray.size();
    size_t dataAfterSubSectionStringArraySize = dataAfterSubSectionStringArray.size();
    size_t postfixAfterSubSectionStringArraySize = postfixAfterSubSectionStringArray.size();

    if (dataBeforeSubSectionStringArraySize) {
        *beforeSubSectionString = std::string_view{
            reinterpret_cast<const char*>(dataBeforeSubSectionStringArray.data()),
            dataBeforeSubSectionStringArraySize
        };
    }

    if (postfixBeforeSubSectionStringArraySize) {
        *beforeSubSectionString = std::string_view{
            reinterpret_cast<const char*>(postfixBeforeSubSectionStringArray.data()),
            postfixBeforeSubSectionStringArraySize
        };
    }

    if (subSectionString != nullptr && subSectionStringArraySize) {
        *subSectionString = std::string_view{
            reinterpret_cast<const char*>(subSectionStringArray.data()),
            subSectionStringArraySize
        };
    }
    
    if (dataAfterSubSectionStringArraySize) {
        *afterSubSectionString = std::string_view{
            reinterpret_cast<const char*>(dataAfterSubSectionStringArray.data()),
            dataAfterSubSectionStringArraySize
        };
    }

    if (postfixAfterSubSectionStringArraySize) {
        *afterSubSectionString = std::string_view{
            reinterpret_cast<const char*>(postfixAfterSubSectionStringArray.data()),
            postfixAfterSubSectionStringArraySize
        };
    }
}

void MappedName::spliceNameBySubSections(
    int sectionIndex,
    int subSectionIndex,
    Base::BytesView* dataBeforeSubSectionString,
    Base::BytesView* postfixBeforeSubSectionString,
    Base::BytesView* subSectionString,
    Base::BytesView* dataAfterSubSectionString,
    Base::BytesView* postfixAfterSubSectionString
) const
{
    ZoneScoped;
    
    // subSectionString can safely be `nullptr`.
    if (!dataBeforeSubSectionString 
        || !postfixBeforeSubSectionString
        || !dataAfterSubSectionString
        || !postfixAfterSubSectionString)
    {
        return;
    }

    const std::byte* dataBeforeSubSectionBytes = data.data();
    const std::byte* postfixBeforeSubSectionBytes = postfix.data();

    size_t dataBeforeSubSectionSize = data.size();
    size_t postfixBeforeSubSectionSize = postfix.size();
    int subSectionReverseIndex;

    if (sectionIndex < 0) {
        subSectionReverseIndex = (-sectionIndex - 1) * Data::SECTION_SIZE;
    } else {
        const char* currentArray = reinterpret_cast<const char*>(data.data());
        size_t numberOfSections = 1;
        size_t combinedSize = dataBeforeSubSectionSize + postfixBeforeSubSectionSize;
        bool isEscaped = false;

        for (size_t characterIdx = 0; characterIdx < combinedSize; characterIdx++) {
            if (characterIdx == dataBeforeSubSectionSize) {
                currentArray = reinterpret_cast<const char*>(postfix.data());
            }

            if (!isEscaped && currentArray[0] == Data::NAME_SECTION_DELIMINATOR[0]) {
                numberOfSections++;
            }

            isEscaped = currentArray[0] == Data::SUB_SECTION_ESCAPE_CHAR[0];
            currentArray++;
        }

        subSectionReverseIndex = (numberOfSections - sectionIndex - 1) * Data::SECTION_SIZE;
    }

    subSectionReverseIndex += Data::SECTION_SIZE - subSectionIndex - 1;
    int currentSubSectionIndex = 0;

    const char* currentBeforeSubSectionBytes = reinterpret_cast<const char*>(postfixBeforeSubSectionBytes);
    bool usingPostfix = true;
    size_t subSectionSize = 0;
    size_t currentSize = postfixBeforeSubSectionSize;

    // stop the loop before reaching the very first character of the name
    for (int characterIdx = (dataBeforeSubSectionSize + postfixBeforeSubSectionSize); characterIdx-- > 1;) {
        if (usingPostfix && currentSize == 0) {
            usingPostfix = false;
            currentSize = dataBeforeSubSectionSize;
            currentBeforeSubSectionBytes = reinterpret_cast<const char*>(dataBeforeSubSectionBytes);
        }

        char currentCharacter = currentBeforeSubSectionBytes[currentSize];

        if ((currentCharacter == Data::SECTION_SUB_DELIMINATOR[0] || currentCharacter == Data::NAME_SECTION_DELIMINATOR[0])
            && currentBeforeSubSectionBytes[currentSize - 1] != Data::SUB_SECTION_ESCAPE_CHAR[0])
        {
            if (currentSubSectionIndex++ == subSectionReverseIndex) {
                if (subSectionString) {
                    *subSectionString = {
                        reinterpret_cast<const std::byte*>(currentBeforeSubSectionBytes + currentSize + 1),
                        subSectionSize
                    };
                }

                if (usingPostfix) {
                    *dataBeforeSubSectionString = {
                        dataBeforeSubSectionBytes,
                        dataBeforeSubSectionSize
                    };

                    *postfixBeforeSubSectionString = {
                        reinterpret_cast<const std::byte*>(currentBeforeSubSectionBytes),
                        currentSize + 1
                    };
                } else {
                    *dataBeforeSubSectionString = {
                        reinterpret_cast<const std::byte*>(currentBeforeSubSectionBytes),
                        currentSize + 1
                    };

                    *postfixBeforeSubSectionString = {};
                }

                break;
            } else if (currentSubSectionIndex == subSectionReverseIndex) {
                if (usingPostfix) {
                    *dataAfterSubSectionString = {};

                    *postfixAfterSubSectionString = {
                        reinterpret_cast<const std::byte*>(currentBeforeSubSectionBytes + currentSize),
                        postfixBeforeSubSectionSize - currentSize
                    };
                } else {
                    *dataAfterSubSectionString = {
                        reinterpret_cast<const std::byte*>(currentBeforeSubSectionBytes + currentSize),
                        dataBeforeSubSectionSize - currentSize
                    };

                    *postfixAfterSubSectionString = {
                        postfixBeforeSubSectionBytes,
                        postfixBeforeSubSectionSize
                    };
                }

                continue;
            }
        }

        if (currentSubSectionIndex == subSectionReverseIndex) {
            subSectionSize++;
        }

        currentSize--;
    }
}

void MappedName::setNameBySplicedData(
    const Base::BytesView& dataBeforeSubSectionString,
    const Base::BytesView& postfixBeforeSubSectionString,
    const Base::BytesView& subSectionString,
    const Base::BytesView& dataAfterSubSectionString,
    const Base::BytesView& postfixAfterSubSectionString
)
{
    data = Base::ByteBuffer::borrow(dataBeforeSubSectionString);

    if (dataAfterSubSectionString.size()) {
        data.append(subSectionString);
        data.append(dataAfterSubSectionString);
        postfix = Base::ByteBuffer::borrow(postfixAfterSubSectionString);
    } else {
        postfix = Base::ByteBuffer::borrow(postfixBeforeSubSectionString);
        if (postfixBeforeSubSectionString.size()) {
            postfix.append(subSectionString);
            postfix.append(postfixAfterSubSectionString);
        }
    }
}

void MappedName::setSubSectionData(
    int sectionIndex,
    int subSectionIndex,
    const std::string& newData
)
{
    Base::BytesView dataBeforeSubSectionString;
    Base::BytesView postfixBeforeSubSectionString;
    Base::BytesView dataAfterSubSectionString;
    Base::BytesView postfixAfterSubSectionString;

    spliceNameBySubSections(
        sectionIndex,
        subSectionIndex,
        &dataBeforeSubSectionString,
        &postfixBeforeSubSectionString,
        nullptr,
        &dataAfterSubSectionString,
        &postfixAfterSubSectionString
    );

    setNameBySplicedData(
        dataBeforeSubSectionString,
        postfixBeforeSubSectionString,
        {reinterpret_cast<const std::byte*>(newData.c_str()), newData.size()},
        dataAfterSubSectionString,
        postfixAfterSubSectionString
    );
}

/// This method sets the owner tag of a V2 name.
void MappedName::setOwnerTag(const std::string& newTag)
{
    const char* dataConstString = reinterpret_cast<const char*>(data.data());
    std::string newDataString {newTag};
    size_t dataSize = data.size();

    while (dataSize) {
        const char& character = *dataConstString;

        if (character == Data::NAME_DATA_DELIMINATOR[0]) {
            newDataString.append(dataConstString, dataSize);

            break;
        } else if (character == Data::SECTION_SUB_DELIMINATOR[0]) {
            newDataString.append(Data::NAME_DATA_DELIMINATOR, 1);
            newDataString.append(dataConstString, dataSize);

            break;
        } else if (character == SUB_SECTION_ESCAPE_CHAR[0]) {
            return;;
        }

        dataSize--;
        dataConstString++;
    }

    data = Base::ByteBuffer::copy(Base::asBytes(newDataString));
}

/// This method gets the owner tag of a V2 name.
std::string MappedName::getOwnerTag() const
{
    std::string ownerTag;
    const char* dataString = reinterpret_cast<const char*>(data.data());

    for (size_t characterIdx = 0; characterIdx < data.size(); characterIdx++) {
        const char character = dataString[characterIdx];

        if (character == Data::NAME_DATA_DELIMINATOR[0]) {
            break;
        } else if (character == Data::SECTION_SUB_DELIMINATOR[0]) {
            return {Data::EMPTY_VALUE};
        }

        ownerTag += character;
    }

    return ownerTag;
}

MappedName::MappedName(std::string_view name)
{
    if (name.starts_with(ELEMENT_MAP_PREFIX)) {
        name.remove_prefix(ELEMENT_MAP_PREFIX_SIZE);
    }
    data = Base::ByteBuffer::copy(Base::asBytes(name));
}

int MappedName::findTagInElementName(long* tagOut,
                                     int* lenOut,
                                     std::string* postfixOut,
                                     char* typeOut,
                                     bool negative,
                                     bool recursive) const
{
    ZoneScoped;

    bool hex = true;
    int pos = this->rfind(POSTFIX_TAG);

    // Example name, POSTFIX_TAG == ;:H
    // #94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F
    //                                     ^
    //                                     |
    //                                    pos

    if (pos < 0) {
        pos = this->rfind(POSTFIX_DECIMAL_TAG);
        if (pos < 0) {
            return -1;
        }
        hex = false;
    }
    int offset = pos + (int)POSTFIX_TAG_SIZE;
    long _tag = 0;
    int _len = 0;
    char sep = 0;
    char sep2 = 0;
    char tp = 0;
    char eof = 0;

    // The tag may start in data and continue in postfix, so get it in one piece.
    // It may borrow without a terminating NUL, so never read past size.
    const Base::ByteBuffer tagBytes = this->toRawBytes(offset);
    const char* nameAsChars = reinterpret_cast<const char*>(tagBytes.data());
    int size = static_cast<int>(tagBytes.size());
    if (size <= 0) {
        return -1;
    }

    // check if the number followed by the tagPosfix is negative
    bool isNegative = (nameAsChars[0] == '-');
    if (isNegative) {
        ++nameAsChars;
        --size;
        if (size <= 0) {
            return -1;
        }
    }
    boost::iostreams::stream<boost::iostreams::array_source> iss(nameAsChars, size);
    if (!hex) {
        // no hex is an older version of the encoding scheme
        iss >> _tag >> sep;
    }
    else {
        // The purpose of tagOut postfixOut is to encode one model operation. The
        // 'tagOut' field is used to record the own object ID of that model shape,
        // and the 'lenOut' field indicates the length of the operation codes
        // before the tagOut postfixOut. These fields are in hex. The trailing 'F' is
        // the shape typeOut of this element, 'F' for face, 'E' edge, and 'V' vertex.
        //
        // #94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F
        //                     |              |   ^^ ^^
        //                     |              |   |   |
        //                     ---lenOut = 0x10---  tagOut lenOut

        iss >> std::hex;
        // _tag field can be skipped, if it is 0
        if (nameAsChars[0] == ',' || nameAsChars[0] == ':') {
            iss >> sep;
        }
        else {
            iss >> _tag >> sep;
        }
    }

    if (isNegative) {
        _tag = -_tag;
    }

    if (sep == ':') {
        // ':' is followed by _len field.
        //
        // For decTagPostfix() (i.e. older encoding scheme), this is the length
        // of the string before the entire postfixOut (A postfixOut may contain
        // multiple segments usually separated by ELEMENT_MAP_PREFIX.
        //
        // For newer POSTFIX_TAG, this counts the number of characters that
        // proceeds this tagOut postfixOut segment that forms the op code (see
        // example above).
        //
        // The reason of this change is so that the postfixOut can stay the same
        // regardless of the prefix, which can increase memory efficiency.
        //
        iss >> _len >> sep2 >> tp >> eof;

        // The next separator to look for is either ':' for older tagOut postfixOut, or ','
        if (!hex && sep2 == ':') {
            sep2 = ',';
        }
    }
    else if (hex && sep == ',') {
        // ',' is followed by a single character that indicates the element typeOut.
        iss >> tp >> eof;
        sep = ':';
        sep2 = ',';
    }

    if (_len < 0 || sep != ':' || sep2 != ',' || tp == 0 || eof != 0) {
        return -1;
    }

    if (hex) {
        if (pos - _len < 0) {
            return -1;
        }
        if ((_len != 0) && recursive && (tagOut || lenOut)) {
            // in case of recursive tagOut postfixOut (used by hierarchy element
            // map), look for any embedded tagOut postfixOut
            int next = MappedName::fromRawData(*this, pos - _len, _len).rfind(POSTFIX_TAG);
            if (next >= 0) {
                next += pos - _len;
                // #94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F
                //                     ^               ^
                //                     |               |
                //                    next            pos
                //
                // There maybe other operation codes after this embedded tagOut
                // postfixOut, search for the separator.
                //
                int end {0};
                if (pos == next) {
                    end = -1;
                }
                else {
                    end = MappedName::fromRawData(*this, next + 1, pos - next - 1)
                              .find(ELEMENT_MAP_PREFIX);
                }
                if (end >= 0) {
                    end += next + 1;
                    // #94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F
                    //                            ^
                    //                            |
                    //                           end
                    _len = pos - end;
                    // #94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F
                    //                            |       |
                    //                            -- lenOut --
                }
                else {
                    _len = 0;
                }
            }
        }

        // Now convert the 'lenOut' field back to the length of the remaining name
        //
        // #94;:G0;XTR;:H19:8,F;:H1a,F;BND:-1:0;:H1b:10,F
        // |                         |
        // ----------- lenOut -----------
        _len = pos - _len;
    }
    if (typeOut) {
        *typeOut = tp;
    }
    if (tagOut) {
        if (_tag == 0 && recursive) {
            return MappedName(*this, 0, _len)
                .findTagInElementName(tagOut, lenOut, postfixOut, typeOut, negative);
        }
        if (_tag > 0 || negative) {
            *tagOut = _tag;
        }
        else {
            *tagOut = -_tag;
        }
    }
    if (lenOut) {
        *lenOut = _len;
    }
    if (postfixOut) {
        *postfixOut = this->toString(pos);
    }
    return pos;
}

}  // namespace Data
