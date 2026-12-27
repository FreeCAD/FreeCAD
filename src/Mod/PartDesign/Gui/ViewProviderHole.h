// SPDX-License-Identifier: LGPL-2.1-or-later

/***************************************************************************
 *   Copyright (c) 2011 Juergen Riegel <FreeCAD@juergen-riegel.net>        *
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

#include "ThreadTextureExtension.h"
#include "ViewProvider.h"

#include <gp_Dir.hxx>
#include <gp_Pnt.hxx>

#include <optional>
#include <vector>

class QMenu;

namespace App
{
class DocumentObject;
class Property;
}  // namespace App

namespace PartDesign
{
class Hole;
}

namespace PartDesignGui
{

class PartDesignGuiExport ViewProviderHole: public ViewProvider
{
    PROPERTY_HEADER_WITH_OVERRIDE(PartDesignGui::ViewProviderHole);

public:
    /// constructor
    ViewProviderHole();
    /// destructor
    ~ViewProviderHole() override;
    bool onDelete(const std::vector<std::string>& arg) override;

    /// grouping handling
    std::vector<App::DocumentObject*> claimChildren() const override;
    void setupContextMenu(QMenu* menu, QObject* receiver, const char* member) override;
    void updateOverlay() override;

    /**
     * Report the threaded bores created by this Hole for the cosmetic thread texture
     * overlay. Returns an empty list when no cosmetic thread texture applies.
     */
    std::vector<ThreadedBore> getThreadedBores() const override;

protected:
    TaskDlgFeatureParameters* getEditDialog() override;
    void updateData(const App::Property* prop) override;

private:
    std::optional<gp_Dir> getHoleNormal(const PartDesign::Hole* pcHole) const;

    /// Renders the cosmetic thread texture overlay for this Hole's bores.
    ThreadTextureExtension m_threadExtension;
};

}  // namespace PartDesignGui
