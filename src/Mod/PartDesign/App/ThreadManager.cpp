// SPDX-License-Identifier: LGPL-2.1-or-later

/****************************************************************************
 *                                                                          *
 *   Copyright (c) 2026 Caio Venâncio <caio.venancio784@gmail.com>          *
 *                                                                          *
 *   This file is part of FreeCAD.                                          *
 *                                                                          *
 *   FreeCAD is free software: you can redistribute it and/or modify it     *
 *   under the terms of the GNU Lesser General Public License as            *
 *   published by the Free Software Foundation, either version 2.1 of the   *
 *   License, or (at your option) any later version.                        *
 *                                                                          *
 *   FreeCAD is distributed in the hope that it will be useful, but         *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of             *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU       *
 *   Lesser General Public License for more details.                        *
 *                                                                          *
 *   You should have received a copy of the GNU Lesser General Public       *
 *   License along with FreeCAD. If not, see                                *
 *   <https://www.gnu.org/licenses/>.                                       *
 *                                                                          *
 ***************************************************************************/

#include <BRepAdaptor_Curve.hxx>
#include <TopoDS.hxx>
#include <BRepBuilderAPI_Copy.hxx>
#include <BRepTools_WireExplorer.hxx>

#include <App/VarSet.h>
#include <App/Document.h>
#include <Mod/Part/App/Part2DObject.h>
#include <Mod/Spreadsheet/App/Sheet.h>

#include "ThreadManager.h"

using namespace PartDesign;

static constexpr const char* ansiPipeIds[] = {"NPT", "NPSC", "NPTR", "NPSM", "NPSL"};

static constexpr const char* seriesGroups[][4] = {
    {"ISOMetricProfile", "ISOMetricFineProfile", nullptr},
    {"UNC", "UNF", "UNEF", nullptr},
    {"BSW", "BSF", "WhitS", nullptr},
};

ThreadManager::ThreadManager()
{
    emptyDefinition.isPitchSelectable = false;
    emptyDefinition.hasLeftHand = false;
}

bool ThreadManager::isAnsiPipeThread(const std::string& threadType)
{
    return std::find(std::begin(ansiPipeIds), std::end(ansiPipeIds), threadType)
        != std::end(ansiPipeIds);
}

bool ThreadManager::isUnifiedThread(const std::string& threadType, bool includeRType)
{
    if (threadType == "UNC" || threadType == "UNF" || threadType == "UNEF") {
        return true;
    }
    return includeRType && (threadType == "UNRC" || threadType == "UNRF" || threadType == "UNREF");
}

const ThreadDefinition& ThreadManager::checkThreadDefinition(int threadType) const
{
    if (threadType < 0 || static_cast<size_t>(threadType) >= definitions.size()) {
        throw Base::IndexError(QT_TRANSLATE_NOOP("Exception", "Thread type out of range"));
    }
    return definitions[threadType];
}

bool ThreadManager::hasTruncatedDesignation(const std::string& threadType)
{
    return isWhitworthThread(threadType) && threadType != "BSP";
}

std::string ThreadManager::toLower(std::string text)
{
    for (char& ch : text) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

std::string ThreadManager::formatNumber(double value)
{
    std::ostringstream oss;
    oss << std::noshowpoint << value;
    return oss.str();
}

bool ThreadManager::isPositiveFinite(const std::optional<double>& value)
{
    return value && std::isfinite(*value) && *value > 0.0;
}

std::string ThreadManager::formatTrimmedDecimal(double value, int maxDecimals)
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(maxDecimals) << value;
    std::string text = oss.str();
    if (text.find('.') != std::string::npos) {
        text.erase(text.find_last_not_of('0') + 1);
        if (text.back() == '.') {
            text.pop_back();
        }
    }
    return text;
}

std::string ThreadManager::formatThreadsPerInch(double pitch, bool isCustom)
{
    const double tpi = 25.4 / pitch;
    if (isCustom) {
        return formatTrimmedDecimal(tpi, 3);
    }
    for (double step : {1.0, 0.5, 0.25, 0.125}) {
        double candidate = std::round(tpi / step) * step;
        if (candidate <= 0.0 || std::abs(tpi - candidate) / candidate > 0.002) {
            continue;
        }
        long wholeHalves = std::lround(candidate * 2.0);
        if (std::abs(candidate * 2.0 - static_cast<double>(wholeHalves)) > 1e-9) {
            return formatTrimmedDecimal(candidate, 3);
        }
        std::string whole = std::to_string(wholeHalves / 2);
        return wholeHalves % 2 == 0 ? whole : whole + " 1/2";
    }
    return formatTrimmedDecimal(tpi, 3);
}

std::string ThreadManager::formatMixedFraction(double inches)
{
    constexpr long denominator = 64;
    long total = std::lround(inches * denominator);
    long whole = total / denominator;
    long numerator = total % denominator;
    if (numerator == 0) {
        return std::to_string(whole);
    }
    long reducedDenominator = denominator;
    long divisor = std::gcd(numerator, reducedDenominator);
    numerator /= divisor;
    reducedDenominator /= divisor;
    std::string fraction = std::to_string(numerator) + "/" + std::to_string(reducedDenominator);
    return whole > 0 ? std::to_string(whole) + " " + fraction : fraction;
}

double ThreadManager::parseThreadValue(const std::string& rawValue)
{
    char* end = nullptr;
    errno = 0;
    double number = std::strtod(rawValue.c_str(), &end);
    if (errno == 0 && end && end != rawValue.c_str() && std::isfinite(number)) {
        while (*end != '\0' && std::isspace(static_cast<unsigned char>(*end))) {
            ++end;
        }
        if (*end == '\0') {
            return number;
        }
    }
    return 0.0;
}

std::string ThreadManager::filterSpreadsheetText(std::string text, bool lower)
{
    text.erase(std::remove(text.begin(), text.end(), '\''), text.end());
    text.erase(std::remove(text.begin(), text.end(), '\"'), text.end());
    return lower ? toLower(std::move(text)) : text;
}

bool ThreadDefinition::canTruncate() const
{
    return hasTruncatedDefault && truncatedProfile.status == ProfileStatus::Valid
        && !truncatedProfile.wire.isNull();
}

double ThreadDefinition::getTruncationOffset(double pitch) const
{
    return canTruncate() ? -2.0 * truncatedProfile.maxX * pitch : 0.0;
}

bool ThreadDefinition::matchesSeries(size_t row, const std::string& seriesName) const
{
    if (seriesName.empty()) {
        return true;
    }
    return row < series.size() && series[row] == seriesName;
}

bool ThreadManager::isWhitworthThread(const std::string& threadType)
{
    return threadType == "BSP" || threadType == "BSW" || threadType == "BSF"
        || threadType == "WhitS" || threadType == "WhitSDecimal";
}

const ThreadDefinition::Profile* ThreadManager::selectThreadProfile(
    const ThreadDefinition& definition,
    bool isInternalThread,
    bool isTruncated
)
{
    using ProfileStatus = ThreadDefinition::ProfileStatus;
    if (!isInternalThread && isTruncated && definition.canTruncate()) {
        return &definition.truncatedProfile;
    }
    if (!isInternalThread && definition.externalProfile.status == ProfileStatus::Valid
        && !definition.externalProfile.wire.isNull()) {
        return &definition.externalProfile;
    }
    if (definition.profile.status == ProfileStatus::Valid && !definition.profile.wire.isNull()) {
        return &definition.profile;
    }
    return nullptr;
}

// ISO 965-1:2013 ISO general purpose metric screw threads - Tolerances - Part 1
// Table 1 - Fundamentral deviations for internal threads ...
// reproduced in: https://www.accu.co.uk/en/p/134-iso-metric-thread-tolerances [retrieved: 2021-01-11]
const double ThreadManager::ThreadClass_ISOmetric_data[ThreadClass_ISOmetric_data_size_utils][2] = {
    {0.2, 0.017},  {0.25, 0.018}, {0.3, 0.018},  {0.35, 0.019}, {0.4, 0.019},
    {0.45, 0.020}, {0.5, 0.020},  {0.6, 0.021},  {0.7, 0.022},  {0.75, 0.022},
    {0.8, 0.024},  {1.0, 0.026},  {1.25, 0.028}, {1.5, 0.032},  {1.75, 0.034},
    {2.0, 0.038},  {2.5, 0.042},  {3.0, 0.048},  {3.5, 0.053},  {4.0, 0.060},
    {4.5, 0.063},  {5.0, 0.071},  {5.5, 0.075},  {6.0, 0.080},  {8.0, 0.100}
};

const char* ThreadManager::ThreadTypeEnums[] = {
    "None",
    "ISOMetricProfile",
    "ISOMetricFineProfile",
    "UNC",
    "UNF",
    "UNEF",
    "NPT",
    "BSP",
    "BSW",
    "BSF",
    "ISOTyre",
    "NPSM",
    "NPSL",
    "NPTR",
    "NPSC",
    "UNRC",
    "UNRF",
    "UNREF",
    "WhitS",
    "WhitSDecimal",
    nullptr
};

std::vector<std::string> ThreadManager::getThreadTypeEnums() const
{
    std::vector<std::string> threadTypeEnums;
    for (const auto& definition : definitions) {
        threadTypeEnums.push_back(definition.id);
    }

    return threadTypeEnums;
}

std::vector<std::string> ThreadManager::getThreadTypeNameEnums() const
{
    std::vector<std::string> threadTypeNameEnums;
    for (const auto& definition : definitions) {
        threadTypeNameEnums.push_back(definition.name);
    }

    return threadTypeNameEnums;
}

std::vector<double> ThreadManager::getThreadSizeValues(const ThreadDefinition& definition)
{
    size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());
    if (definition.useDesignationAsSize) {
        std::vector<double> diameters;
        diameters.reserve(rowCount);
        for (size_t row = 0; row < rowCount; ++row) {
            diameters.push_back(parseThreadValue(definition.sizes[row]));
        }
        if (diameters.empty()) {
            return {6.0};
        }
        return diameters;
    }

    std::set<double> uniqueDiameters;
    for (size_t row = 0; row < rowCount; ++row) {
        uniqueDiameters.insert(parseThreadValue(definition.sizes[row]));
    }
    if (uniqueDiameters.empty()) {
        return {6.0};
    }

    return {uniqueDiameters.begin(), uniqueDiameters.end()};
}

std::vector<double> ThreadManager::getThreadSizeValues(int threadType) const
{
    return getThreadSizeValues(checkThreadDefinition(threadType));
}

std::vector<std::string> ThreadManager::getThreadSizeLabels(int threadType) const
{
    const auto& definition = checkThreadDefinition(threadType);
    std::vector<double> diameters = getThreadSizeValues(definition);
    size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());

    std::vector<std::string> labels;
    labels.reserve(diameters.size());

    if (definition.useDesignationAsSize) {
        for (size_t row = 0; row < rowCount; ++row) {
            std::string label;
            if (row < definition.designations.size() && !definition.designations[row].empty()) {
                label = definition.designations[row];
            }
            else {
                std::ostringstream oss;
                oss << std::noshowpoint << diameters[row] << " mm";
                label = oss.str();
            }
            labels.push_back(std::move(label));
        }
        return labels;
    }

    for (double diameter : diameters) {
        std::string label;
        if (definition.sizeUnit == "in") {
            for (size_t row = 0; row < rowCount && row < definition.designations.size(); ++row) {
                if (parseThreadValue(definition.sizes[row]) == diameter) {
                    label = definition.designations[row];
                    break;
                }
            }
        }
        if (label.empty()) {
            std::ostringstream oss;
            oss << std::noshowpoint << diameter << " mm";
            label = oss.str();
        }
        labels.push_back(std::move(label));
    }
    return labels;
}

std::optional<double> ThreadManager::estimateKnownMinorDiameter(
    const std::string& threadDefinitionId,
    double majorDiameter,
    double pitch
) const
{
    const double majorRadius = majorDiameter / 2.0;
    double rootRadius;

    if (isWhitworthThread(threadDefinitionId)) {
        double triangleHeight = whitworthTriangleHeightFactor * pitch;
        rootRadius = majorRadius - (2.0 * triangleHeight / 3.0);
    }
    else if (
        threadDefinitionId == "ISOMetricProfile" || threadDefinitionId == "ISOMetricFineProfile"
        || isUnifiedThread(threadDefinitionId, false) || isAnsiPipeThread(threadDefinitionId)
        || threadDefinitionId == "ISOTyre"
    ) {
        double triangleHeight = std::sqrt(3.0) / 2.0 * pitch;
        double profileHeight = 5.0 * triangleHeight / 8.0;
        rootRadius = majorRadius - profileHeight;
    }
    else if (isUnifiedThread(threadDefinitionId)) {
        constexpr double unifiedRoundedRootFactor = 0.59539247;
        rootRadius = majorRadius - unifiedRoundedRootFactor * pitch;
    }
    else {
        return std::nullopt;
    }

    return 2.0 * rootRadius;
}

ThreadManager::ThreadInfo ThreadManager::getThreadInfo(
    int threadType,
    int sizeIndex,
    int pitchIndex,
    const std::string& series,
    const CustomThreadValues& custom
) const
{
    const ThreadDefinition* def = findThreadDefinition(threadType);
    if (!def) {
        return {};
    }
    const auto& definition = *def;

    if ((custom.pitch && !isPositiveFinite(custom.pitch))
        || (custom.size && !isPositiveFinite(custom.size))) {
        return {};
    }
    if (custom.size) {
        if (!custom.pitch) {
            return {};
        }
        return {&definition, std::nullopt, *custom.size, *custom.pitch, true};
    }

    std::vector<double> diameters = getThreadSizeValues(definition);
    if (sizeIndex < 0 || static_cast<size_t>(sizeIndex) >= diameters.size()) {
        return {};
    }
    const double selectedDiameter = diameters[sizeIndex];
    size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());

    if (custom.pitch) {
        for (size_t row = 0; row < rowCount; ++row) {
            if (std::abs(parseThreadValue(definition.sizes[row]) - selectedDiameter)
                < threadDefinitionTolerance) {
                return {&definition, row, selectedDiameter, *custom.pitch, true, sizeIndex};
            }
        }
        return {};
    }

    const auto pitchRows = getThreadPitchRows(threadType, sizeIndex, series);
    if (pitchIndex < 0 || static_cast<size_t>(pitchIndex) >= pitchRows.size()) {
        return {};
    }

    const auto& [selectedPitch, selectedRow] = pitchRows[pitchIndex];
    return {&definition, selectedRow, selectedDiameter, selectedPitch, false, sizeIndex, pitchIndex};
}

double ThreadManager::getMinorDiameterForRow(
    const ThreadDefinition& definition,
    size_t row,
    bool isExternal
) const
{
    if (row >= definition.sizes.size() || row >= definition.pitches.size()) {
        return 0.0;
    }

    return getMinorDiameterForRow(
        definition,
        row,
        parseThreadValue(definition.sizes[row]),
        parseThreadValue(definition.pitches[row]),
        isExternal
    );
}

double ThreadManager::getMinorDiameterForRow(
    const ThreadDefinition& definition,
    size_t row,
    double majorDiameter,
    double pitch,
    bool isExternal
) const
{
    if (row < definition.minorDiameters.size() && !definition.minorDiameters[row].empty()) {
        double minorDiameter = std::abs(parseThreadValue(definition.minorDiameters[row]));
        if (minorDiameter <= Precision::Confusion() || minorDiameter >= majorDiameter) {
            return 0.0;
        }
        return minorDiameter;
    }

    if (majorDiameter <= Precision::Confusion() || pitch <= Precision::Confusion()) {
        return 0.0;
    }

    return computeMinorDiameter(definition, majorDiameter, pitch, isExternal);
}

double ThreadManager::computeMinorDiameter(
    const ThreadDefinition& definition,
    double majorDiameter,
    double pitch,
    bool isExternal
) const
{
    std::optional<double> minorDiameter
        = estimateKnownMinorDiameter(definition.id, majorDiameter, pitch);

    if (!minorDiameter) {
        const ThreadDefinition::Profile* profile = selectThreadProfile(definition, !isExternal, false);

        if (!profile) {
            return 0.0;
        }

        double profileDepth = (profile->maxX - profile->minX) * pitch;
        minorDiameter = majorDiameter - 2.0 * profileDepth;
    }

    if (*minorDiameter <= Precision::Confusion()) {
        return 0.0;
    }

    *minorDiameter += minorDiameterFuseOverlap;
    if (*minorDiameter <= Precision::Confusion() || *minorDiameter >= majorDiameter) {
        return 0.0;
    }

    return *minorDiameter;
}

double ThreadManager::getMinorDiameter(const ThreadInfo& threadInfo, bool isExternal) const
{
    if (!threadInfo.definition) {
        return 0.0;
    }

    double minorDiameter = 0.0;
    const ThreadDefinition& definition = *threadInfo.definition;
    if (threadInfo.row && !threadInfo.hasCustomPitch) {
        minorDiameter = getMinorDiameterForRow(definition, *threadInfo.row, isExternal);
    }
    else {
        size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());
        bool matchedRow = false;
        for (size_t row = 0; row < rowCount; ++row) {
            if (std::abs(parseThreadValue(definition.sizes[row]) - threadInfo.majorDiameter)
                    < threadDefinitionTolerance
                && std::abs(parseThreadValue(definition.pitches[row]) - threadInfo.pitch)
                    < threadDefinitionTolerance) {
                minorDiameter = getMinorDiameterForRow(definition, row, isExternal);
                matchedRow = true;
                break;
            }
        }
        if (!matchedRow) {
            minorDiameter = computeMinorDiameter(
                definition,
                threadInfo.majorDiameter,
                threadInfo.pitch,
                isExternal
            );
        }
    }

    if (minorDiameter <= Precision::Confusion()) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: Invalid minor thread diameter")
        );
    }
    return minorDiameter;
}

double ThreadManager::getMinorDiameter(
    int threadType,
    int size,
    int pitch,
    const std::string& series,
    const CustomThreadValues& custom
) const
{
    ThreadInfo threadInfo = getThreadInfo(threadType, size, pitch, series, custom);
    return getMinorDiameter(threadInfo, true);
}

double ThreadManager::getSupportDiameter(
    const ThreadInfo& threadInfo,
    bool isInternalThread,
    bool isTruncated
) const
{
    if (!threadInfo.definition) {
        throw Base::ValueError(
            QT_TRANSLATE_NOOP("Exception", "Thread error: No thread definition selected")
        );
    }
    if (!isInternalThread) {
        return threadInfo.majorDiameter;
    }
    double offset = isTruncated ? threadInfo.definition->getTruncationOffset(threadInfo.pitch) : 0.0;
    return getMinorDiameter(threadInfo, false) + offset;
}

double ThreadManager::getMajorDiameterForMinor(
    int threadType,
    double supportDiameter,
    double pitch,
    bool isTruncated
) const
{
    if (!std::isfinite(supportDiameter) || !std::isfinite(pitch) || supportDiameter <= 0.0
        || pitch <= 0.0) {
        return supportDiameter;
    }
    const ThreadDefinition* def = findThreadDefinition(threadType);
    if (!def) {
        return supportDiameter;
    }
    const auto& definition = *def;
    const double minorDiameter = supportDiameter
        - (isTruncated ? definition.getTruncationOffset(pitch) : 0.0);
    size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());
    for (size_t row = 0; row < rowCount; ++row) {
        if (std::abs(parseThreadValue(definition.pitches[row]) - pitch) >= threadDefinitionTolerance) {
            continue;
        }
        double rowMinor = getMinorDiameterForRow(definition, row, false);
        if (rowMinor > Precision::Confusion()
            && std::abs(rowMinor - minorDiameter) < Precision::Confusion()) {
            return parseThreadValue(definition.sizes[row]);
        }
    }
    double reference = minorDiameter + 10.0 * pitch;
    double computed = computeMinorDiameter(definition, reference, pitch, false);
    if (computed <= Precision::Confusion()) {
        return supportDiameter;
    }
    double depth = reference - computed;
    return minorDiameter + depth;
}

std::vector<std::pair<double, size_t>> ThreadManager::getThreadPitchRows(
    int threadType,
    int threadDiameter,
    const std::string& series
) const
{
    const auto& definition = checkThreadDefinition(threadType);
    auto diameters = getThreadSizeValues(definition);
    if (threadDiameter < 0 || static_cast<size_t>(threadDiameter) >= diameters.size()) {
        throw Base::IndexError(QT_TRANSLATE_NOOP("Exception", "Thread size out of range"));
    }
    double targetDiameter = diameters[threadDiameter];
    size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());
    if (definition.useDesignationAsSize) {
        const auto row = static_cast<size_t>(threadDiameter);
        if (row < rowCount && definition.matchesSeries(row, series)) {
            return {{parseThreadValue(definition.pitches[row]), row}};
        }
        return {};
    }
    std::vector<std::pair<double, size_t>> rows;
    for (size_t row = 0; row < rowCount; ++row) {
        if (!definition.matchesSeries(row, series)) {
            continue;
        }
        if (std::abs(parseThreadValue(definition.sizes[row]) - targetDiameter)
            < threadDefinitionTolerance) {
            rows.emplace_back(parseThreadValue(definition.pitches[row]), row);
        }
    }
    std::stable_sort(rows.begin(), rows.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.first > rhs.first;
    });
    return rows;
}

std::vector<std::string> ThreadManager::getThreadPitches(
    int threadType,
    int threadDiameter,
    const std::string& series
) const
{
    const auto& definition = checkThreadDefinition(threadType);
    bool threadsPerInch = definition.pitchUnit == "tpi";
    std::vector<std::string> pitches;
    for (const auto& [pitch, row] : getThreadPitchRows(threadType, threadDiameter, series)) {
        if (threadsPerInch) {
            pitches.push_back(formatTrimmedDecimal(25.4 / pitch, 3) + " TPI");
        }
        else {
            std::ostringstream oss;
            oss << std::noshowpoint << definition.pitches[row] << " mm";
            pitches.push_back(oss.str());
        }
    }
    if (pitches.empty()) {
        return {"0.0"};
    }
    return pitches;
}

double ThreadManager::getThreadPitch(
    int threadType,
    int threadDiameter,
    int threadPitch,
    const std::string& series,
    const CustomThreadValues& custom
) const
{
    double pitch = 0.0;
    if (custom.pitch) {
        pitch = *custom.pitch;
    }
    else {
        auto rows = getThreadPitchRows(threadType, threadDiameter, series);
        if (!rows.empty() || threadPitch != 0) {
            if (threadPitch < 0 || static_cast<size_t>(threadPitch) >= rows.size()) {
                return 0.0;
            }
            pitch = rows[threadPitch].first;
        }
    }

    if (!std::isfinite(pitch) || pitch <= 0.0) {
        throw Base::ValueError(QT_TRANSLATE_NOOP(
            "Exception",
            "Thread error: Thread pitch must be finite and greater than zero"
        ));
    }
    return pitch;
}

std::vector<std::string> ThreadManager::getThreadSeriesForSize(int threadType, int threadDiameter) const
{
    const auto& definition = checkThreadDefinition(threadType);
    auto diameters = getThreadSizeValues(definition);
    if (threadDiameter < 0 || static_cast<size_t>(threadDiameter) >= diameters.size()) {
        throw Base::IndexError(QT_TRANSLATE_NOOP("Exception", "Thread size out of range"));
    }
    size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());
    std::vector<std::string> result;
    for (const auto& series : definition.seriesNames) {
        for (size_t row = 0; row < rowCount; ++row) {
            if (!definition.matchesSeries(row, series)) {
                continue;
            }
            if (std::abs(parseThreadValue(definition.sizes[row]) - diameters[threadDiameter])
                < threadDefinitionTolerance) {
                result.push_back(series);
                break;
            }
        }
    }
    return result;
}

std::vector<std::string> ThreadManager::getThreadClasses(int threadType, bool isInternal) const
{
    const auto& definition = checkThreadDefinition(threadType);
    const auto& clearances = isInternal ? definition.internalClearances
                                        : definition.externalClearances;
    std::vector<std::string> classes {"None"};
    classes.insert(classes.end(), clearances.begin(), clearances.end());
    return classes;
}

const ThreadDefinition& ThreadManager::getThreadDefinition(
    const App::PropertyEnumeration& threadType
) const
{
    if (!threadType.isValid() || std::string(threadType.getValueAsString()) == "None") {
        return emptyDefinition;
    }
    const ThreadDefinition* threadDefinition = findThreadDefinition(threadType.getValue());
    return threadDefinition ? *threadDefinition : emptyDefinition;
}

const ThreadDefinition* ThreadManager::findThreadDefinition(int threadType) const
{
    if (threadType < 0 || static_cast<size_t>(threadType) >= definitions.size()) {
        return nullptr;
    }
    return &definitions[threadType];
}

const ThreadDefinition* ThreadManager::findSeries(int threadType) const
{
    const ThreadDefinition* definition = findThreadDefinition(threadType);
    if (!definition) {
        return nullptr;
    }
    std::vector<int> members = getSeriesGroupMembers(threadType);
    return members.empty() ? definition : &definitions[members.front()];
}

int ThreadManager::findDefinitionIndex(const std::string& id) const
{
    for (size_t index = 0; index < definitions.size(); ++index) {
        if (definitions[index].id == id) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

std::string ThreadManager::getThreadStandardName(int threadType) const
{
    return checkThreadDefinition(threadType).standard;
}

int ThreadManager::findRelatedType(int threadType, RelationType kind, bool findBase) const
{
    const ThreadDefinition* definition = findThreadDefinition(threadType);
    if (!definition) {
        return -1;
    }

    const std::string& field = (kind == RelationType::RType) ? definition->rTypeOf
                                                             : definition->decimalOf;
    if (findBase ? field.empty() : !field.empty()) {
        return -1;
    }

    for (size_t index = 0; index < definitions.size(); ++index) {
        if (static_cast<int>(index) == threadType) {
            continue;
        }
        const std::string& candidateField = (kind == RelationType::RType)
            ? definitions[index].rTypeOf
            : definitions[index].decimalOf;
        bool matches = false;
        if (findBase) {
            matches = (definitions[index].id == field && candidateField.empty());
        }
        else {
            matches = (candidateField == definition->id);
        }
        if (matches) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

double ThreadManager::roundCustomThreadSize(int threadType, double size) const
{
    if (!std::isfinite(size) || size <= 0.0
        || findRelatedType(threadType, RelationType::Decimal, false) < 0) {
        return size;
    }
    double inches = size / 25.4;
    constexpr double tolerance = 1e-9;
    double step = 1.0 / 8.0;
    if (inches <= 1.5 + tolerance) {
        step = 1.0 / 32.0;
    }
    else if (inches <= 6.0 + tolerance) {
        step = 1.0 / 16.0;
    }
    double rounded = std::round(inches / step) * step;
    return rounded > 0.0 ? rounded * 25.4 : step * 25.4;
}

std::vector<int> ThreadManager::getTypeGroupMembers(int threadType) const
{
    const auto& definition = checkThreadDefinition(threadType);
    if (!isAnsiPipeThread(definition.id)) {
        return {};
    }

    std::vector<int> members;
    for (const char* id : ansiPipeIds) {
        int index = findDefinitionIndex(id);
        if (index >= 0) {
            members.push_back(index);
        }
    }
    return members;
}

std::vector<int> ThreadManager::getSeriesGroupMembers(int threadType) const
{
    checkThreadDefinition(threadType);
    int rTypeBase = findRelatedType(threadType, RelationType::RType, true);
    int decimalBase = findRelatedType(threadType, RelationType::Decimal, true);
    int baseType = rTypeBase >= 0 ? rTypeBase : decimalBase >= 0 ? decimalBase : threadType;
    const std::string& baseId = definitions[baseType].id;

    int groupIndex = -1;
    for (size_t i = 0; i < std::size(seriesGroups); ++i) {
        for (const char* id : seriesGroups[i]) {
            if (id && baseId == id) {
                groupIndex = static_cast<int>(i);
                break;
            }
        }
        if (groupIndex >= 0) {
            break;
        }
    }
    if (groupIndex < 0) {
        return {};
    }

    std::vector<int> members;
    for (const char* id : seriesGroups[groupIndex]) {
        if (!id) {
            continue;
        }
        int member = findDefinitionIndex(id);
        if (member < 0) {
            continue;
        }
        if (rTypeBase >= 0) {
            member = findRelatedType(member, RelationType::RType, false);
            if (member < 0) {
                continue;
            }
        }
        else if (decimalBase >= 0) {
            member = findRelatedType(member, RelationType::Decimal, false);
            if (member < 0) {
                continue;
            }
        }
        members.push_back(member);
    }
    return members;
}

std::string ThreadManager::getThreadDesignations(
    const ThreadInfo& threadInfo,
    bool isLeftHanded,
    const std::string& threadClass,
    bool isTruncated
) const
{
    std::string designation = buildThreadDesignation(threadInfo, isLeftHanded, threadClass);
    if (isTruncated && designation != "---" && threadInfo.definition
        && threadInfo.definition->canTruncate()
        && hasTruncatedDesignation(threadInfo.definition->id)) {
        designation += " trunc";
    }
    return designation;
}

std::string ThreadManager::buildThreadDesignation(
    const ThreadInfo& threadInfo,
    bool isLeftHanded,
    const std::string& threadClass
) const
{
    if (!threadInfo.definition) {
        return "---";
    }

    const ThreadDefinition& definition = *threadInfo.definition;
    const bool isCustomSize = !threadInfo.row.has_value();
    bool hasRow = threadInfo.row && *threadInfo.row < definition.designations.size();
    std::string rowDesignation = hasRow ? definition.designations[*threadInfo.row] : std::string();
    const std::string& id = definition.id;
    const bool hasClass = !threadClass.empty() && threadClass != "None";
    const bool hasLeftHand = isLeftHanded && definition.hasLeftHand;
    std::string handSuffix = hasLeftHand ? " LH" : "";
    const bool isCustom = threadInfo.hasCustomPitch;
    std::string seriesCode = isCustom && !definition.customSeriesDesignation.empty()
        ? definition.customSeriesDesignation
        : id;

    if (id == "ISOMetricProfile" || id == "ISOMetricFineProfile") {
        std::string designation = "M" + formatNumber(threadInfo.majorDiameter);
        if (id == "ISOMetricFineProfile" || isCustom) {
            designation += "x" + formatNumber(threadInfo.pitch);
        }
        if (hasClass) {
            designation += "-" + threadClass;
        }
        return designation + handSuffix;
    }

    std::string size = rowDesignation;
    if (isCustomSize) {
        if (definition.customSizeUnit == "in") {
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(4) << threadInfo.majorDiameter / 25.4;
            size = oss.str();
        }
        else {
            size = formatNumber(threadInfo.majorDiameter);
        }
    }
    if (size.empty()) {
        return "---";
    }

    if (isUnifiedThread(id)) {
        std::string designation = size + "-" + formatThreadsPerInch(threadInfo.pitch, isCustom)
            + " " + seriesCode;
        if (hasClass) {
            designation += "-" + threadClass;
        }
        return designation + handSuffix;
    }

    if (id == "BSP") {
        return "G " + size + (hasClass ? " " + threadClass : std::string()) + handSuffix;
    }

    if (isWhitworthThread(id)) {
        bool selectedSeries = id == "WhitS" || id == "WhitSDecimal";
        std::string whitworthCode = selectedSeries && !isCustom ? "Whit S" : seriesCode;
        bool hasDecimal = false;
        if (isCustomSize && definition.decimalOf.empty()) {
            for (const auto& candidate : definitions) {
                if (&candidate != &definition && candidate.decimalOf == definition.id) {
                    hasDecimal = true;
                    break;
                }
            }
        }
        std::string whitworthSize = isCustomSize
            ? (hasDecimal ? formatMixedFraction(threadInfo.majorDiameter / 25.4)
                          : formatTrimmedDecimal(threadInfo.majorDiameter / 25.4, 4))
            : size;
        std::string designation = whitworthSize + " in - "
            + formatThreadsPerInch(threadInfo.pitch, isCustom) + " " + whitworthCode
            + (hasLeftHand ? ", LH" : "");
        if (hasClass) {
            designation += " (" + toLower(threadClass) + ")";
        }
        return designation;
    }

    if (isAnsiPipeThread(id)) {
        return size + "-" + formatThreadsPerInch(threadInfo.pitch, isCustom) + " " + id
            + (hasLeftHand ? "-LH" : "");
    }

    return size + handSuffix;
}

double ThreadManager::getThreadClassClearance(
    double pitch,
    const App::PropertyEnumeration& threadClass
) const
{
    const std::string className = threadClass.isValid() ? threadClass.getValueAsString() : "";
    if (className.size() < 2 || (className[1] != 'G' && className[1] != 'g')) {
        return 0.0;
    }
    for (const auto& data : ThreadClass_ISOmetric_data) {
        if (pitch <= data[0]) {
            return data[1];
        }
    }

    return 0.0;
}

int ThreadManager::findNearestThreadSize(int threadType, double diameter) const
{
    std::vector<double> threadDiameters = getThreadSizeValues(threadType);
    if (threadDiameters.empty()) {
        return -1;
    }

    int bestIndex = 0;
    double bestDistance = std::abs(threadDiameters[0] - diameter);
    for (size_t i = 1; i < threadDiameters.size(); ++i) {
        const double currentDiameter = threadDiameters[i];
        const double distance = std::abs(currentDiameter - diameter);
        if (distance < bestDistance) {
            bestDistance = distance;
            bestIndex = static_cast<int>(i);
        }
    }

    return bestIndex;
}

ThreadManager::ThreadInfo ThreadManager::findNearestMinorThreadSize(
    int threadType,
    double diameter,
    const std::string& series,
    const std::optional<double>& customPitchValue,
    bool isTruncated
) const
{
    if (threadType < 0 || static_cast<size_t>(threadType) >= definitions.size()) {
        return {};
    }

    const auto& definition = definitions[threadType];
    const std::vector<double> diameters = getThreadSizeValues(definition);
    ThreadInfo bestMatch;
    double bestDistance = std::numeric_limits<double>::max();

    if (customPitchValue) {
        size_t rowCount = std::min(definition.sizes.size(), definition.pitches.size());
        for (size_t row = 0; row < rowCount; ++row) {
            double majorDiameter = parseThreadValue(definition.sizes[row]);
            double rowPitch = parseThreadValue(definition.pitches[row]);

            int sizeIndex = -1;
            for (size_t i = 0; i < diameters.size(); ++i) {
                if (std::abs(diameters[i] - majorDiameter) < threadDefinitionTolerance) {
                    sizeIndex = static_cast<int>(i);
                    break;
                }
            }
            if (sizeIndex < 0) {
                continue;
            }

            double minorDiameter = std::abs(rowPitch - *customPitchValue) < threadDefinitionTolerance
                ? getMinorDiameterForRow(definition, row, majorDiameter, rowPitch, false)
                : computeMinorDiameter(definition, majorDiameter, *customPitchValue, false);
            if (minorDiameter <= Precision::Confusion()) {
                continue;
            }
            if (isTruncated) {
                minorDiameter += definition.getTruncationOffset(*customPitchValue);
            }
            double distance = std::abs(minorDiameter - diameter);
            if (distance < bestDistance) {
                bestDistance = distance;
                bestMatch = {
                    &definition,
                    row,
                    majorDiameter,
                    *customPitchValue,
                    true,
                    sizeIndex,
                    -1,
                    minorDiameter
                };
            }
        }
        return bestMatch;
    }

    for (size_t sizeIndex = 0; sizeIndex < diameters.size(); ++sizeIndex) {
        auto pitchRows = getThreadPitchRows(threadType, static_cast<int>(sizeIndex), series);
        for (size_t pitchIndex = 0; pitchIndex < pitchRows.size(); ++pitchIndex) {
            const auto& [rowPitch, row] = pitchRows[pitchIndex];
            double majorDiameter = parseThreadValue(definition.sizes[row]);
            double rowMinor = getMinorDiameterForRow(definition, row, majorDiameter, rowPitch, false);
            if (rowMinor <= Precision::Confusion()) {
                continue;
            }
            double minorDiameter = rowMinor
                + (isTruncated ? definition.getTruncationOffset(rowPitch) : 0.0);
            double distance = std::abs(minorDiameter - diameter);
            if (distance < bestDistance) {
                bestDistance = distance;
                bestMatch = {
                    &definition,
                    row,
                    majorDiameter,
                    rowPitch,
                    false,
                    static_cast<int>(sizeIndex),
                    static_cast<int>(pitchIndex),
                    minorDiameter
                };
            }
        }
    }

    return bestMatch;
}

ThreadManager& ThreadManager::instance()
{
    static ThreadManager manager;
    static const bool initialized = [] {
        manager.readThreadDefinitions();
        return true;
    }();
    (void)initialized;
    return manager;
}

void ThreadManager::readThreadDefinitions()
{
    const std::vector<std::string> dirs {
        App::Application::getResourceDir() + "Mod/PartDesign/Resources/Thread",
        App::Application::getUserAppDataDir() + "PartDesign/Thread"
    };

    definitions.clear();

    for (const auto& dir : dirs) {
        std::vector<Base::FileInfo> files {Base::FileInfo(dir).getDirectoryContent()};

        for (const auto& file : files) {
            if (file.extension() == "FCStd") {
                try {
                    auto definition = readThreadDefinition(file);
                    if (!definition) {
                        Base::Console().error(
                            "Failed to read thread definition: %s\n",
                            file.filePath().c_str()
                        );
                        continue;
                    }
                    definitions.push_back(std::move(*definition));
                }
                catch (const Base::Exception& e) {
                    Base::Console()
                        .error("Failed reading '%s': %s\n", file.filePath().c_str(), e.what());
                }
                catch (const std::exception& e) {
                    Base::Console()
                        .error("Failed reading '%s': %s\n", file.filePath().c_str(), e.what());
                }
            }
        }
    }

    auto begin = std::begin(ThreadTypeEnums);
    auto end = std::end(ThreadTypeEnums) - 1;
    std::stable_sort(
        definitions.begin(),
        definitions.end(),
        [begin, end](const ThreadDefinition& lhs, const ThreadDefinition& rhs) {
            return std::find(begin, end, lhs.id) < std::find(begin, end, rhs.id);
        }
    );

    for (size_t index = 0; index < definitions.size(); ++index) {
        const ThreadDefinition* series = findSeries(static_cast<int>(index));
        if (series) {
            if (!series->standard.empty()) {
                definitions[index].standard = series->standard;
            }
            definitions[index].hasCustomPitch = series->hasCustomPitch;
            definitions[index].hasCustomSize = series->hasCustomSize;
        }
    }

    for (auto& definition : definitions) {
        if (definition.standard.empty()) {
            definition.standard = definition.name;
        }
        if (!definition.canTruncate()) {
            definition.isTruncatedByDefault = false;
        }
    }
}

std::optional<ThreadDefinition> ThreadManager::readThreadDefinition(const Base::FileInfo& file)
{
    auto* oldDoc = App::GetApplication().getActiveDocument();
    auto* doc = App::GetApplication().openDocument(file.filePath().c_str(), {false, true});
    if (!doc) {
        throw Base::RuntimeError(QT_TRANSLATE_NOOP("Exception", "Unable to open thread definition"));
    }

    try {
        auto definition = readThreadDocument(doc, file.filePath());
        App::GetApplication().closeDocument(doc->getName());
        if (oldDoc) {
            App::GetApplication().setActiveDocument(oldDoc->getName());
        }

        if (!definition) {
            return std::nullopt;
        }
        return definition;
    }
    catch (...) {
        App::GetApplication().closeDocument(doc->getName());
        if (oldDoc) {
            App::GetApplication().setActiveDocument(oldDoc->getName());
        }

        throw;
    }
}

std::optional<ThreadDefinition> ThreadManager::readThreadDocument(
    App::Document* doc,
    const std::string& source
) const
{
    if (!doc) {
        return std::nullopt;
    }

    auto metadata = findMetadata(doc);

    if (!metadata) {
        return std::nullopt;
    }

    ThreadDefinition definition = *metadata;

    findThreadProfiles(doc, definition, source);

    findSpreadsheets(doc, definition);

    return definition;
}

double ThreadManager::getSignedProfileArea(const TopoDS_Wire& wire)
{
    constexpr int samplesPerEdge = 32;
    std::vector<gp_Pnt> points;

    for (BRepTools_WireExplorer explorer(wire); explorer.More(); explorer.Next()) {
        TopoDS_Edge edge = TopoDS::Edge(explorer.Current());
        BRepAdaptor_Curve curve(edge);
        double first = curve.FirstParameter();
        double last = curve.LastParameter();
        bool reversed = edge.Orientation() == TopAbs_REVERSED;

        for (int i = 0; i < samplesPerEdge; ++i) {
            double ratio = static_cast<double>(i) / samplesPerEdge;
            double parameter = reversed ? last - ratio * (last - first)
                                        : first + ratio * (last - first);
            points.push_back(curve.Value(parameter));
        }
    }

    if (points.size() < 3) {
        return 0.0;
    }

    double twiceArea = 0.0;
    for (size_t i = 0; i < points.size(); ++i) {
        const gp_Pnt& current = points[i];
        const gp_Pnt& next = points[(i + 1) % points.size()];
        twiceArea += current.X() * next.Y() - next.X() * current.Y();
    }
    return twiceArea / 2.0;
}

ThreadDefinition::Profile ThreadManager::readThreadProfile(
    App::Document* doc,
    const char* objectName,
    bool truncatedCrest
)
{
    using Profile = ThreadDefinition::Profile;
    using ProfileStatus = ThreadDefinition::ProfileStatus;

    Profile profile;

    auto* object = doc->getObject(objectName);
    if (!object) {
        profile.error = std::string("Object '") + objectName + "' was not found";
        return profile;
    }

    profile.status = ProfileStatus::Invalid;

    auto* sketch = freecad_cast<Part::Part2DObject*>(object);
    if (!sketch) {
        profile.error = std::string("Object '") + objectName + "' is not a 2D sketch object";
        return profile;
    }

    if (sketch->isError()) {
        profile.error = std::string("Object '") + objectName + "' failed to recompute";
        return profile;
    }

    if (!sketch->Placement.getValue().isIdentity(Precision::Confusion())) {
        profile.error = std::string("Object '") + objectName + "' must be placed on the XY plane";
        return profile;
    }

    Part::TopoShape shape = sketch->Shape.getShape();
    if (shape.isNull()) {
        profile.error = std::string("Object '") + objectName + "' has no profile geometry";
        return profile;
    }

    if (shape.shapeType() != TopAbs_WIRE) {
        profile.error = std::string("Object '") + objectName
            + "' must contain exactly one connected wire without loose geometry";
        return profile;
    }

    if (!shape.isValid()) {
        profile.error = std::string("Object '") + objectName + "' contains invalid geometry";
        return profile;
    }

    if (!shape.isClosed()) {
        profile.error = std::string("Object '") + objectName + "' must be a closed wire";
        return profile;
    }

    // Custom profiles are planar in XY with X = 0 at major radius and axial Y in 0..1
    Base::BoundBox3d bounds = shape.getBoundBoxOptimal();
    const double tolerance = Precision::Confusion();
    if (bounds.MinZ < -tolerance || bounds.MaxZ > tolerance) {
        profile.error = std::string("Object '") + objectName + "' must be planar in XY";
        return profile;
    }

    if (bounds.MinY < -tolerance || bounds.MaxY > 1.0 + tolerance) {
        profile.error = std::string("Object '") + objectName
            + "' must use normalized axial coordinates in the range 0..1";
        return profile;
    }

    if (truncatedCrest) {
        if (bounds.MaxX > tolerance) {
            profile.error = std::string("Object '") + objectName
                + "' must not reach beyond X = 0 at the major-radius reference";
            return profile;
        }
    }
    else if (bounds.MinX > tolerance || bounds.MaxX < -tolerance) {
        profile.error = std::string("Object '") + objectName
            + "' must reach X = 0 at the major-radius reference";
        return profile;
    }

    if (bounds.LengthX() <= tolerance || bounds.LengthY() <= tolerance) {
        profile.error = std::string("Object '") + objectName + "' has a degenerate profile";
        return profile;
    }

    TopoDS_Wire wire = TopoDS::Wire(shape.getShape());
    if (getSignedProfileArea(wire) <= tolerance * tolerance) {
        profile.error = std::string("Object '") + objectName
            + "' must be oriented counter-clockwise in the XY plane";
        return profile;
    }

    BRepBuilderAPI_Copy copy(wire, Standard_True, Standard_False);
    if (!copy.IsDone() || copy.Shape().IsNull()) {
        profile.error = std::string("Object '") + objectName + "' could not be copied";
        return profile;
    }

    return {
        Part::TopoShape(copy.Shape()),
        bounds.MinX,
        bounds.MaxX,
        bounds.MinY,
        bounds.MaxY,
        ProfileStatus::Valid,
        {}
    };
}

void ThreadManager::findThreadProfiles(
    App::Document* doc,
    ThreadDefinition& definition,
    const std::string& source
)
{
    if (!doc) {
        definition.profile.status = ThreadDefinition::ProfileStatus::Invalid;
        definition.profile.error = "Document is null";
        Base::Console().warning(
            "Thread definition '%s': %s. Using the legacy profile.\n",
            source.c_str(),
            definition.profile.error.c_str()
        );
        return;
    }

    doc->recompute();

    definition.profile = readThreadProfile(doc, "ThreadProfile");
    if (definition.profile.status != ThreadDefinition::ProfileStatus::Valid) {
        Base::Console().warning(
            "Thread definition '%s': %s. Using the legacy profile.\n",
            source.c_str(),
            definition.profile.error.c_str()
        );
    }

    definition.externalProfile = readThreadProfile(doc, "ExternalThreadProfile");
    if (definition.externalProfile.status == ThreadDefinition::ProfileStatus::Invalid) {
        Base::Console().warning(
            "Thread definition '%s': %s. The common profile will be used for external threads.\n",
            source.c_str(),
            definition.externalProfile.error.c_str()
        );
    }

    definition.truncatedProfile = readThreadProfile(doc, "TruncatedThreadProfile", true);
    if (definition.truncatedProfile.status != ThreadDefinition::ProfileStatus::Valid
        && definition.hasTruncatedDefault) {
        Base::Console().warning(
            "Thread definition '%s': %s. Truncated threads will not be offered.\n",
            source.c_str(),
            definition.truncatedProfile.error.c_str()
        );
    }
}

template<typename PropType, typename ValueType>
static bool readVarSetValue(App::VarSet* varset, const char* name, ValueType& target, const char* typeName)
{
    auto* prop = varset->getPropertyByName(name);
    if (!prop) {
        return false;
    }
    if (auto* typedProp = freecad_cast<PropType*>(prop)) {
        target = typedProp->getValue();
        return true;
    }
    Base::Console().log("Property '%s' found in VarSet but is not %s. Ignoring it.\n", name, typeName);
    return false;
}

std::optional<ThreadDefinition> ThreadManager::findMetadata(App::Document* doc)
{
    ThreadDefinition definition;

    if (!doc) {
        Base::Console().error("Document is null.\n");
        return std::nullopt;
    }

    auto* obj = doc->getObject("VarSet");
    if (!obj) {
        Base::Console().error("Object 'VarSet' was not found.\n");
        return std::nullopt;
    }

    auto* varset = freecad_cast<App::VarSet*>(obj);
    if (!varset) {
        Base::Console().error("Object 'VarSet' has invalid type.\n");
        return std::nullopt;
    }

    auto* propId = varset->getPropertyByName("id");
    if (!propId) {
        Base::Console().error("Property 'id' was not found in VarSet.\n");
        return std::nullopt;
    }

    auto* idProp = freecad_cast<App::PropertyString*>(propId);
    if (!idProp) {
        Base::Console().error("Property 'id' is not string.\n");
        return std::nullopt;
    }

    definition.id = idProp->getValue();

    if (definition.id.empty()) {
        Base::Console().error("Thread resource property 'id' is empty.\n");
        return std::nullopt;
    }

    auto* propName = varset->getPropertyByName("name");
    if (!propName) {
        Base::Console().error("Property 'name' was not found in VarSet.\n");
        return std::nullopt;
    }

    auto* nameProp = freecad_cast<App::PropertyString*>(propName);
    if (!nameProp) {
        Base::Console().error("Property 'name' is not string.\n");
        return std::nullopt;
    }

    definition.name = nameProp->getValue();

    if (definition.name.empty()) {
        Base::Console().error("Thread resource property 'name' is empty.\n");
        return std::nullopt;
    }

    readVarSetValue<App::PropertyBool>(varset, "PitchSelectable", definition.isPitchSelectable, "bool");
    readVarSetValue<App::PropertyBool>(varset, "LeftHand", definition.hasLeftHand, "bool");
    readVarSetValue<App::PropertyBool>(varset, "Conical", definition.isConical, "bool");
    readVarSetValue<App::PropertyBool>(varset, "InternalOnly", definition.isInternalOnly, "bool");
    readVarSetValue<App::PropertyBool>(varset, "ExternalOnly", definition.isExternalOnly, "bool");
    readVarSetValue<App::PropertyString>(varset, "RTypeOf", definition.rTypeOf, "string");
    readVarSetValue<App::PropertyString>(varset, "Standard", definition.standard, "string");
    readVarSetValue<App::PropertyBool>(varset, "CustomPitch", definition.hasCustomPitch, "bool");
    readVarSetValue<App::PropertyBool>(varset, "CustomSize", definition.hasCustomSize, "bool");
    readVarSetValue<App::PropertyString>(
        varset,
        "CustomSeriesDesignation",
        definition.customSeriesDesignation,
        "string"
    );
    readVarSetValue<App::PropertyString>(varset, "DecimalOf", definition.decimalOf, "string");
    readVarSetValue<App::PropertyBool>(varset, "SeriesFirst", definition.isSeriesFirst, "bool");
    readVarSetValue<App::PropertyBool>(varset, "SizeByDesignation", definition.useDesignationAsSize, "bool");
    definition.hasTruncatedDefault = readVarSetValue<App::PropertyBool>(
        varset,
        "Truncated",
        definition.isTruncatedByDefault,
        "bool"
    );

    std::string pitchUnit;
    if (readVarSetValue<App::PropertyString>(varset, "PitchUnit", pitchUnit, "string")) {
        if (pitchUnit == "mm" || pitchUnit == "tpi") {
            definition.pitchUnit = pitchUnit;
        }
        else {
            Base::Console().warning(
                "Thread definition '%s': property 'PitchUnit' has unsupported value '%s'. Using "
                "'%s'.\n",
                definition.id.c_str(),
                pitchUnit.c_str(),
                definition.pitchUnit.c_str()
            );
        }
    }

    std::string sizeUnit;
    if (readVarSetValue<App::PropertyString>(varset, "SizeUnit", sizeUnit, "string")) {
        if (sizeUnit == "mm" || sizeUnit == "in") {
            definition.sizeUnit = sizeUnit;
        }
        else {
            Base::Console().warning(
                "Thread definition '%s': property 'SizeUnit' has unsupported value '%s'. Using "
                "'%s'.\n",
                definition.id.c_str(),
                sizeUnit.c_str(),
                definition.sizeUnit.c_str()
            );
        }
    }
    else if (
        isUnifiedThread(definition.id) || isAnsiPipeThread(definition.id)
        || isWhitworthThread(definition.id)
    ) {
        definition.sizeUnit = "in";
    }

    std::string customSizeUnit;
    if (readVarSetValue<App::PropertyString>(varset, "CustomSizeUnit", customSizeUnit, "string")) {
        if (customSizeUnit == "mm" || customSizeUnit == "in") {
            definition.customSizeUnit = customSizeUnit;
        }
        else {
            Base::Console().warning(
                "Thread definition '%s': property 'CustomSizeUnit' has unsupported value '%s'. "
                "Using '%s'.\n",
                definition.id.c_str(),
                customSizeUnit.c_str(),
                definition.customSizeUnit.c_str()
            );
        }
    }

    if (definition.hasCustomSize && !definition.hasCustomPitch) {
        Base::Console().warning(
            "Thread definition '%s': 'CustomSize' requires 'CustomPitch'. Ignoring 'CustomSize'.\n",
            definition.id.c_str()
        );
        definition.hasCustomSize = false;
    }

    return definition;
}

void ThreadManager::findSpreadsheets(App::Document* doc, ThreadDefinition& definition)
{
    std::vector<std::string> sizes;
    std::vector<std::string> minorDiameters;
    std::vector<std::string> pitches;
    std::vector<std::string> designations;
    std::vector<std::string> tapDrills;
    std::vector<std::string> internalClearances;
    std::vector<std::string> externalClearances;
    std::vector<std::string> series;

    const std::map<std::string, std::vector<std::string>*> columnTargets = {
        {"designation", &designations},
        {"size", &sizes},
        {"minordiameter", &minorDiameters},
        {"pitch", &pitches},
        {"tapdrill", &tapDrills},
        {"internalclearance", &internalClearances},
        {"externalclearance", &externalClearances},
        {"series", &series}
    };

    for (auto* docObj : doc->getObjects()) {
        if (auto* sheet = freecad_cast<Spreadsheet::Sheet*>(docObj)) {
            auto [start, end] = sheet->getUsedRange();
            if (!start.isValid() || !end.isValid()) {
                continue;
            }

            std::map<std::string, int> headerToCol;

            for (int col = start.col(); col <= end.col(); ++col) {
                if (auto* cell = sheet->getCell(App::CellAddress(0, col))) {
                    std::string headerName;
                    if (cell->getStringContent(headerName) && !headerName.empty()) {
                        std::string cleanHeader = filterSpreadsheetText(headerName, true);
                        headerToCol[cleanHeader] = col;
                    }
                }
            }

            std::map<std::string, int> resolvedColumns;
            for (const auto& [name, target] : columnTargets) {
                auto it = headerToCol.find(name);
                if (it != headerToCol.end()) {
                    resolvedColumns[name] = it->second;
                }
            }

            for (int row = 1; row <= end.row(); ++row) {
                std::map<std::string, std::string> rowData;
                for (const auto& [name, target] : columnTargets) {
                    std::string cellText;
                    auto colIt = resolvedColumns.find(name);
                    if (colIt != resolvedColumns.end()) {
                        if (auto* cell = sheet->getCell(App::CellAddress(row, colIt->second))) {
                            cell->getStringContent(cellText);
                        }
                    }
                    rowData[name] = filterSpreadsheetText(cellText, false);
                }

                for (const auto& name : {"internalclearance", "externalclearance"}) {
                    if (!rowData[name].empty()) {
                        columnTargets.at(name)->push_back(rowData[name]);
                    }
                }

                bool hasRowData = false;
                for (const auto& [colName, colValue] : rowData) {
                    if (colName != "internalclearance" && colName != "externalclearance"
                        && !colValue.empty()) {
                        hasRowData = true;
                        break;
                    }
                }
                if (!hasRowData) {
                    continue;
                }
                if (rowData["size"].empty() || rowData["pitch"].empty()) {
                    Base::Console().warning(
                        "Thread definition '%s', spreadsheet '%s', row %d: "
                        "missing size or pitch; skipping row.\n",
                        definition.id.c_str(),
                        sheet->getNameInDocument(),
                        row + 1
                    );
                    continue;
                }
                if (parseThreadValue(rowData["size"]) <= 0.0
                    || parseThreadValue(rowData["pitch"]) <= 0.0) {
                    Base::Console().warning(
                        "Thread definition '%s', spreadsheet '%s', row %d: "
                        "invalid size or pitch; skipping row.\n",
                        definition.id.c_str(),
                        sheet->getNameInDocument(),
                        row + 1
                    );
                    continue;
                }
                for (const auto& [name, target] : columnTargets) {
                    if (name != "internalclearance" && name != "externalclearance") {
                        target->push_back(rowData[name]);
                    }
                }
            }
        }
    }

    if (definition.pitchUnit == "tpi") {
        for (auto& pitch : pitches) {
            if (pitch.empty()) {
                continue;
            }
            std::ostringstream oss;
            oss << std::setprecision(17) << 25.4 / parseThreadValue(pitch);
            pitch = oss.str();
        }
    }

    if (sizes.size() != pitches.size()) {
        throw Base::RuntimeError("Thread definition size and pitch tables do not match");
    }

    definition.designations = std::move(designations);
    definition.sizes = std::move(sizes);
    definition.minorDiameters = std::move(minorDiameters);
    definition.pitches = std::move(pitches);
    definition.tapDrills = std::move(tapDrills);
    definition.internalClearances = std::move(internalClearances);
    definition.externalClearances = std::move(externalClearances);

    definition.seriesNames.clear();
    bool hasSeries = false;
    for (const std::string& name : series) {
        if (!name.empty()) {
            hasSeries = true;
            break;
        }
    }
    if (hasSeries) {
        for (size_t row = 0; row < series.size(); ++row) {
            const std::string& name = series[row];
            if (name.empty()) {
                Base::Console().warning(
                    "Thread definition '%s': a row with size '%s' has no series and cannot be "
                    "selected.\n",
                    definition.id.c_str(),
                    row < sizes.size() ? sizes[row].c_str() : ""
                );
                continue;
            }
            if (std::find(definition.seriesNames.begin(), definition.seriesNames.end(), name)
                == definition.seriesNames.end()) {
                definition.seriesNames.push_back(name);
            }
        }
    }
    definition.series = std::move(series);
}
