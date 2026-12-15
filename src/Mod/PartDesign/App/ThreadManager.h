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

#pragma once

#include <Mod/Part/App/TopoShape.h>
#include <Mod/PartDesign/PartDesignGlobal.h>

namespace PartDesign
{
static constexpr size_t ThreadClass_ISOmetric_data_size_utils = 25;

struct CustomThreadValues
{
    std::optional<double> pitch;
    std::optional<double> size;
};

class ThreadDefinition
{
public:
    enum class ProfileStatus
    {
        Missing,
        Valid,
        Invalid
    };

    struct Profile
    {
        Part::TopoShape wire;
        double minX {0.0};
        double maxX {0.0};
        double minY {0.0};
        double maxY {0.0};
        ProfileStatus status {ProfileStatus::Missing};
        std::string error;
    };

    std::string id;
    std::string name;
    bool isConical {false};
    bool isInternalOnly {false};
    bool isExternalOnly {false};
    bool isPitchSelectable {true};
    bool hasLeftHand {true};
    std::string rTypeOf;
    std::string decimalOf;
    bool isSeriesFirst {false};
    std::vector<std::string> sizes;
    std::vector<std::string> minorDiameters;
    std::vector<std::string> pitches;
    std::vector<std::string> designations;
    std::vector<std::string> tapDrills;
    std::vector<std::string> internalClearances;
    std::vector<std::string> externalClearances;
    std::vector<std::string> series;
    std::vector<std::string> seriesNames;
    std::string standard;
    bool hasCustomPitch {false};
    std::string pitchUnit {"mm"};
    std::string sizeUnit {"mm"};
    bool useDesignationAsSize {false};
    bool hasCustomSize {false};
    std::string customSizeUnit {"mm"};
    std::string customSeriesDesignation;
    Profile profile;
    Profile externalProfile;
    bool hasTruncatedDefault {false};
    bool isTruncatedByDefault {false};
    Profile truncatedProfile;

    bool canTruncate() const;
    double getTruncationOffset(double pitch) const;
    bool matchesSeries(size_t row, const std::string& seriesName) const;
};

class PartDesignExport ThreadManager
{
public:
    ThreadManager();

    enum class RelationType
    {
        RType,
        Decimal
    };

    static constexpr double threadDefinitionTolerance = 0.001;
    static constexpr double whitworthTriangleHeightFactor = 0.960491;
    static constexpr double whitworthArcRadiusFactor = 0.137329;
    static constexpr double whitworthTangentOffsetFactor = 0.58284013094;
    static bool isWhitworthThread(const std::string& threadType);
    static const ThreadDefinition::Profile* selectThreadProfile(
        const ThreadDefinition& definition,
        bool isInternalThread,
        bool isTruncated
    );

    std::vector<double> getThreadSizeValues(int threadType) const;
    std::vector<std::string> getThreadSizeLabels(int threadType) const;
    double getMinorDiameter(
        int threadType,
        int size,
        int pitch,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    ) const;
    struct ThreadInfo
    {
        const ThreadDefinition* definition {nullptr};
        std::optional<size_t> row;
        double majorDiameter {0.0};
        double pitch {0.0};
        bool hasCustomPitch {false};
        int sizeIndex {-1};
        int pitchIndex {-1};
        double minorDiameter {0.0};
    };

    double getSupportDiameter(
        const ThreadInfo& threadInfo,
        bool isInternalThread,
        bool isTruncated = false
    ) const;
    double getMajorDiameterForMinor(
        int threadType,
        double minorDiameter,
        double pitch,
        bool isTruncated = false
    ) const;
    std::vector<std::string> getThreadPitches(
        int threadType,
        int threadDiameter,
        const std::string& series = {}
    ) const;
    double getThreadPitch(
        int threadType,
        int threadDiameter,
        int threadPitch,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    ) const;
    std::vector<std::string> getThreadSeriesForSize(int threadType, int threadDiameter) const;
    std::vector<std::string> getThreadClasses(int threadType, bool isInternal) const;
    const ThreadDefinition& getThreadDefinition(const App::PropertyEnumeration& threadType) const;
    const ThreadDefinition* findThreadDefinition(int threadType) const;
    const ThreadDefinition* findSeries(int threadType) const;
    std::string getThreadStandardName(int threadType) const;
    int findRelatedType(int threadType, RelationType kind, bool findBase) const;
    double roundCustomThreadSize(int threadType, double size) const;
    std::vector<int> getTypeGroupMembers(int threadType) const;
    std::vector<int> getSeriesGroupMembers(int threadType) const;
    std::string getThreadDesignations(
        const ThreadInfo& threadInfo,
        bool isLeftHanded,
        const std::string& threadClass,
        bool isTruncated = false
    ) const;

    static const char* ThreadTypeEnums[];
    static const double ThreadClass_ISOmetric_data[ThreadClass_ISOmetric_data_size_utils][2];

    static ThreadManager& instance();

    void readThreadDefinitions();

    static void findThreadProfiles(
        App::Document* doc,
        ThreadDefinition& definition,
        const std::string& source = "<document>"
    );

    std::vector<std::string> getThreadTypeEnums() const;
    std::vector<std::string> getThreadTypeNameEnums() const;

    int findNearestThreadSize(int threadType, double size) const;
    ThreadInfo findNearestMinorThreadSize(
        int threadType,
        double diameter,
        const std::string& series = {},
        const std::optional<double>& customPitchValue = std::nullopt,
        bool isTruncated = false
    ) const;

    ThreadInfo getThreadInfo(
        int threadType,
        int sizeIndex,
        int pitchIndex,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    ) const;
    double getThreadClassClearance(double pitch, const App::PropertyEnumeration& threadClass) const;
    static std::string formatTrimmedDecimal(double value, int maxDecimals);

private:
    static std::vector<double> getThreadSizeValues(const ThreadDefinition& definition);
    std::vector<std::pair<double, size_t>> getThreadPitchRows(
        int threadType,
        int threadDiameter,
        const std::string& series
    ) const;
    std::optional<double> estimateKnownMinorDiameter(
        const std::string& threadDefinitionId,
        double majorDiameter,
        double pitch
    ) const;
    double getMinorDiameterForRow(const ThreadDefinition& definition, size_t row, bool isExternal) const;
    double getMinorDiameterForRow(
        const ThreadDefinition& definition,
        size_t row,
        double majorDiameter,
        double pitch,
        bool isExternal
    ) const;
    int findDefinitionIndex(const std::string& id) const;
    double computeMinorDiameter(
        const ThreadDefinition& definition,
        double majorDiameter,
        double pitch,
        bool isExternal
    ) const;
    double getMinorDiameter(const ThreadInfo& threadInfo, bool isExternal) const;
    std::string buildThreadDesignation(
        const ThreadInfo& threadInfo,
        bool isLeftHanded,
        const std::string& threadClass
    ) const;
    const ThreadDefinition& checkThreadDefinition(int threadType) const;
    static bool isAnsiPipeThread(const std::string& threadType);
    static bool isUnifiedThread(const std::string& threadType, bool includeRType = true);
    static bool hasTruncatedDesignation(const std::string& threadType);
    static std::string toLower(std::string text);
    static std::string formatNumber(double value);
    static bool isPositiveFinite(const std::optional<double>& value);
    static std::string formatThreadsPerInch(double pitch, bool isCustom);
    static std::string formatMixedFraction(double inches);
    static double parseThreadValue(const std::string& value);
    static std::string filterSpreadsheetText(std::string text, bool lower);
    static double getSignedProfileArea(const TopoDS_Wire& wire);
    static std::optional<ThreadDefinition> findMetadata(App::Document* doc);
    static void findSpreadsheets(App::Document* doc, ThreadDefinition& definition);
    static ThreadDefinition::Profile readThreadProfile(
        App::Document* doc,
        const char* objectName,
        bool truncatedCrest = false
    );

    static constexpr double minorDiameterFuseOverlap = 0.01;

    ThreadDefinition emptyDefinition;
    std::vector<ThreadDefinition> definitions;
    std::optional<ThreadDefinition> readThreadDefinition(const Base::FileInfo& file);
    std::optional<ThreadDefinition> readThreadDocument(
        App::Document* doc,
        const std::string& source
    ) const;
};

}  // namespace PartDesign
