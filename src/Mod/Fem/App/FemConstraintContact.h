// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2013 Jan Rheinländer                                    *
 *                                   <jrheinlaender@users.sourceforge.net> *
 *                                                                         *
 *   This file is part of the FreeCAD CAx development system.              *
 *                                                                         *
 *   This library is free software; you can redistribute it and/or         *
 *   modify it under the terms of the GNU Library General Public           *
 *   License as published by the Free Software Foundation; either          *
 *   version 2 of the License, or (at your option) any later version.      *
 *                                                                         *
 *   This library  is distributed in the hope that it will be useful,      *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU Library General Public License for more details.                  *
 *                                                                         *
 *   You should have received a copy of the GNU Library General Public     *
 *   License along with this library; see the file COPYING.LIB. If not,    *
 *   write to the Free Software Foundation, Inc., 59 Temple Place,         *
 *   Suite 330, Boston, MA  02111-1307, USA                                *
 *                                                                         *
 ***************************************************************************/


#pragma once

#include "FemConstraint.h"

namespace Fem
{

class FemExport ConstraintContact: public Fem::Constraint
{
    PROPERTY_HEADER_WITH_OVERRIDE(Fem::ConstraintContact);

public:
    /// Constructor
    ConstraintContact();

    /*Note*/
    // Constraint parameters
    /******
     * Add the constraint parameters here, the variables or data
     * that needs to be eventually send over to the calculix input file.
     * This is only the definitions of the variables
     ******/
    // ex.
    App::PropertyStiffnessDensity Slope;
    App::PropertyLength Adjust;
    App::PropertyBool Friction;
    App::PropertyFloat FrictionCoefficient;
    App::PropertyStiffnessDensity StickSlope;
    App::PropertyBool EnableThermalContact;
    App::PropertyStringList ThermalContactConductance;
    App::PropertyBoolList ReversedMaster;
    App::PropertyBoolList ReversedSlave;
    App::PropertyEnumeration SurfaceBehavior;
    App::PropertyEnumeration DiscretizationMethod;

    // etc
    /* */

    /// recalculate the object
    App::DocumentObjectExecReturn* execute() override;

    /// returns the type name of the ViewProvider
    const char* getViewProviderName() const override;

protected:
    void onChanged(const App::Property* prop) override;
    void handleChangedPropertyType(
        Base::XMLReader& reader,
        const char* typeName,
        App::Property* prop
    ) override;
};

}  // namespace Fem
