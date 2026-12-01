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


#include <BRepAdaptor_Curve.hxx>
#include <TopoDS_Wire.hxx>

#include <Mod/Part/App/TopoShape.h>
#include <Mod/PartDesign/PartDesignGlobal.h>

namespace PartDesign
{

static constexpr size_t ThreadClass_ISOmetric_data_size_utils = 25;
static constexpr size_t ThreadRunout_size_utils = 24;

class PartDesignExport ThreadUtils
{
public:
    struct CustomThreadValues
    {
        std::optional<double> pitch;
        std::optional<double> size;
    };

    TopoDS_Shape makeThread(
        const gp_Vec& xDir,
        const gp_Vec& zDir,
        double length,
        const int threadType,
        const int threadSize,
        const int threadPitch,
        const int leftHanded,
        App::PropertyEnumeration& threadClass,
        const bool isInternalThread,
        const double taperSlope,
        const bool useCustomThreadClearance,
        const double customThreadClearance,
        const double farEndTrim,
        const double usefulThreadLength = 0.0,
        const std::string& series = {},
        const CustomThreadValues& custom = {},
        const bool truncated = false
    );
    App::DocumentObjectExecReturn* validateParameters(const App::PropertyLinkSub& lateralFace);
    bool isInternalFace(const App::PropertyLinkSub& faceProp, const TopoDS_Shape& solid);
    gp_Vec getThreadZAxis(const App::PropertyLinkSub& lateralFace) const;
    gp_Pnt getThreadAxisOrigin(const App::PropertyLinkSub& lateralFace);
    gp_Vec computePerpendicular(const gp_Vec&) const;
    gp_Pnt getThreadStartPoint(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startPlane
    );

    using ThreadDescription = struct
    {
        const char* designation;
        double diameter;
        double pitch;
        double TapDrill;
    };
    static const std::vector<ThreadUtils::ThreadDescription> threadDescription[];

    std::vector<double> getThreadDiameterValues(const int threadType) const;
    std::vector<std::string> getThreadDiameterLabels(const int threadType) const;
    std::vector<std::string> getThreadMinorDiameters(const int threadType);
    double getMinorDiameter(
        const int threadType,
        const int size,
        const int pitch,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    ) const;
    double getSupportDiameter(
        const int threadType,
        const int size,
        const int pitch,
        const bool isInternalThread,
        const std::string& series = {},
        const CustomThreadValues& custom = {},
        const bool truncated = false
    ) const;
    double getMajorDiameterForMinor(
        const int threadType,
        const double minorDiameter,
        const double pitch,
        const bool truncated = false
    ) const;
    gp_Pnt getThreadStartPoint(const App::PropertyLinkSub& lateralFace, const gp_Dir& zDir) const;
    gp_Dir getThreadAxisDir(const App::PropertyLinkSub& lateralFace);
    /// Major/minor diameters are measured at startPoint; length follows the face axis.
    Part::TopoShape reduceExternalThreadBase(
        Part::TopoShape base,
        const App::PropertyLinkSub& lateralFace,
        double majorDiameter,
        double minorDiameter,
        double length,
        const gp_Pnt& startPoint
    );
    gp_Pnt getPlaneLineIntersection(const gp_Pln& plane, const gp_Lin& line);
    std::vector<gp_Pnt> findLineCurveIntersections(const gp_Lin& line, const BRepAdaptor_Curve& curve);
    std::vector<std::string> getThreadPitches(
        const int threadType,
        const int threadDiameter,
        const std::string& series = {}
    ) const;
    double getThreadPitch(
        const int threadType,
        const int threadDiameter,
        const int threadPitch,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    ) const;
    std::vector<std::string> getThreadSeries(const int threadType) const;
    std::vector<std::string> getThreadSeriesForSize(
        const int threadType,
        const int threadDiameter
    ) const;
    struct NormalizedThreadSupport
    {
        double xAtYZero;
        double slope;
    };
    struct ThreadEndTrims
    {
        double nearEnd;
        double farEnd;
    };
    static ThreadEndTrims calculateThreadEndTrims(
        const TopoDS_Wire& normalizedProfile,
        double pitch,
        const NormalizedThreadSupport& nearSupport,
        const NormalizedThreadSupport& farSupport
    );
    ThreadEndTrims getThreadEndTrims(
        int threadType,
        int sizeIndex,
        int pitchIndex,
        bool isInternalThread,
        double supportDiameter,
        double usefulThreadLength,
        double profileTaperSlope,
        bool useCustomThreadClearance,
        double customThreadClearance,
        App::PropertyEnumeration& threadClass,
        bool referenceAtStart = false,
        double supportTaperSlope = 0.0,
        const std::string& series = {},
        const CustomThreadValues& custom = {},
        bool truncated = false
    ) const;
    std::vector<std::string> getThreadClasses(const int threadType, const bool isInternal) const;
    bool threadPitchSelectable(const int threadType) const;
    bool threadAllowsLeftHand(const int threadType) const;
    bool threadAllowsCustomPitch(const int threadType) const;
    bool threadAllowsCustomSize(const int threadType) const;
    bool threadAllowsTruncation(const int threadType) const;
    bool getThreadTruncatedDefault(const int threadType) const;
    std::string getThreadStandardName(const int threadType) const;
    std::string getPitchUnit(const int threadType) const;
    std::string getCustomSizeUnit(const int threadType) const;
    bool threadHasClasses(const int threadType, const bool isInternal) const;
    bool threadIsConical(const int threadType) const;
    bool threadIsInternalOnly(const int threadType) const;
    bool threadIsExternalOnly(const int threadType) const;
    int getRTypeVariant(const int threadType) const;
    int getRTypeBase(const int threadType) const;
    int getDecimalVariant(const int threadType) const;
    int getDecimalBase(const int threadType) const;
    bool threadSeriesFirst(const int threadType) const;
    double roundCustomThreadSize(const int threadType, const double size) const;
    std::vector<int> getThreadTypeGroupMembers(const int threadType) const;
    std::vector<int> getThreadSeriesGroupMembers(const int threadType) const;
    std::string getThreadDesignations(
        const int threadType,
        const int threadDiameter,
        const int threadPitch,
        const bool isLeftHanded,
        const std::string& threadClass,
        const std::string& series = {},
        const CustomThreadValues& custom = {},
        const bool truncated = false
    );

    double getThroughAllLength(TopoShape base) const;
    double getUpToGeometryLength(
        const App::PropertyLinkSub& upToGeometry,
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startPlane
    );
    double getUpToFirstLength(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startFace,
        Part::TopoShape base,
        const int threadType,
        const int threadSize,
        const int threadPitch,
        const bool isInternalThread,
        const bool useCustomThreadClearance,
        const double customThreadClearance,
        App::PropertyEnumeration& threadClass,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    );
    gp_Pnt getThreadEndPoint(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& upToGeometry,
        const gp_Pnt& startPoint
    );
    gp_Pnt getThreadFarPoint(const App::PropertyLinkSub& lateralFace, const gp_Dir& zDir) const;
    /// Signed semi-angle in radians relative to the lateral face axis; zero for cylinders.
    double getConicalAngle(const App::PropertyLinkSub& lateralFace);
    static const char* ThreadTypeEnums[];
    static const char* ThreadTypeNameEnums[];
    static const char* DepthTypeEnums[];
    static const char* ThreadDirectionEnums[];

    static const char* ThreadClass_None_Enums[];

    static const double ThreadClass_ISOmetric_data[ThreadClass_ISOmetric_data_size_utils][2];

    static const double ThreadRunout[ThreadRunout_size_utils][2];

    void executeReadThreadDefinitions()
    {
        library.readThreadDefinitions();
    }

    struct ThreadDefinition
    {
        enum class ProfileStatus
        {
            Missing,
            Valid,
            Invalid
        };

        struct Profile
        {
            Part::TopoShape wire;
            double minX;
            double maxX;
            double minY;
            double maxY;
        };

        std::string id;
        std::string name;
        std::string description;
        std::string threadType;
        bool isConical;
        bool isInternalOnly;
        bool isExternalOnly;
        bool pitchSelectable;
        bool allowsLeftHand;
        std::string rTypeOf;
        std::string decimalOf;
        bool seriesFirst {false};
        std::filesystem::path file;
        std::vector<std::string> sketches;
        std::vector<std::string> spreadsheets;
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
        bool customPitch {false};
        std::string pitchUnit {"mm"};
        bool customSize {false};
        std::string customSizeUnit {"mm"};
        std::string customSeriesDesignation;
        std::optional<Profile> profile;
        std::optional<Profile> externalProfile;
        ProfileStatus profileStatus;
        ProfileStatus externalProfileStatus;
        std::string profileDiagnostic;
        std::string externalProfileDiagnostic;
        std::optional<bool> truncatedDefault;
        std::optional<Profile> truncatedProfile;
        ProfileStatus truncatedProfileStatus {ProfileStatus::Missing};
        std::string truncatedProfileDiagnostic;

        ThreadDefinition()
            : isConical(false)
            , isInternalOnly(false)
            , isExternalOnly(false)
            , pitchSelectable(true)
            , allowsLeftHand(true)
            , profileStatus(ProfileStatus::Missing)
            , externalProfileStatus(ProfileStatus::Missing)
        {}

        ThreadDefinition(const std::string& n, const std::string& desc)
            : name(n)
            , description(desc)
            , isConical(false)
            , isInternalOnly(false)
            , isExternalOnly(false)
            , pitchSelectable(true)
            , allowsLeftHand(true)
            , profileStatus(ProfileStatus::Missing)
            , externalProfileStatus(ProfileStatus::Missing)
        {}

        ThreadDefinition(
            const std::string& n,
            const std::string& desc,
            const std::string& type
        )
            : name(n)
            , description(desc)
            , threadType(type)
            , isConical(false)
            , isInternalOnly(false)
            , isExternalOnly(false)
            , pitchSelectable(true)
            , allowsLeftHand(true)
            , profileStatus(ProfileStatus::Missing)
            , externalProfileStatus(ProfileStatus::Missing)
        {}
    };

    static std::optional<ThreadDefinition> findMetadata(App::Document* doc);
    static void findSpreadsheets(App::Document* doc, ThreadDefinition& definition);
    static void findThreadProfiles(
        App::Document* doc,
        ThreadDefinition& definition,
        const std::string& source = "<document>"
    );

    std::vector<std::string> getThreadTypeEnums();
    std::vector<std::string> getThreadTypeNameEnums() const;

    const std::vector<ThreadDefinition>& getThreadDefinitions() const
    {
        return library.getDefinitions();
    }
    double getCylinderDiameter(const TopoDS_Face& face);
    double getLateralFaceDiameter(const App::PropertyLinkSub& lateralFace);
    double getLateralFaceDiameter(
        const App::PropertyLinkSub& lateralFace,
        const App::PropertyLinkSub& startPlane
    );
    bool isConicalFace(const App::PropertyLinkSub& lateralFace) const;
    int findNearestThreadSize(const int threadType, const double size);
    struct ThreadSizeSelection
    {
        int sizeIndex;
        int pitchIndex;
        double minorDiameter;
    };
    std::optional<ThreadSizeSelection> findNearestMinorThreadSize(
        const int threadType,
        const double diameter,
        const std::string& series = {},
        const std::optional<double>& customPitch = std::nullopt,
        const bool truncated = false
    ) const;

private:
    struct ResolvedThreadSelection
    {
        const ThreadDefinition* definition;
        std::optional<size_t> row;
        double majorDiameter;
        double pitch;
        bool customPitch {false};
    };

    ResolvedThreadSelection resolveThreadSelection(
        int threadType,
        int sizeIndex,
        int pitchIndex,
        const std::string& series = {},
        const CustomThreadValues& custom = {}
    ) const;
    std::vector<std::pair<double, size_t>> getThreadPitchRows(
        const int threadType,
        const int threadDiameter,
        const std::string& series
    ) const;
    std::optional<Part::TopoShape> prepareThreadProfile(
        const ResolvedThreadSelection& selection,
        bool isInternalThread,
        bool truncated,
        double majorRadius,
        const gp_Vec& xDir,
        const gp_Vec& zDir
    ) const;
    Part::TopoShape makeLegacyThreadProfile(
        const std::string& threadType,
        double majorRadius,
        double pitch,
        const gp_Vec& xDir,
        const gp_Vec& zDir
    ) const;
    Part::TopoShape makeExtendedWhitworthThreadProfile(
        double majorRadius,
        double pitch,
        const gp_Vec& xDir,
        const gp_Vec& zDir
    ) const;
    std::optional<double> estimateKnownMinorDiameter(
        const std::string& threadDefinitionId,
        double majorDiameter,
        double pitch
    ) const;
    double getMinorDiameterForRow(
        const ThreadDefinition& definition,
        size_t row,
        bool preferExternalProfile
    ) const;
    double computeMinorDiameter(
        const ThreadDefinition& definition,
        double majorDiameter,
        double pitch,
        bool preferExternalProfile
    ) const;
    double getMinorDiameterForSelection(
        const ResolvedThreadSelection& selection,
        bool preferExternalProfile
    ) const;
    const ThreadDefinition& getSeriesGroupLeader(const int threadType) const;
    std::string buildThreadDesignation(
        const int threadType,
        const int threadDiameter,
        const int threadPitch,
        const bool isLeftHanded,
        const std::string& threadClass,
        const std::string& series,
        const CustomThreadValues& custom
    );
    double getThreadClassClearance(double pitch, const App::PropertyEnumeration& threadClass) const;
    void rotateToNormal(const gp_Dir& helixAxis, const gp_Dir& normalAxis, TopoDS_Shape& helixShape) const;

    // TODO: ThreadLibrary should be static member or singleton to improve performance
    class ThreadLibrary
    {
    public:
        ThreadLibrary();
        void readThreadDefinitions();

        const std::vector<ThreadDefinition>& getDefinitions() const
        {
            return definitions;
        }


    private:
        std::vector<ThreadDefinition> definitions;
        std::optional<ThreadDefinition> readThreadDefinition(const Base::FileInfo& file);
        std::optional<ThreadDefinition> readThreadDocument(
            App::Document* doc,
            const std::string& source
        ) const;
    };

    ThreadLibrary library;
};

}  // namespace PartDesign
