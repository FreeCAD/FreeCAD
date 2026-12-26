// SPDX-License-Identifier: LGPL-2.1-or-later
/***************************************************************************
 *   Copyright (c) 2009 Jürgen Riegel <FreeCAD@juergen-riegel.net>         *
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


#include <sstream>
#include <ranges>
#include <algorithm>
#include <Base/Tools.h>

#include <App/Application.h>
#include <App/Datums.h>
#include <App/Document.h>
#include <App/DocumentObject.h>
#include <Gui/Selection/SelectionObjectPy.h>

#include "SelectionObject.h"
#include "Selection.h"
#include "Application.h"
#include "Command.h"


using namespace Gui;


TYPESYSTEM_SOURCE_ABSTRACT(Gui::SelectionObject, Base::BaseClass)

SelectionObject::SelectionObject() = default;

SelectionObject::SelectionObject(const Gui::SelectionChanges& msg)
{
    FeatName = msg.pObjectName ? msg.pObjectName : "";
    DocName = msg.pDocName ? msg.pDocName : "";
    TypeName = msg.pTypeName ? msg.pTypeName : "";
    if (msg.pSubName) {
        SubNames.emplace_back(msg.pSubName);
        SelPoses.emplace_back(msg.x, msg.y, msg.z);

        if (strlen(msg.pSubName) > 0) {
            std::vector<std::string> subNameTokens = Base::Tools::splitSubName(msg.pSubName);
            evaluateLinkParent(subNameTokens);
        }
    }
}

SelectionObject::SelectionObject(const App::DocumentObject* obj)
    : SelectionObject(obj, {})
{}

SelectionObject::SelectionObject(const App::DocumentObject* obj, std::vector<std::string> subNames)
    : SubNames(std::move(subNames))
{
    FeatName = obj->getNameInDocument();
    DocName = obj->getDocument()->getName();
    TypeName = obj->getTypeId().getName();
}

SelectionObject::~SelectionObject() = default;

void SelectionObject::evaluateLinkParent(const std::vector<std::string>& candidates)
{
    auto* selObj = getObject();
    if (!selObj) {
        return;
    }
    const auto doc = selObj->getDocument();
    auto it = std::ranges::find_if(candidates, [doc](const std::string& name) {
        const App::DocumentObject* obj = doc->getObject(name.c_str());
        return obj && obj->isLink();
    });

    if (it != candidates.end()) {
        const std::string& name = *it;
        LinkParentName = name;
    }
}

const App::DocumentObject* SelectionObject::getObject() const
{
    if (!DocName.empty()) {
        App::Document* doc = App::GetApplication().getDocument(DocName.c_str());
        if (doc && !FeatName.empty()) {
            return doc->getObject(FeatName.c_str());
        }
    }
    return nullptr;
}

App::DocumentObject* SelectionObject::getObject()
{
    if (!DocName.empty()) {
        App::Document* doc = App::GetApplication().getDocument(DocName.c_str());
        if (doc && !FeatName.empty()) {
            return doc->getObject(FeatName.c_str());
        }
    }
    return nullptr;
}

bool SelectionObject::isObjectTypeOf(const Base::Type& typeId) const
{
    const App::DocumentObject* obj = getObject();
    return (obj && obj->isDerivedFrom(typeId));
}

std::string SelectionObject::getAsPropertyLinkSubString() const
{
    // Keep the LCS in the reference so its placement and dependency are preserved.
    if (const auto* datum = freecad_cast<const App::DatumElement*>(getObject())) {
        if (auto* lcs = datum->getLCS(); lcs && !lcs->isOrigin() && lcs->hasObject(datum)) {
            return "(" + Gui::Command::getObjectCmd(lcs) + ",['" + datum->getNameInDocument()
                + ".'])";
        }
    }

    std::ostringstream str;
    str << "(" << Gui::Command::getObjectCmd(getObject()) << ",[";
    for (const auto& it : SubNames) {
        str << "'" << it << "',";
    }
    str << "])";
    return str.str();
}

PyObject* SelectionObject::getPyObject()
{
    return new SelectionObjectPy(new SelectionObject(*this));
}
