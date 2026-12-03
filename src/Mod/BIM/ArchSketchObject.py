# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2018 Paul Lee
# SPDX-FileNotice: Part of the FreeCAD project.

################################################################################
#                                                                              #
#   FreeCAD is free software: you can redistribute it and/or modify            #
#   it under the terms of the GNU Lesser General Public License as             #
#   published by the Free Software Foundation, either version 2.1              #
#   of the License, or (at your option) any later version.                     #
#                                                                              #
#   FreeCAD is distributed in the hope that it will be useful,                 #
#   but WITHOUT ANY WARRANTY; without even the implied warranty                #
#   of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.                    #
#   See the GNU Lesser General Public License for more details.                #
#                                                                              #
#   You should have received a copy of the GNU Lesser General Public           #
#   License along with FreeCAD. If not, see https://www.gnu.org/licenses       #
#                                                                              #
################################################################################

import Part, DraftVecUtils
import DraftGeomUtils
from PySide.QtCore import QT_TRANSLATE_NOOP


def getSketchDefiningEdges(sketch, selected_edges=[], supported_geometry=None):
    import Part
    import Sketcher

    if supported_geometry is None:
        supported_geometry = (Part.LineSegment, Part.Circle, Part.ArcOfCircle, Part.Ellipse)

    edges = []

    for index, facade in enumerate(sketch.GeometryFacadeList):
        if selected_edges:
            if str(index) not in selected_edges:
                continue
        elif facade.Construction:
            continue

        if isinstance(facade.Geometry, supported_geometry):
            edges.append(facade.Geometry.toShape())

    external_geometry = sketch.ExternalGeo
    for index, geometry in enumerate(external_geometry[2:], start=2):
        facade = Sketcher.ExternalGeometryFacade(geometry)
        geo_id = -index - 1

        if not facade.Ref:
            continue

        if facade.testFlag("Missing"):
            continue

        if selected_edges:
            if str(geo_id) not in selected_edges:
                continue
        elif not facade.testFlag("Defining"):
            continue

        if isinstance(facade.Geometry, supported_geometry):
            edges.append(facade.Geometry.toShape())

    return edges


class ArchSketchObject:

    def __init__(self, obj):
        pass


class ArchSketch(ArchSketchObject):

    GeomSupported = (Part.LineSegment, Part.Circle, Part.ArcOfCircle,
                     Part.Ellipse)


    def __init__(self, obj):
        pass


def getSketchConstraintsInfo(sk,idList=None,type=None):  # 'PointOnObject'

      if idList:
          id = idList
      elif type:
          id = getSketchConstraintsIDsByType(sk, type)
      else:
          return (None, None, None, None, None)
      constraintsInfo = None
      constraintsContent = []
      constraintsFirstLst = []
      constraintsFirstPosLst = []
      constraintsSecondLst = []
      constraintsSecondPosLst = []
      for i in id:
          ci = sk.Constraints[i]
          ciFirst = ci.First
          ciFirstPos = ci.FirstPos
          ciSecond = ci.Second
          ciSecondPos = ci.SecondPos
          constraintsContentI = [(ciFirst,ciFirstPos),(ciSecond,ciSecondPos)]
          constraintsContent.append(constraintsContentI)
          constraintsFirstLst.append(ciFirst)
          constraintsFirstPosLst.append(ciFirstPos)
          constraintsSecondLst.append(ciSecond)
          constraintsSecondPosLst.append(ciSecondPos)
      return (constraintsContent, constraintsFirstLst, constraintsFirstPosLst,
              constraintsSecondLst, constraintsSecondPosLst)


def getSketchConstraintsIDsByType(sketch, type=None):

    constraintsType = ["Block", "Coincident", "DistanceX", "DistanceY",
                       "PointOnObject"]

    if type not in constraintsType:
        return None
    constraintsIDsList = []
    skConstraints = sketch.Constraints
    i = 0
    for skConstraintsI in skConstraints:
        if skConstraintsI.Type == type:
            constraintsIDsList.append(i)
        i += 1
    return constraintsIDsList


def getSketchSortedClEdgesOrder(sketch, archSketchEdges=None,
                                propSetUuid=None):

    skGeom = sketch.Geometry
    skGeomEdgesSet = []
    if hasattr(sketch, 'ShapeList') and sketch.ShapeList:
        skGeomEdgesFullSet = sketch.ShapeList
        archSketchShape = True
    else:
        skGeomEdgesFullSet = []
        archSketchShape = False

    for c, i in enumerate(skGeom):
        if not archSketchShape:
            skGeomEdge = i.toShape()
            skGeomEdgesFullSet.append(skGeomEdge)

        if isinstance(i, ArchSketch.GeomSupported):
            wallAxisStatus = None
            if archSketchEdges:
                wallAxisStatus = str(c) in archSketchEdges
            elif hasattr(sketch, 'Proxy') and hasattr(sketch.Proxy,
                                          'getEdgeTagDictSyncWallStatus'):
                skProxy = sketch.Proxy
                wallAxisStatus = skProxy.getEdgeTagDictSyncWallStatus(sketch,
                                         tag=i.Tag, role='wallAxis',
                                         propSetUuid=propSetUuid)
            else:
                if hasattr(i, 'Construction'):
                    construction = i.Construction
                elif hasattr(sketch, 'getConstruction'):
                    construction = sketch.getConstruction(c)
                if not construction:
                    wallAxisStatus = True
            if wallAxisStatus:
                skGeomEdgesSet.append(skGeomEdgesFullSet[c])
    return getSortedClEdgesOrder(skGeomEdgesSet, skGeomEdgesFullSet)


def getSortedClEdgesOrder(skGeomEdgesSet, skGeomEdgesFullSet=None):

    skGeomEdgesSorted = Part.getSortedClusters(skGeomEdgesSet)
    if skGeomEdgesFullSet is None:
        skGeomEdgesFullSet = skGeomEdgesSet #  .copy()
    clEdgePartnerIndex = []
    clEdgeSameIndex = []
    clEdgeEqualIndex = []
    clEdgePartnerIndexFlat = []
    clEdgeSameIndexFlat = []
    clEdgeEqualIndexFlat = []

    for h, c in enumerate(skGeomEdgesSorted):
        clEdgePartnerIndex.append([])
        clEdgeSameIndex.append([])
        clEdgeEqualIndex.append([])
        for a in c:
            clEdgePartnerIndex[h].append(None)
            clEdgeSameIndex[h].append(None)
            clEdgeEqualIndex[h].append(None)

        for i, skGeomEdgesSortedI in enumerate(c):
            for j, skGeomEdgesI in enumerate(skGeomEdgesFullSet):
                if skGeomEdgesI: # is not None / i.e. Construction Geometry
                    if j not in clEdgePartnerIndexFlat:
                        if skGeomEdgesSortedI.isPartner(skGeomEdgesI):
                            clEdgePartnerIndex[h][i] = j
                            clEdgePartnerIndexFlat.append(j)

                    if j not in clEdgeSameIndexFlat:
                        if skGeomEdgesSortedI.isSame(skGeomEdgesI):
                            clEdgeSameIndex[h][i] = j
                            clEdgeSameIndexFlat.append(j)

                    if j not in clEdgeEqualIndexFlat:
                        if skGeomEdgesSortedI.isEqual(skGeomEdgesI):
                            clEdgeEqualIndex[h][i] = j
                            clEdgeEqualIndexFlat.append(j)

            if clEdgePartnerIndex[h][i] == None:
                clEdgePartnerIndexFlat.append(None)
            if clEdgeSameIndex[h][i] == None:
                clEdgeSameIndexFlat.append(None)
            if clEdgeEqualIndex[h][i] == None:
                clEdgeEqualIndexFlat.append(None)

    return (clEdgePartnerIndex, clEdgeSameIndex, clEdgeEqualIndex,
            clEdgePartnerIndexFlat, clEdgeSameIndexFlat, clEdgeEqualIndexFlat)


def sortSketchAlign(sketch,edgeAlignList,archSketchEdges=None,default=None):

    sortedIndexes = getSketchSortedClEdgesOrder(sketch, archSketchEdges)
    alignsList = sortAlign(edgeAlignList, sortedIndexes,default=default)
    return alignsList


def sortAlign(edgeAlignList, sortedIndexes, default=None):

    clEdgeSameIndexFlat = sortedIndexes[4]
    alignsList = []
    alignList = ["Left", "Right", "Center"]
    if default not in alignList:
        default = None
    for i in clEdgeSameIndexFlat:
        try:
            curAlign = edgeAlignList[i]
        except:
            curAlign = default
        if curAlign and (curAlign not in alignList):
            curAlign = None
        alignsList.append(curAlign)
    return alignsList


def sortSketchWidth(sketch,edgeWidthList,archSketchEdges=None,default=None):

    sortedIndexes = getSketchSortedClEdgesOrder(sketch, archSketchEdges)
    widthList = sortWidth(edgeWidthList, sortedIndexes, default=default)
    return widthList


def sortWidth(edgeWidthList, sortedIndexes, default=None):

    clEdgeSameIndexFlat = sortedIndexes[4]
    widthList = []
    for i in clEdgeSameIndexFlat:
        try:
            curWidth = edgeWidthList[i]
            if not curWidth and default:
                curWidth = default
        except:
            curWidth = default  # ArchWall default: Width/OverrideWidth[0]
        widthList.append(curWidth)
    return widthList


def sortSketchOffset(sketch,edgeOffsetList,archSketchEdges=None,default=None):

    sortedIndexes = getSketchSortedClEdgesOrder(sketch, archSketchEdges)
    offsetList = sortOffset(edgeOffsetList, sortedIndexes, default=default)
    return offsetList


def sortOffset(edgeOffsetList, sortedIndexes, default=None):

    clEdgeSameIndexFlat = sortedIndexes[4]
    offsetList = []
    for i in clEdgeSameIndexFlat:
        try:
            curOffset = edgeOffsetList[i]
            if not curOffset and default:  #0
                curOffset = default
        except:
            if default:
                curOffset = default
            else:
                curOffset = None
        offsetList.append(curOffset)
    return offsetList


def getSketchEdges(sketch,indexes):

    edges = []
    if hasattr(sketch,'ShapeList') and sketch.ShapeList:
        useShapelist = True
    else:
        useShapelist = False
    for i in indexes:
        if useShapelist:
            edge = Part.Shape(sketch.ShapeList[i]).Edges[0]  # Only 1 edge
        else:
            edge = sketch.Geometry[i].toShape()
        edges.append(edge)
    return edges


def getSketchWallEdges(sk, indexes, propSetUuid=None, overrideWidth=None,
                       overrideAlign=None, overrideOffset=None, dWidth=None,
                       dAlign=None, dOffset=None):

    if indexes:
        axisEdges = getSketchEdges(sk, indexes)
    else:
        return None
    if not axisEdges:
        return None
    wallEdges = []
    skPlacement = sk.Placement  # Get Sketch's placement to restore later
    for i, axisEdge in zip(indexes, axisEdges):
        axisEdge.Placement = skPlacement.multiply(axisEdge.Placement)
        normal = DraftGeomUtils.get_shape_normal(sk.Shape)
        if isinstance(axisEdge.Curve, (Part.Circle, Part.Ellipse)):
            dvec = axisEdge.Vertexes[0].Point.sub(axisEdge.Curve.Center)
        else:
            dvec = DraftGeomUtils.vec(axisEdge).cross(normal)
        if not DraftVecUtils.isNull(dvec):
            dvec.normalize()
        if (hasattr(sk, "Proxy") and
                hasattr(sk.Proxy, "getWidth") and
                hasattr(sk.Proxy, "getAlign") and
                hasattr(sk.Proxy, "getOffset")
        ):
            w = [sk.Proxy.getWidth(sk,None,index=i,propSetUuid=propSetUuid)]
            a = [sk.Proxy.getAlign(sk,None,index=i,propSetUuid=propSetUuid)]
            o = [sk.Proxy.getOffset(sk,None,index=i,propSetUuid=propSetUuid)]
        else:
            w = sortSketchWidth(sk, overrideWidth, [str(i)], dWidth)
            a = sortSketchAlign(sk, overrideAlign, [str(i)], dAlign)
            o = sortSketchOffset(sk, overrideOffset, [str(i)], dOffset)
        curAligns = a[0]
        if curAligns == "Right":
            dvec = dvec.negative()
        wNe2 = DraftGeomUtils.offsetWire(axisEdge, dvec, bind=False,
                                         occ=False, widthList=w,
                                         offsetMode=None, alignList=a,
                                         normal=normal,
                                         basewireOffset=o,
                                         wireNedge=True,
        )
        wNe1 = DraftGeomUtils.offsetWire(axisEdge, dvec, bind=False,
                                         occ=False, widthList=w,
                                         offsetMode="BasewireMode",
                                         alignList=a,
                                         normal=normal,
                                         basewireOffset=o,
                                         wireNedge=True,
        )
        w2 = wNe2[0]
        w1 = wNe1[0]
        wallEdgesI = (w2,w1)
        wallEdges.append(wallEdgesI)
    return wallEdges


