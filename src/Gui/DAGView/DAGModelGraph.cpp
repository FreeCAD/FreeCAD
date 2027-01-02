// SPDX-License-Identifier: LGPL-2.1-or-later
/***************************************************************************
 *   Copyright (c) 2015 Thomas Anderson <blobfish[at]gmx.com>              *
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


#include "DAGModelGraph.h"


using namespace Gui;
using namespace DAG;

VertexProperty::VertexProperty()
    : rectangle(new RectItem())
    , point(new QGraphicsEllipseItem())
    , visibleIcon(new QGraphicsPixmapItem())
    , stateIcon(new QGraphicsPixmapItem())
    , icon(new QGraphicsPixmapItem())
    , text(new QGraphicsTextItem())
{
    // set z values.
    this->rectangle->setZValue(-1000.0);
    this->point->setZValue(1000.0);
    this->visibleIcon->setZValue(0.0);
    this->stateIcon->setZValue(0.0);
    this->icon->setZValue(0.0);
    this->text->setZValue(0.0);
}

EdgeProperty::EdgeProperty() = default;

namespace
{
template<class Tag, class Key>
bool containsKey(const GraphLinkContainer& container, const Key& key)
{
    const auto& index = container.get<Tag>();
    return index.find(key) != index.end();
}

template<class Tag, class Key>
const GraphLinkRecord& findByKey(const GraphLinkContainer& container, const Key& key)
{
    const auto& index = container.get<Tag>();
    auto it = index.find(key);
    assert(it != index.end());
    return *it;
}

template<class Tag, class Key>
void eraseByKey(GraphLinkContainer& container, const Key& key)
{
    auto& index = container.get<Tag>();
    auto it = index.find(key);
    assert(it != index.end());
    index.erase(it);
}
}  // namespace

bool Gui::DAG::hasRecord(const App::DocumentObject* dObjectIn, const GraphLinkContainer& containerIn)
{
    return containsKey<GraphLinkRecord::ByDObject>(containerIn, dObjectIn);
}

bool Gui::DAG::hasRecord(
    const ViewProviderDocumentObject* VPDObjectIn,
    const GraphLinkContainer& containerIn
)
{
    return containsKey<GraphLinkRecord::ByVPDObject>(containerIn, VPDObjectIn);
}

const GraphLinkRecord& Gui::DAG::findRecord(Vertex vertexIn, const GraphLinkContainer& containerIn)
{
    return findByKey<GraphLinkRecord::ByVertex>(containerIn, vertexIn);
}

const GraphLinkRecord& Gui::DAG::findRecord(
    const App::DocumentObject* dObjectIn,
    const GraphLinkContainer& containerIn
)
{
    return findByKey<GraphLinkRecord::ByDObject>(containerIn, dObjectIn);
}

const GraphLinkRecord& Gui::DAG::findRecord(
    const ViewProviderDocumentObject* VPDObjectIn,
    const GraphLinkContainer& containerIn
)
{
    return findByKey<GraphLinkRecord::ByVPDObject>(containerIn, VPDObjectIn);
}

const GraphLinkRecord& Gui::DAG::findRecord(const RectItem* rectIn, const GraphLinkContainer& containerIn)
{
    return findByKey<GraphLinkRecord::ByRectItem>(containerIn, rectIn);
}

const GraphLinkRecord& Gui::DAG::findRecord(
    const std::string& stringIn,
    const GraphLinkContainer& containerIn
)
{
    return findByKey<GraphLinkRecord::ByUniqueName>(containerIn, stringIn);
}

void Gui::DAG::eraseRecord(const ViewProviderDocumentObject* VPDObjectIn, GraphLinkContainer& containerIn)
{
    eraseByKey<GraphLinkRecord::ByVPDObject>(containerIn, VPDObjectIn);
}
