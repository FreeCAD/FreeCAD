// SPDX-License-Identifier: LGPL-2.1-or-later

/******************************************************************************
 *   Copyright (c) 2012 Jan Rheinländer <jrheinlaender@users.sourceforge.net> *
 *                                                                            *
 *   This file is part of the FreeCAD CAx development system.                 *
 *                                                                            *
 *   This library is free software; you can redistribute it and/or            *
 *   modify it under the terms of the GNU Library General Public              *
 *   License as published by the Free Software Foundation; either             *
 *   version 2 of the License, or (at your option) any later version.         *
 *                                                                            *
 *   This library  is distributed in the hope that it will be useful,         *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the            *
 *   GNU Library General Public License for more details.                     *
 *                                                                            *
 *   You should have received a copy of the GNU Library General Public        *
 *   License along with this library; see the file COPYING.LIB. If not,       *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,            *
 *   Suite 330, Boston, MA  02111-1307, USA                                   *
 *                                                                            *
 ******************************************************************************/


#pragma once

#include "FeatureTransformed.h"


namespace PartDesign
{

class PartDesignExport MultiTransform: public PartDesign::Transformed
{
    PROPERTY_HEADER_WITH_OVERRIDE(PartDesign::MultiTransform);

public:
    MultiTransform();

    App::PropertyLinkList Transformations;

    bool isTransformationSuppressed(int index) const override;
    bool hasOriginalTransformation() const override
    {
        return originalIndex >= 0;
    }

    bool deleteOriginalTransformation() const override
    {
        return !hasOriginalTransformation();
    }

    int getOriginalTransformationIndex() const override
    {
        return originalIndex;
    }

    /** @name methods override feature */
    //@{
    short mustExecute() const override;

    /// returns the type name of the view provider
    const char* getViewProviderName() const override
    {
        return "PartDesignGui::ViewProviderMultiTransform";
    }
    //@}

    /** Create transformations
     * Returns a list containing the product of all transformations of the subfeatures given
     * by the Transformations property. Subfeatures can be Mirrored, LinearPattern, PolarPattern and
     * Scaled.
     */
    const std::list<gp_Trsf> getTransformations(
        const std::vector<App::DocumentObject*> originals
    ) override;

protected:
    void positionBySupport() override;

private:
    std::vector<bool> generatedSuppression;
    int originalIndex = 0;
};

}  // namespace PartDesign
