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

#include <App/PropertyUnits.h>

#include "FeatureDressUp.h"
#include "ThreadUtils.h"

namespace PartDesign
{
class PartDesignExport Thread: public DressUp
{
    PROPERTY_HEADER_WITH_OVERRIDE(PartDesign::Thread);

public:
    Thread();

    enum ThreadType
    {
        Metric,
        MetricFine
    };

    App::PropertyLinkSub LateralFace;
    App::PropertyLinkSub StartPlane;
    App::PropertyLinkSub UpToGeometry;
    App::PropertyLength Depth;
    App::PropertyLength ThreadDepth;
    App::PropertyLength ThreadDiameter;
    App::PropertyLength Diameter;
    App::PropertyEnumeration ThreadType;
    App::PropertyEnumeration ThreadTypeName;
    App::PropertyEnumeration ThreadSize;
    App::PropertyEnumeration ThreadSeries;
    App::PropertyEnumeration ThreadPitch;
    App::PropertyEnumeration ThreadClass;
    App::PropertyEnumeration ThreadFit;
    App::PropertyEnumeration DepthType;
    App::PropertyEnumeration ThreadDirection;
    App::PropertyEnumeration ThreadDepthType;
    App::PropertyString ThreadDesignation;
    App::PropertyBool UseCustomThreadClearance;
    App::PropertyLength CustomThreadClearance;
    App::PropertyBool UseCustomThreadPitch;
    App::PropertyLength CustomThreadPitch;
    App::PropertyBool UseCustomThreadSize;
    App::PropertyLength CustomThreadSize;
    App::PropertyBool ThreadTruncated;
    App::PropertyBool ModelThread;
    App::PropertyBool CosmeticThread;
    App::PropertyBool IsInternal;


    /** @name methods override feature */
    //@{
    /// recalculate the feature
    App::DocumentObjectExecReturn* execute() override;
    short mustExecute() const override;

    /// returns the type name of the view provider
    const char* getViewProviderName() const override
    {
        return "PartDesignGui::ViewProviderThread";
    }
    //@}

    struct ThreadExtent
    {
        gp_Pnt origin;
        gp_Dir direction;
        double length;
    };

    /// Resolve the nominal thread interval, including StartPlane and DepthType.
    /// Throws when the selected geometry or length specification is invalid.
    ThreadExtent resolveThreadExtent();

    double getThreadPitch() const;
    gp_Dir getThreadNormal() const;
    const Part::TopoShape& getPreviewBaseShape() const;

    const ThreadManager& getThreadManager() const
    {
        return threadManager;
    }

    bool isThreadTruncated() const;
    CustomThreadValues getCustomThreadValues() const;

    bool threadTypeMatchesFace(int threadType) const;

protected:
    void onChanged(const App::Property* prop) override;
    void onDocumentRestored() override;
    void updatePreviewShape() override;

private:
    void updateThreadDesignation();
    void updateThreadClasses();
    void updateThreadSeries();
    void updateThreadPitches();
    void updateProperties();
    void roundCustomThreadSize();
    void updateThreadTypeName();
    void initCustomThreadValues();
    std::string getThreadSeriesName() const;
    double getThreadClassClearance() const;
    ThreadExtent resolveThreadExtent(const Part::TopoShape& base, double& faceHeight, double& startOffset);
    static constexpr double supportDiameterTolerance = 0.001;
    const ThreadManager& threadManager = ThreadManager::instance();
    ThreadUtils threadUtils {&threadManager};
    Part::TopoShape reducedBasePreviewShape;
};

}  // namespace PartDesign
