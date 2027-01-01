# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2011 Yorik van Havre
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

__title__ = "FreeCAD Wall"
__author__ = "Yorik van Havre"
__url__ = "https://www.freecad.org"

## @package ArchWall
#  \ingroup ARCH
#  \brief The Wall object and tools
#
#  This module provides tools to build Wall objects.  Walls are simple objects,
#  usually vertical, typically obtained by giving a thickness to a base line,
#  then extruding it vertically.

"""This module provides tools to build Wall objects.  Walls are simple
objects, usually vertical, typically obtained by giving a thickness to a base
line, then extruding it vertically.

Examples
--------
TODO put examples here.

"""

import math

import FreeCAD
import ArchCommands
import ArchComponent
import ArchSketchObject
import Draft
import DraftVecUtils

from FreeCAD import Vector
from draftutils import params

if FreeCAD.GuiUp:
    from PySide import QtCore, QtGui
    from PySide.QtCore import QT_TRANSLATE_NOOP
    import FreeCADGui
    import draftguitools.gui_trackers as DraftTrackers
    from draftutils.translate import translate
else:
    # \cond
    def translate(ctxt, txt):
        return txt

    def QT_TRANSLATE_NOOP(ctxt, txt):
        return txt

    # \endcond


def mergeShapes(w1, w2):
    """Not currently implemented.

    Return a Shape built on two walls that share same properties and have a
    coincident endpoint.
    """

    if not areSameWallTypes([w1, w2]):
        return None
    if (not hasattr(w1.Base, "Shape")) or (not hasattr(w2.Base, "Shape")):
        return None
    if w1.Base.Shape.Faces or w2.Base.Shape.Faces:
        return None

    # TODO fix this
    return None

    eds = w1.Base.Shape.Edges + w2.Base.Shape.Edges
    import DraftGeomUtils

    w = DraftGeomUtils.findWires(eds)
    if len(w) == 1:
        # print("found common wire")
        normal, length, width, height = w1.Proxy.getDefaultValues(w1)
        print(w[0].Edges)
        sh = w1.Proxy.getBase(w1, w[0], normal, width, height)
        print(sh)
        return sh
    return None


def areSameWallTypes(walls):
    """Check if a list of walls have the same height, width and alignment.

    Parameters
    ----------
    walls: list of <ArchComponent.Component>

    Returns
    -------
    bool
        True if the walls have the same height, width and alignment, False if
        otherwise.
    """

    for att in ["Width", "Height", "Align"]:
        value = None
        for w in walls:
            if not hasattr(w, att):
                return False
            if not value:
                value = getattr(w, att)
            else:
                if type(value) == float:
                    if round(value, Draft.precision()) != round(getattr(w, att), Draft.precision()):
                        return False
                else:
                    if value != getattr(w, att):
                        return False
    return True


class _Wall(ArchComponent.Component):
    """The Wall object.

    Turns a <App::FeaturePython> into a wall object, then uses a
    <Part::Feature> to create the wall's shape.

    Walls are simple objects, usually vertical, typically obtained by giving a
    thickness to a base line, then extruding it vertically.

    Parameters
    ----------
    obj: <App::FeaturePython>
        The object to turn into a wall. Note that this is not the object that
        forms the basis for the new wall's shape. That is given later.
    """

    def __init__(self, obj):
        ArchComponent.Component.__init__(self, obj)
        self.Type = "Wall"
        self.setProperties(obj)
        obj.IfcType = "Wall"

    def setProperties(self, obj):
        """Give the wall its wall specific properties, such as its alignment.

        You can learn more about properties here:
        https://wiki.freecad.org/property

        parameters
        ----------
        obj: <part::featurepython>
            The object to turn into a wall.
        """

        lp = obj.PropertiesList
        if not "Length" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "Length",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The length of this wall.\nEditable only if this wall's baseline is a Draft line, an unconstrained sketch with a single line, or none.",
                ),
                locked=True,
            )
        if not "Width" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "Width",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The width of this wall.\nIgnored if this wall is based on a solid or a face.",
                ),
                locked=True,
            )

        # To be combined into Width when PropertyLengthList is available
        if not "OverrideWidth" in lp:
            obj.addProperty(
                "App::PropertyFloatList",
                "OverrideWidth",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "This overrides Width attribute to set width of each segment of wall.  Disabled and ignored if Base object (ArchSketch) provides Widths information, with getWidths() method  (If a value is zero, the value of 'Width' will be followed).  [ENHANCEMENT by ArchSketch] GUI 'Edit Wall Segment Width' Tool is provided in external SketchArch Add-on to let users to set the values interactively.  'Toponaming-Tolerant' if ArchSketch is used in Base (and SketchArch Add-on is installed).  Warning : Not 'Toponaming-Tolerant' if just Sketch is used.",
                ),
                locked=True,
            )  # see DraftGeomUtils.offsetwire()
        if not "OverrideAlign" in lp:
            obj.addProperty(
                "App::PropertyStringList",
                "OverrideAlign",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "This overrides Align attribute to set align of each segment of wall.  Disabled and ignored if Base object (ArchSketch) provides Aligns information, with getAligns() method  (If a value is not 'Left, Right, Center', the value of 'Align' will be followed).  [ENHANCEMENT by ArchSketch] GUI 'Edit Wall Segment Align' Tool is provided in external SketchArch Add-on to let users to set the values interactively.  'Toponaming-Tolerant' if ArchSketch is used in Base (and SketchArch Add-on is installed).  Warning : Not 'Toponaming-Tolerant' if just Sketch is used.",
                ),
                locked=True,
            )  # see DraftGeomUtils.offsetwire()
        if not "OverrideOffset" in lp:
            obj.addProperty(
                "App::PropertyFloatList",
                "OverrideOffset",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "This overrides Offset attribute to set offset of each segment of wall.  Disabled and ignored if Base object (ArchSketch) provides Offsets information, with getOffsets() method  (If a value is zero, the value of 'Offset' will be followed).  [ENHANCED by ArchSketch] GUI 'Edit Wall Segment Offset' Tool is provided in external Add-on ('SketchArch') to let users to select the edges interactively.  'Toponaming-Tolerant' if ArchSketch is used in Base (and SketchArch Add-on is installed).  Warning : Not 'Toponaming-Tolerant' if just Sketch is used. Property is ignored if Base ArchSketch provided the selected edges. ",
                ),
                locked=True,
            )  # see DraftGeomUtils.offsetwire()
        if not "Height" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "Height",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The height of this wall.\nKeep 0 to automatically match the height of the enclosing Level or Building.\nIgnored if this wall is based on a solid.",
                ),
                locked=True,
            )
        if not "Area" in lp:
            obj.addProperty(
                "App::PropertyArea",
                "Area",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property", "The area of this wall as a simple Height * Length calculation"
                ),
                locked=True,
            )
            obj.setEditorMode("Area", 1)
        if not "Align" in lp:
            obj.addProperty(
                "App::PropertyEnumeration",
                "Align",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The alignment of this wall on its base object, if applicable.",
                ),
                locked=True,
            )
            obj.Align = ["Left", "Right", "Center"]
        if not "Normal" in lp:
            obj.addProperty(
                "App::PropertyVector",
                "Normal",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The normal extrusion direction of this object (keep (0,0,0) for automatic normal)",
                ),
                locked=True,
            )
        if not "Face" in lp:
            obj.addProperty(
                "App::PropertyInteger",
                "Face",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property", "The face number of the base object used to build this wall"
                ),
                locked=True,
            )
        if not "Offset" in lp:
            obj.addProperty(
                "App::PropertyDistance",
                "Offset",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "The offset between this wall and its baseline (only for left and right alignments). Disabled and ignored if Base object (ArchSketch) provides the information.",
                ),
                locked=True,
            )

        # See getExtrusionData(), removeSplitters are no longer used
        # if not "Refine" in lp:
        #    obj.addProperty("App::PropertyEnumeration","Refine","Wall",QT_TRANSLATE_NOOP("App::Property","Select whether or not and the method to remove splitter of the Wall. Currently Draft removeSplitter and Part removeSplitter available but may not work on complex sketch."), locked=True)
        #    obj.Refine = ['No','DraftRemoveSplitter','PartRemoveSplitter']
        # TODO - To implement in Arch Component ?

        if not "MakeBlocks" in lp:
            obj.addProperty(
                "App::PropertyBool",
                "MakeBlocks",
                "Blocks",
                QT_TRANSLATE_NOOP("App::Property", "Enable this to make the wall generate blocks"),
                locked=True,
            )
        if not "BlockLength" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "BlockLength",
                "Blocks",
                QT_TRANSLATE_NOOP("App::Property", "The length of each block"),
                locked=True,
            )
        if not "BlockHeight" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "BlockHeight",
                "Blocks",
                QT_TRANSLATE_NOOP("App::Property", "The height of each block"),
                locked=True,
            )
        if not "OffsetFirst" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "OffsetFirst",
                "Blocks",
                QT_TRANSLATE_NOOP(
                    "App::Property", "The horizontal offset of the first line of blocks"
                ),
                locked=True,
            )
        if not "OffsetSecond" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "OffsetSecond",
                "Blocks",
                QT_TRANSLATE_NOOP(
                    "App::Property", "The horizontal offset of the second line of blocks"
                ),
                locked=True,
            )
        if not "Joint" in lp:
            obj.addProperty(
                "App::PropertyLength",
                "Joint",
                "Blocks",
                QT_TRANSLATE_NOOP("App::Property", "The size of the joints between each block"),
                locked=True,
            )
        if not "CountEntire" in lp:
            obj.addProperty(
                "App::PropertyInteger",
                "CountEntire",
                "Blocks",
                QT_TRANSLATE_NOOP("App::Property", "The number of entire blocks"),
                locked=True,
            )
            obj.setEditorMode("CountEntire", 1)
        if not "CountBroken" in lp:
            obj.addProperty(
                "App::PropertyInteger",
                "CountBroken",
                "Blocks",
                QT_TRANSLATE_NOOP("App::Property", "The number of broken blocks"),
                locked=True,
            )
            obj.setEditorMode("CountBroken", 1)
        if not "ArchSketchData" in lp:
            obj.addProperty(
                "App::PropertyBool",
                "ArchSketchData",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Use Base ArchSketch (if used) data (e.g. widths, aligns, offsets) instead of Wall's properties",
                ),
                locked=True,
            )
            obj.ArchSketchData = True
        if not "ArchSketchEdges" in lp:
            obj.addProperty(
                "App::PropertyStringList",
                "ArchSketchEdges",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Selected edges (or group of edges) of the base Sketch/ArchSketch, to use in creating the shape of this Arch Wall (instead of using all the Base Sketch/ArchSketch's edges by default).  Input are index numbers of edges or groups.  Disabled and ignored if Base object (ArchSketch) provides selected edges (as Wall Axis) information, with getWallBaseShapeEdgesInfo() method.  [ENHANCEMENT by ArchSketch] GUI 'Edit Wall Segment' Tool is provided in external SketchArch Add-on to let users to (de)select the edges interactively.  'Toponaming-Tolerant' if ArchSketch is used in Base (and SketchArch Add-on is installed).  Warning : Not 'Toponaming-Tolerant' if just Sketch is used.",
                ),
                locked=True,
            )
        if not hasattr(obj, "ArchSketchPropertySet"):
            obj.addProperty(
                "App::PropertyEnumeration",
                "ArchSketchPropertySet",
                "Wall",
                QT_TRANSLATE_NOOP(
                    "App::Property",
                    "Select User Defined PropertySet to use in creating variant shape, layers of the Arch Wall with same ArchSketch ",
                ),
                locked=True,
            )
            obj.ArchSketchPropertySet = ["Default"]
        if not hasattr(self, "ArchSkPropSetPickedUuid"):  # 'obj.Proxy', 'self' not works ?
            self.ArchSkPropSetPickedUuid = ""
        if not hasattr(self, "ArchSkPropSetListPrev"):
            self.ArchSkPropSetListPrev = []
        self.connectEdges = []

    def dumps(self):
        dump = super().dumps()
        if not isinstance(dump, tuple):
            dump = (dump,)  # Python Tuple With One Item
        dump = dump + (self.ArchSkPropSetPickedUuid, self.ArchSkPropSetListPrev)
        return dump

    def loads(self, state):
        self.Type = "Wall"
        if state == None:
            return
        elif state[0] == "W":  # state[1] == 'a', behaviour before 2024.11.28
            return
        elif state[0] == "Wall":
            self.ArchSkPropSetPickedUuid = state[1]
            self.ArchSkPropSetListPrev = state[2]
        elif state[0] != "Wall":  # model before merging super.dumps/loads()
            self.ArchSkPropSetPickedUuid = state[0]
            self.ArchSkPropSetListPrev = state[1]

    def onDocumentRestored(self, obj):
        """Method run when the document is restored. Re-adds the Arch component, and Arch wall properties."""

        import DraftGeomUtils
        from draftutils.messages import _log

        ArchComponent.Component.onDocumentRestored(self, obj)
        self.setProperties(obj)

        # In V1.0 the handling of wall normals has changed. As a result existing
        # walls with their Normal set to [0, 0, 0], based on wires or faces with
        # a shape normal pointing towards -Z, would be extruded in that direction
        # instead of towards +Z as before. To avoid this their Normal property is
        # changed to [0, 0, 1].
        if (
            FreeCAD.ActiveDocument.getProgramVersion() < "0.22"
            and obj.Normal == Vector(0, 0, 0)
            and hasattr(obj.Base, "Shape")
            and not obj.Base.Shape.Solids
            and obj.Face == 0
            and not obj.Base.isDerivedFrom("Sketcher::SketchObject")
            and DraftGeomUtils.get_shape_normal(obj.Base.Shape) != Vector(0, 0, 1)
        ):
            obj.Normal = Vector(0, 0, 1)
            _log(
                "v1.0, "
                + obj.Name
                + ", "
                + "changed 'Normal' to [0, 0, 1] to preserve extrusion direction"
            )

        if (
            hasattr(obj, "ArchSketchData")
            and obj.ArchSketchData
            and Draft.getType(obj.Base) == "ArchSketch"
        ):
            if hasattr(obj, "Width"):  # TODO need test?
                obj.setEditorMode("Width", ["ReadOnly"])
            if hasattr(obj, "Align"):
                obj.setEditorMode("Align", ["ReadOnly"])
            if hasattr(obj, "Offset"):
                obj.setEditorMode("Offset", ["ReadOnly"])
            if hasattr(obj, "OverrideWidth"):
                obj.setEditorMode("OverrideWidth", ["ReadOnly"])
            if hasattr(obj, "OverrideAlign"):
                obj.setEditorMode("OverrideAlign", ["ReadOnly"])
            if hasattr(obj, "OverrideOffset"):
                obj.setEditorMode("OverrideOffset", ["ReadOnly"])
            if hasattr(obj, "ArchSketchEdges"):
                obj.setEditorMode("ArchSketchEdges", ["ReadOnly"])
            if hasattr(obj, "ArchSketchPropertySet"):
                obj.setEditorMode("ArchSketchPropertySet", 0)
        else:
            if hasattr(obj, "Width"):
                obj.setEditorMode("Width", 0)
            if hasattr(obj, "Align"):
                obj.setEditorMode("Align", 0)
            if hasattr(obj, "Offset"):
                obj.setEditorMode("Offset", 0)
            if hasattr(obj, "OverrideWidth"):
                obj.setEditorMode("OverrideWidth", 0)
            if hasattr(obj, "OverrideAlign"):
                obj.setEditorMode("OverrideAlign", 0)
            if hasattr(obj, "OverrideOffset"):
                obj.setEditorMode("OverrideOffset", 0)
            if hasattr(obj, "ArchSketchEdges"):
                obj.setEditorMode("ArchSketchEdges", 0)
            if hasattr(obj, "ArchSketchPropertySet"):
                obj.setEditorMode("ArchSketchPropertySet", ["ReadOnly"])

    def execute(self, obj):
        """Method run when the object is recomputed.

        Extrude the wall from the Base shape if possible. Processe additions
        and subtractions. Assign the resulting shape as the shape of the wall.

        Add blocks if the MakeBlocks property is assigned. If the Base shape is
        a mesh, just copy the mesh.
        """

        if self.clone(obj):
            return

        # Wall can do without Base, validity to be tested in getExtrusionData()
        # Remarked out ensureBase() below
        # if not self.ensureBase(obj):
        #    return

        import Part
        import DraftGeomUtils

        base = None
        pl = obj.Placement

        # PropertySet support
        propSetPickedUuidPrev = self.ArchSkPropSetPickedUuid
        propSetListPrev = self.ArchSkPropSetListPrev
        propSetSelectedNamePrev = obj.ArchSketchPropertySet
        propSetSelectedNameCur = None
        propSetListCur = None
        if Draft.getType(obj.Base) == "ArchSketch":
            baseProxy = obj.Base.Proxy
            if hasattr(baseProxy, "getPropertySet"):
                # get full list of PropertySet
                propSetListCur = baseProxy.getPropertySet(obj.Base)
                # get updated name (if any) of the selected PropertySet
                propSetSelectedNameCur = baseProxy.getPropertySet(
                    obj.Base, propSetUuid=propSetPickedUuidPrev
                )
        if propSetSelectedNameCur:  # True if selection is not deleted
            if propSetListPrev != propSetListCur:
                obj.ArchSketchPropertySet = propSetListCur
                obj.ArchSketchPropertySet = propSetSelectedNameCur
                self.ArchSkPropSetListPrev = propSetListCur
            # elif propSetListPrev == propSetListCur:
            # pass  #nothing to do in this case
            # but if below, though (propSetListPrev == propSetListCur)
            elif propSetSelectedNamePrev != propSetSelectedNameCur:
                obj.ArchSketchPropertySet = propSetSelectedNameCur
        else:  # True if selection is deleted
            if propSetListCur:
                if propSetListPrev != propSetListCur:
                    obj.ArchSketchPropertySet = propSetListCur
                    obj.ArchSketchPropertySet = "Default"
                # else:  # Seems no need ...
                # obj.PropertySet = 'Default'

        self.joint_enabled = False
        extdata = self.getExtrusionData(obj)
        if extdata:
            base_faces = extdata[0]
            extv = extdata[2].Rotation.multVec(extdata[1])

            # Normalize geometry: getExtrusionData can return a single face or a list of faces.
            # Normalize it to always be a list to simplify the logic below.
            if not isinstance(base_faces, list):
                base_faces = [base_faces]

            # Determine the fusion strategy: solids should only be fused if the base is a Sketch and
            # it is not a multi-layer wall.
            should_fuse_solids = False
            if obj.Base and obj.Base.isDerivedFrom("Sketcher::SketchObject"):
                is_multi_layer = (
                    hasattr(obj, "Material")
                    and obj.Material
                    and hasattr(obj.Material, "Materials")
                    and obj.Material.Materials
                )
                if not is_multi_layer:
                    if not self.joint_enabled:
                        should_fuse_solids = True

            # Generate solids
            solids = []
            for face in base_faces:
                face.Placement = extdata[2].multiply(face.Placement)
                solids.append(face.extrude(extv))

            # Apply the fusion strategy
            if should_fuse_solids:
                fused_shape = None
                for solid in solids:
                    fused_shape = fused_shape.fuse(solid) if fused_shape else solid
                base = fused_shape
            else:
                base = Part.makeCompound(solids)
        if obj.Base:
            if hasattr(obj.Base, "Shape"):
                if obj.Base.Shape.isNull():
                    return
                if not obj.Base.Shape.isValid():
                    if not obj.Base.Shape.Solids:
                        # let pass invalid objects if they have solids...
                        return
                elif obj.Base.Shape.Solids:
                    base = Part.Shape(obj.Base.Shape)

            elif obj.Base.isDerivedFrom("Mesh::Feature"):
                if obj.Base.Mesh.isSolid():
                    if obj.Base.Mesh.countComponents() == 1:
                        sh = ArchCommands.getShapeFromMesh(obj.Base.Mesh)
                        if sh.isClosed() and sh.isValid() and sh.Solids and (not sh.isNull()):
                            base = sh
                        else:
                            FreeCAD.Console.PrintWarning(
                                translate("Arch", "This mesh is an invalid solid") + "\n"
                            )
                            obj.Base.ViewObject.show()
        # Blocks calculation
        if hasattr(obj, "MakeBlocks") and hasattr(self, "basewires"):
            if obj.MakeBlocks and self.basewires and extdata and obj.Width and obj.Height:
                blocks = self._make_blocks(obj, base_faces[0], extv)
                if blocks is not None:
                    base = blocks
        if not base:
            # FreeCAD.Console.PrintError(translate("Arch","Error: Invalid base object")+"\n")
            # return
            # walls can be made of only a series of additions and have no base shape
            base = Part.Shape()
        base = self.processSubShapes(obj, base, pl)
        self.applyShape(obj, base, pl)

        # Check if there is base, and if width and height is provided or not
        # Provide users message below to check the setting of the Wall object
        if base.isNull() and (self.noWidths or self.noHeight):
            FreeCAD.Console.PrintWarning(
                translate(
                    "Arch",
                    "Cannot create or update {0} as its length, height or width is zero, and there are no solids in its additions",
                ).format(obj.Label)
                + "\n"
            )

        # count blocks
        if hasattr(obj, "MakeBlocks"):
            if obj.MakeBlocks:
                fvol = obj.BlockLength.Value * obj.BlockHeight.Value * obj.Width.Value
                if fvol:
                    # print("base volume:",fvol)
                    # for s in base.Solids:
                    # print(abs(s.Volume - fvol))
                    ents = [s for s in base.Solids if abs(s.Volume - fvol) < 1]
                    obj.CountEntire = len(ents)
                    obj.CountBroken = len(base.Solids) - len(ents)
                else:
                    obj.CountEntire = 0
                    obj.CountBroken = 0

        # set the length property
        if hasattr(self, "connectEdges") and self.connectEdges:
            l = float(0)
            for e in self.connectEdges:
                l += e.Length
            l = l / 2
            if self.layersNum:
                l = l / self.layersNum
            if not math.isclose(l, obj.Length.Value, rel_tol=0, abs_tol=1e-7):
                obj.Length = l

        # set the Area property
        obj.Area = obj.Length.Value * obj.Height.Value

    def onChanged(self, obj, prop):
        """Method called when the object has a property changed.

        If length has changed, extend the length of the Base object, if the
        Base object only has a single edge to extend.

        Also hide subobjects.

        Also call ArchComponent.Component.onChanged().

        Parameters
        ----------
        prop: string
            The name of the property that has changed.
        """

        if prop == "Length":
            if obj.Base and obj.Length.Value:
                if hasattr(obj.Base, "Shape"):
                    if len(obj.Base.Shape.Edges) == 1:
                        import DraftGeomUtils

                        e = obj.Base.Shape.Edges[0]
                        if DraftGeomUtils.geomType(e) == "Line":
                            if math.isclose(e.Length, obj.Length.Value, rel_tol=0, abs_tol=1e-7):
                                return
                            v = e.Vertexes[-1].Point.sub(e.Vertexes[0].Point)
                            v.normalize()
                            v.multiply(obj.Length.Value)
                            p2 = e.Vertexes[0].Point.add(v)
                            if Draft.getType(obj.Base) == "Wire":
                                obj.Base.End = p2
                            elif Draft.getType(obj.Base) in [
                                "Sketcher::SketchObject",
                                "ArchSketch",
                            ]:
                                # obj.Base.recompute() # Fix for the 'GeoId index out range' error. Not required in V1.1.
                                obj.Base.moveGeometry(
                                    0, 2, obj.Base.Placement.inverse().multVec(p2)
                                )
                            else:
                                FreeCAD.Console.PrintError(
                                    translate(
                                        "Arch",
                                        "Error: Unable to modify the base object of this wall",
                                    )
                                    + "\n"
                                )

        if prop == "ArchSketchPropertySet" and Draft.getType(obj.Base) == "ArchSketch":
            baseProxy = obj.Base.Proxy
            if hasattr(baseProxy, "getPropertySet"):
                uuid = baseProxy.getPropertySet(obj, propSetName=obj.ArchSketchPropertySet)
                self.ArchSkPropSetPickedUuid = uuid
        if (
            hasattr(obj, "ArchSketchData")
            and obj.ArchSketchData
            and Draft.getType(obj.Base) == "ArchSketch"
        ):
            if hasattr(obj, "Width"):
                obj.setEditorMode("Width", ["ReadOnly"])
            if hasattr(obj, "Align"):
                obj.setEditorMode("Align", ["ReadOnly"])
            if hasattr(obj, "Offset"):
                obj.setEditorMode("Offset", ["ReadOnly"])
            if hasattr(obj, "OverrideWidth"):
                obj.setEditorMode("OverrideWidth", ["ReadOnly"])
            if hasattr(obj, "OverrideAlign"):
                obj.setEditorMode("OverrideAlign", ["ReadOnly"])
            if hasattr(obj, "OverrideOffset"):
                obj.setEditorMode("OverrideOffset", ["ReadOnly"])
            if hasattr(obj, "ArchSketchEdges"):
                obj.setEditorMode("ArchSketchEdges", ["ReadOnly"])
            if hasattr(obj, "ArchSketchPropertySet"):
                obj.setEditorMode("ArchSketchPropertySet", 0)
        else:
            if hasattr(obj, "Width"):
                if hasattr(self, "multimaterialsWidth") and self.multimaterialsWidth:
                    obj.setEditorMode("Width", ["ReadOnly"])
                else:
                    obj.setEditorMode("Width", 0)
            if hasattr(obj, "Align"):
                obj.setEditorMode("Align", 0)
            if hasattr(obj, "Offset"):
                obj.setEditorMode("Offset", 0)
            if hasattr(obj, "OverrideWidth"):
                obj.setEditorMode("OverrideWidth", 0)
            if hasattr(obj, "OverrideAlign"):
                obj.setEditorMode("OverrideAlign", 0)
            if hasattr(obj, "OverrideOffset"):
                obj.setEditorMode("OverrideOffset", 0)
            if hasattr(obj, "ArchSketchEdges"):
                obj.setEditorMode("ArchSketchEdges", 0)
            if hasattr(obj, "ArchSketchPropertySet"):
                obj.setEditorMode("ArchSketchPropertySet", ["ReadOnly"])

        self.hideSubobjects(obj, prop)
        ArchComponent.Component.onChanged(self, obj, prop)

    def getFootprint(self, obj):
        """Get the faces that make up the base/foot of the wall.

        Returns
        -------
        list of <Part.Face>
            The faces that make up the foot of the wall.
        """

        faces = []
        if obj.Shape:
            for f in obj.Shape.Faces:
                if f.normalAt(0, 0).getAngle(FreeCAD.Vector(0, 0, -1)) < 0.01:
                    if abs(abs(f.CenterOfMass.z) - abs(obj.Shape.BoundBox.ZMin)) < 0.001:
                        faces.append(f)
        return faces

    def getExtrusionData(self, obj):
        """Get data needed to extrude the wall from a base object.

        take the Base object, and find a base face to extrude
        out, a vector to define the extrusion direction and distance.

        Rebase the base face to the (0,0,0) origin.

        Return the base face, rebased, with the extrusion vector, and the
        <Base.Placement> needed to return the face back to its original
        position.

        Returns
        -------
        tuple of (<Part.Face>, <Base.Vector>, <Base.Placement>)
            Tuple containing the base face, the vector for extrusion, and the
            placement needed to move the face back from the (0,0,0) origin.
        """

        import Part
        import DraftGeomUtils
        import ArchSketchObject

        propSetUuid = self.ArchSkPropSetPickedUuid

        # If ArchComponent.Component.getExtrusionData() can successfully get
        # extrusion data, just use that.
        data = ArchComponent.Component.getExtrusionData(self, obj)
        if data:
            if not isinstance(data[0], list):
                # multifuses not considered here
                return data
        length = obj.Length.Value
        # TODO currently layers were not supported when len(basewires) > 0	##( or 1 ? )

        self.noWidths = False
        self.noHeight = False
        width = 0
        # Get width of each edge segment from Base Objects if they store it
        # (Adding support in SketchFeaturePython, DWire...)
        widths = []  # [] or None are both False
        if (
            hasattr(obj, "ArchSketchData")
            and obj.ArchSketchData
            and Draft.getType(obj.Base) == "ArchSketch"
        ):
            if hasattr(obj.Base, "Proxy"):  # TODO Any need to test ?
                if hasattr(obj.Base.Proxy, "getWidths"):
                    # Return a list of Width corresponding to indexes of sorted
                    # edges of Sketch.
                    widths = obj.Base.Proxy.getWidths(obj.Base, propSetUuid=propSetUuid)
        # Get width of each edge/wall segment from ArchWall.OverrideWidth if
        # Base Object does not provide it
        if not widths:
            if obj.OverrideWidth or obj.Width:
                if obj.OverrideWidth:
                    overrideWidth = obj.OverrideWidth
                elif obj.Width:  # Unlike Align, Wall can have no width, see below.
                    overrideWidth = [obj.Width.Value]
                if obj.Base and obj.Base.isDerivedFrom("Sketcher::SketchObject"):
                    # If Base Object is ordinary Sketch (or when ArchSketch.getWidth() not implemented yet):-
                    # sort the width list in OverrrideWidth to correspond to indexes of sorted edges of Sketch
                    try:
                        import ArchSketchObject
                    except Exception:
                        print("ArchSketchObject add-on module is not installed yet")
                    try:
                        if obj.Width:
                            dWidth = obj.Width.Value
                        else:
                            dWidth = obj.OverrideWidth[0]  # use 1st value
                        widths = ArchSketchObject.sortSketchWidth(
                            obj.Base, overrideWidth, obj.ArchSketchEdges, default=dWidth
                        )
                    except Exception:
                        widths = overrideWidth
                else:
                    # If Base Object is not Sketch, but e.g. DWire, the width
                    # list in OverrrideWidth just correspond to sequential
                    # order of edges
                    widths = overrideWidth
            else:
                ## having no width is valid for walls so the user doesn't need to be warned
                ## it just disables extrusions and return none
                ## print ("Width & OverrideWidth & base.getWidths() should not be all 0 or None or [] empty list ")
                #
                # Having no width is valid for walls for a few cases, e.g.-
                # - it has Base with solid
                # - it has Additions
                # A message could be provided in the Report panel for users
                # to note if this is intended, then ignore extrusion afterwards,
                # i.e. return None.
                # Also should check Height.
                self.noWidths = True
                # return None

        # Set 'default' width - for filling in any item in the list == 0 or None
        if obj.Width.Value:
            width = obj.Width.Value
        else:
            width = 200  # 'Default' width value

        # Check height
        height = obj.Height.Value
        if not height:
            height = self.getParentHeight(obj)
        if not height:
            self.noHeight = True

        # Check width and height is provided or not
        if self.noWidths or self.noHeight:
            return None

        # Get align of each edge segment from Base Objects if they store it.
        # (Adding support in SketchFeaturePython, DWire...)
        aligns = []
        if (
            hasattr(obj, "ArchSketchData")
            and obj.ArchSketchData
            and Draft.getType(obj.Base) == "ArchSketch"
        ):
            if hasattr(obj.Base, "Proxy"):
                if hasattr(obj.Base.Proxy, "getAligns"):
                    # Return a list of Align corresponds to indexes of sorted
                    # edges of Sketch.
                    aligns = obj.Base.Proxy.getAligns(obj.Base, propSetUuid=propSetUuid)
        # Get align of each edge/wall segment from ArchWall.OverrideAlign if
        # Base Object does not provide it
        if not aligns:
            if obj.OverrideAlign:
                overrideAlign = obj.OverrideAlign
            else:
                overrideAlign = [obj.Align]
            if obj.Base and obj.Base.isDerivedFrom("Sketcher::SketchObject"):
                # If Base Object is ordinary Sketch (or when
                # ArchSketch.getAligns() not implemented yet):- sort the
                # align list in OverrideAlign to correspond to indexes of
                # sorted edges of Sketch
                try:
                    import ArchSketchObject
                except Exception:
                    print("ArchSketchObject add-on module is not installed yet")
                try:
                    dAlign = obj.Align
                    aligns = ArchSketchObject.sortSketchAlign(
                        obj.Base, overrideAlign, obj.ArchSketchEdges, default=dAlign
                    )
                except Exception:
                    aligns = overrideAlign
            else:
                # If Base Object is not Sketch, but e.g. DWire, the align
                # list in OverrideAlign just correspond to sequential order
                # of edges
                aligns = overrideAlign

        # Set 'default' align - for filling in any item in the list == 0 or None
        align = obj.Align  # or aligns[0]

        # Get offset of each edge segment from Base Objects if they store it
        # (Adding support in SketchFeaturePython, DWire...)
        offsets = []  # [] or None are both False
        if (
            hasattr(obj, "ArchSketchData")
            and obj.ArchSketchData
            and Draft.getType(obj.Base) == "ArchSketch"
        ):
            if hasattr(obj.Base, "Proxy"):
                if hasattr(obj.Base.Proxy, "getOffsets"):
                    # Return a list of Offset corresponding to indexes of sorted
                    # edges of Sketch.
                    offsets = obj.Base.Proxy.getOffsets(obj.Base, propSetUuid=propSetUuid)
        # Get offset of each edge/wall segment from ArchWall.OverrideOffset if
        # Base Object does not provide it
        if not offsets:
            if obj.OverrideOffset:
                overrideOffset = obj.OverrideOffset
            else:
                overrideOffset = [obj.Offset.Value]
            if obj.Base and obj.Base.isDerivedFrom("Sketcher::SketchObject"):
                # If Base Object is ordinary Sketch (or when ArchSketch.getOffsets() not implemented yet):-
                # sort the offset list in OverrideOffset to correspond to indexes of sorted edges of Sketch
                if hasattr(ArchSketchObject, "sortSketchOffset"):
                    dOffset = obj.Offset.Value
                    offsets = ArchSketchObject.sortSketchOffset(
                        obj.Base, overrideOffset, obj.ArchSketchEdges, default=dOffset
                    )

                else:
                    offsets = overrideOffset
            else:
                # If Base Object is not Sketch, but e.g. DWire, the width
                # list in OverrrideWidth just correspond to sequential
                # order of edges
                offsets = overrideOffset

        # Set 'default' offset - for filling in any item in the list == 0 or None
        offset = obj.Offset.Value  # could be 0

        if obj.Normal == Vector(0, 0, 0):
            if obj.Base and hasattr(obj.Base, "Shape"):
                normal = DraftGeomUtils.get_shape_normal(obj.Base.Shape)
                if normal is None:
                    normal = Vector(0, 0, 1)
            else:
                normal = Vector(0, 0, 1)
        else:
            normal = Vector(obj.Normal)
        base = None
        placement = None
        self.basewires = None

        # Check and build wall layers
        self.multimaterialsWidth = False
        layers = self.get_layers(obj)
        # check total width and update Wall's Width
        if layers:
            total = sum(layers)
            if obj.Width.Value != total:
                obj.Width = total
            # If there is no 0 (zero) in any of the layers, the total thickness
            # is driven by the multi-materials itself.  Otherwise, user should
            # be able in any time change the Width and drive the total thickness
            # - in the latter case, Width property should not be changed to
            # ready-only.
            if not (0 in obj.Material.Thicknesses):
                self.multimaterialsWidth = True
        if self.multimaterialsWidth:
            obj.setEditorMode("Width", ["ReadOnly"])
        else:
            obj.setEditorMode("Width", 0)
        # Check if there is obj.Base and its validity to proceed
        if self.ensureBase(obj):
            if hasattr(obj.Base, "Shape"):
                if obj.Base.Shape:
                    clEdgeSameIndex = None
                    if obj.Base.Shape.Solids:
                        return None

                    # If the user has defined a specific face of the Base
                    # object to build the wall from, extrude from that face,
                    # and return the extrusion moved to (0,0,0), normal of the
                    # face, and placement to move the extrusion back to its
                    # original position.
                    elif obj.Face > 0:
                        if len(obj.Base.Shape.Faces) >= obj.Face:
                            face = obj.Base.Shape.Faces[obj.Face - 1]
                            if obj.Normal != Vector(0, 0, 0):
                                normal = face.normalAt(0, 0)
                            if normal.getAngle(Vector(0, 0, 1)) > math.pi / 4:
                                normal.multiply(width)
                                base = face.extrude(normal)
                                if obj.Align == "Center":
                                    base.translate(normal.negative().multiply(0.5))
                                elif obj.Align == "Right":
                                    base.translate(normal.negative())
                            else:
                                normal.multiply(height)
                                base = face.extrude(normal)
                            base, placement = self.rebase(base)
                            return (base, normal, placement)

                    # If the Base has faces, but no specific one has been
                    # selected, rebase the faces and continue.
                    elif obj.Base.Shape.Faces:
                        if not DraftGeomUtils.isCoplanar(obj.Base.Shape.Faces):
                            return None
                        else:
                            base, placement = self.rebase(obj.Base.Shape)

                    elif (
                        hasattr(obj.Base, "Proxy")
                        and obj.ArchSketchData
                        and hasattr(obj.Base.Proxy, "getWallBaseShapeEdgesInfo")
                    ):
                        wallBaseShapeEdgesInfo = obj.Base.Proxy.getWallBaseShapeEdgesInfo(
                            obj.Base, propSetUuid=propSetUuid
                        )
                        # get wall edges (not wires); use original edges if getWallBaseShapeEdgesInfo() provided none
                        if wallBaseShapeEdgesInfo:
                            self.basewires = wallBaseShapeEdgesInfo.get(
                                "wallAxis"
                            )  # 'wallEdges'  # widths, aligns, offsets?
                            pointOnObjContent = wallBaseShapeEdgesInfo.get("pointOnObjContent")
                            trimexWallEdges = wallBaseShapeEdgesInfo.get("trimexWallEdges")
                            if propSetUuid:
                                clEdgeSameIndex = obj.Base.Proxy.clEdgeDict[propSetUuid][
                                    "clEdgeSameIndex"
                                ]
                            else:
                                clEdgeSameIndex = obj.Base.Proxy.clEdgeSameIndex

                    # Sort Sketch edges consistently with below procedures
                    # without using Sketch.Shape.Edges - found the latter order
                    # in some corner case != getSortedClusters()
                    elif obj.Base.isDerivedFrom("Sketcher::SketchObject"):
                        self.basewires = []
                        skPlacement = obj.Base.Placement  # Get Sketch's placement to restore later
                        skGeomEdges = ArchSketchObject.getSketchDefiningEdges(
                            obj.Base, obj.ArchSketchEdges
                        )
                        for cluster in Part.getSortedClusters(skGeomEdges):
                            clusterTransformed = []
                            for edge in cluster:
                                # TODO 2023.11.26: Multiplication order should be switched?
                                # So far 'no problem' as 'edge.placement' is always '0,0,0' ?
                                edge.Placement = edge.Placement.multiply(
                                    skPlacement
                                )  ## TODO add attribute to skip Transform...
                                clusterTransformed.append(edge)
                            # Only use cluster of edges rather than turning into wire
                            self.basewires.append(clusterTransformed)
                        pooIds = ArchSketchObject.getSketchConstraintsIDsByType(
                            obj.Base, "PointOnObject"
                        )
                        if pooIds:
                            pointOnObjectInfo = ArchSketchObject.getSketchConstraintsInfo(
                                obj.Base, idList=pooIds
                            )
                            pointOnObjContent = pointOnObjectInfo[0]
                            ci2ndLst = pointOnObjectInfo[3]
                        else:
                            pointOnObjContent = None
                            ci2ndLst = None
                        trimexWallEdges = ArchSketchObject.getSketchWallEdges(
                            obj.Base,
                            ci2ndLst,
                            None,
                            overrideWidth,
                            overrideAlign,
                            overrideOffset,
                            dWidth,
                            dAlign,
                            dOffset,
                        )
                        sortedIndexes = ArchSketchObject.getSketchSortedClEdgesOrder(
                            obj.Base, obj.ArchSketchEdges
                        )
                        clEdgeSameIndex = sortedIndexes[1]

                        # Use Sketch's Normal for all edges/wires generated
                        # from sketch for consistency. Discussion on checking
                        # normal of sketch.Placement vs
                        # sketch.getGlobalPlacement() -
                        # https://forum.freecad.org/viewtopic.php?f=22&t=39341&p=334275#p334275
                        # normal = obj.Base.Placement.Rotation.multVec(FreeCAD.Vector(0,0,1))
                        normal = obj.Base.getGlobalPlacement().Rotation.multVec(
                            FreeCAD.Vector(0, 0, 1)
                        )

                    else:  # For all objects except Sketch, single edge or more
                        # See discussion - https://forum.freecad.org/viewtopic.php?t=86365
                        # See discussion - https://forum.freecad.org/viewtopic.php?t=82207&start=10
                        # self.basewires = obj.Base.Shape.Wires
                        #
                        # Now, adopt approach same as for Sketch
                        self.basewires = []
                        shpEdges = obj.Base.Shape.Edges
                        baseEdges = []
                        for edge in shpEdges:
                            if (
                                isinstance(edge.Curve, (Part.Line, Part.Circle))
                                or isinstance(edge.Curve, Part.Ellipse)
                                and edge.isClosed()
                            ):
                                baseEdges.append(edge)
                        clusters = Part.getSortedClusters(baseEdges)
                        self.basewires = clusters
                        # Previously :
                        # Found case that after sorting below, direction of
                        # edges sorted are not as 'expected' thus resulted in
                        # bug - e.g. a Dwire with edges/vertexes in clockwise
                        # order, 1st vertex is Forward as expected.  After
                        # sorting below, edges sorted still in clockwise order
                        # - no problem, but 1st vertex of each edge become
                        # Reverse rather than Forward.

                        # See FC discussion -
                        # https://forum.freecad.org/viewtopic.php?f=23&t=48275&p=413745#p413745

                        # self.basewires = []
                        # for cluster in Part.getSortedClusters(obj.Base.Shape.Edges):
                        #    for c in Part.sortEdges(cluster):
                        #        self.basewires.append(Part.Wire(c))
                        # if not sketch, e.g. Dwire, can have wire which is 3d
                        # so not on the placement's working plane - below
                        # applied to Sketch not applicable here
                        # normal = obj.Base.getGlobalPlacement().Rotation.multVec(FreeCAD.Vector(0,0,1))
                        # normal = obj.Base.Placement.Rotation.multVec(FreeCAD.Vector(0,0,1))

                    if self.basewires:
                        if (len(self.basewires) == 1) and layers:
                            self.basewires = [self.basewires[0] for l in layers]
                            self.layersNum = len(layers)
                        else:
                            self.layersNum = 0
                        layeroffset = 0
                        baseface = None
                        self.connectEdges = []
                        for i, wire in enumerate(self.basewires):

                            # Check number of edges per 'wire' and get the 1st edge
                            if isinstance(wire, Part.Wire):
                                edgeNum = len(wire.Edges)
                                e = wire.Edges[0]
                            elif isinstance(wire[0], Part.Edge):
                                edgeNum = len(wire)
                                e = wire[0]

                            for n in range(
                                0, edgeNum, 1
                            ):  # why these not work - range(edgeNum), range(0,edgeNum) ...

                                # Fill the aligns list with ArchWall's default
                                # align entry and with same number of items as
                                # number of edges
                                try:
                                    if aligns[n] not in ["Left", "Right", "Center"]:
                                        aligns[n] = align
                                except Exception:
                                    aligns.append(align)

                                # Fill the widths List with ArchWall's default
                                # width entry and with same number of items as
                                # number of edges
                                try:
                                    if not widths[n]:
                                        widths[n] = width
                                except Exception:
                                    widths.append(width)
                                # Fill the offsets List with ArchWall's default
                                # offset entry and with same number of items as
                                # number of edges
                                try:
                                    if not offsets[n]:
                                        offsets[n] = offset
                                except Exception:
                                    offsets.append(offset)

                            # Get a direction vector orthogonal to both the
                            # normal of the face/sketch and the direction the
                            # wire was drawn in. IE: along the width direction
                            # of the wall.
                            if isinstance(e.Curve, (Part.Circle, Part.Ellipse)):
                                dvec = e.Vertexes[0].Point.sub(e.Curve.Center)
                            else:
                                dvec = DraftGeomUtils.vec(e).cross(normal)

                            if not DraftVecUtils.isNull(dvec):
                                dvec.normalize()
                            face = None

                            curAligns = aligns[0]
                            # off = obj.Offset.Value  # off is no longer used

                            if curAligns == "Left":

                                if layers:
                                    curWidth = []
                                    for n in range(edgeNum):
                                        curWidth.append(abs(layers[i]))
                                    # off = off+layeroffset  # off is no longer used
                                    offsets = [x + layeroffset for x in offsets]
                                    dvec.multiply(curWidth[0])
                                    layeroffset += abs(curWidth[0])
                                else:
                                    curWidth = widths
                                    dvec.multiply(width)

                                # Now DraftGeomUtils.offsetWire() support
                                # similar effect as ArchWall Offset
                                #
                                # if off:
                                #    dvec2 = DraftVecUtils.scaleTo(dvec,off)
                                #    wire = DraftGeomUtils.offsetWire(wire,dvec2)

                                # Get the 'offseted' wire taking into account
                                # of Width and Align of each edge, and overall
                                # Offset
                                wNe2 = DraftGeomUtils.offsetWire(
                                    wire,
                                    dvec,
                                    bind=False,
                                    occ=False,
                                    widthList=curWidth,
                                    offsetMode=None,
                                    alignList=aligns,
                                    normal=normal,
                                    basewireOffset=offsets,
                                    wireNedge=True,
                                )
                                # Get the 'base' wire taking into account of
                                # width and align of each edge
                                wNe1 = DraftGeomUtils.offsetWire(
                                    wire,
                                    dvec,
                                    bind=False,
                                    occ=False,
                                    widthList=curWidth,
                                    offsetMode="BasewireMode",
                                    alignList=aligns,
                                    normal=normal,
                                    basewireOffset=offsets,
                                    wireNedge=True,
                                )
                            elif curAligns == "Right":
                                dvec = dvec.negative()

                                if layers:
                                    curWidth = []
                                    for n in range(edgeNum):
                                        curWidth.append(abs(layers[i]))
                                    # off = off+layeroffset  # off is no longer used
                                    offsets = [x + layeroffset for x in offsets]
                                    dvec.multiply(curWidth[0])
                                    layeroffset += abs(curWidth[0])
                                else:
                                    curWidth = widths
                                    dvec.multiply(width)

                                # Now DraftGeomUtils.offsetWire() support similar effect as ArchWall Offset
                                #
                                # if off:
                                #    dvec2 = DraftVecUtils.scaleTo(dvec,off)
                                #    wire = DraftGeomUtils.offsetWire(wire,dvec2)
                                wNe2 = DraftGeomUtils.offsetWire(
                                    wire,
                                    dvec,
                                    bind=False,
                                    occ=False,
                                    widthList=curWidth,
                                    offsetMode=None,
                                    alignList=aligns,
                                    normal=normal,
                                    basewireOffset=offsets,
                                    wireNedge=True,
                                )
                                wNe1 = DraftGeomUtils.offsetWire(
                                    wire,
                                    dvec,
                                    bind=False,
                                    occ=False,
                                    widthList=curWidth,
                                    offsetMode="BasewireMode",
                                    alignList=aligns,
                                    normal=normal,
                                    basewireOffset=offsets,
                                    wireNedge=True,
                                )
                            elif curAligns == "Center":
                                if layers:
                                    # TODO Current, the order of layers follow
                                    # "Right" align.  Option for the order of
                                    # layers follow "Left" align should be
                                    # provided for users.
                                    dvec = dvec.negative()
                                    totalwidth = sum([abs(l) for l in layers])
                                    off = totalwidth / 2 - layeroffset
                                    # TODO To consider offset per edge?
                                    #
                                    # Offset follows direction of align "Right".
                                    # Needs to be reversed in this case.
                                    off = -off
                                    # d1 = Vector(dvec).multiply(off)
                                    curWidth = []
                                    alignListC = []
                                    offsetListC = []
                                    for n in range(edgeNum):
                                        curWidth.append(abs(layers[i]))
                                        alignListC.append("Right")  # ("Left")
                                        offsetListC.append(off)
                                    # wNe1 = DraftGeomUtils.offsetWire(wire, d1, wireNedge=True)
                                    # See https://github.com/FreeCAD/FreeCAD/issues/25485#issuecomment-3566734050
                                    # d1 may be Vector (0,0,0), offsetWire()
                                    # in draftgeoutils\offsets.py:-
                                    # v1 = App.Vector(dvec).normalize() return
                                    # error.  Provide widthList, alignList etc.
                                    # so no need to run above code to deduce
                                    # v1 in offsetWire()
                                    wNe1 = DraftGeomUtils.offsetWire(
                                        wire,
                                        dvec,
                                        widthList=curWidth,
                                        offsetMode="BasewireMode",
                                        alignList=alignListC,
                                        normal=normal,
                                        basewireOffset=offsetListC,
                                        wireNedge=True,
                                    )
                                    wNe2 = DraftGeomUtils.offsetWire(
                                        wire,
                                        dvec,
                                        widthList=curWidth,
                                        offsetMode=None,
                                        alignList=alignListC,
                                        normal=normal,
                                        basewireOffset=offsetListC,
                                        wireNedge=True,
                                    )
                                    layeroffset += abs(curWidth[0])
                                else:
                                    dvec.multiply(width)
                                    wNe2 = DraftGeomUtils.offsetWire(
                                        wire,
                                        dvec,
                                        bind=False,
                                        occ=False,
                                        widthList=widths,
                                        offsetMode=None,
                                        alignList=aligns,
                                        normal=normal,
                                        basewireOffset=offsets,
                                        wireNedge=True,
                                    )
                                    wNe1 = DraftGeomUtils.offsetWire(
                                        wire,
                                        dvec,
                                        bind=False,
                                        occ=False,
                                        widthList=widths,
                                        offsetMode="BasewireMode",
                                        alignList=aligns,
                                        normal=normal,
                                        basewireOffset=offsets,
                                        wireNedge=True,
                                    )
                            w2 = wNe2[0]
                            w1 = wNe1[0]
                            cEdgesF2 = wNe2[1]  # offsetMode=None ("Offset")
                            cEdgesF1 = wNe1[1]  # offsetMode="BasewireMode"
                            cEdges2 = wNe2[2]
                            cEdges1 = wNe1[2]
                            nEdges2 = wNe2[3]  # oEdges2 = wNe2[3]
                            nEdges1 = wNe1[3]  # oEdges1 = wNe1[3]
                            brNEdges2 = wNe2[
                                4
                            ]  # orgEdges2 = wNe2[4]  # before reversing (if needed)
                            brNEdges1 = wNe1[4]  # orgEdges1 = wNe1[4]
                            anyEdgeF1Replaced = False
                            anyEdgeF2Replaced = False
                            #
                            # if edges in Sketch has pointOnObject constraints,
                            # form T-Joint for corresponding wall segments
                            if (
                                clEdgeSameIndex
                                and pointOnObjContent
                                and not w2.isClosed()
                                and not w1.isClosed()
                            ):
                                self.joint_enabled = True
                                # check 1st/last edge in the wire, cl[0/-1], if it has pointOnObject Constraint
                                startEndOfEdges = [0, -1]
                                for se in startEndOfEdges:
                                    # print (' 2026.6.14: se in startEndOfEdges - ', se)
                                    # get cluster edges list, for [i] of self.basewires
                                    cl = clEdgeSameIndex[i]
                                    # loop all pointOnObjContent Constraint against wires
                                    lenPOObj = len(pointOnObjContent)
                                    for j in range(lenPOObj):
                                        # Get 1st edge vertex used in ptOnObject
                                        # 0: Curve itself, 1: Starting point, 2: Ending point
                                        # vertex = firstPos -1
                                        consI1Pos = pointOnObjContent[j][0][
                                            1
                                        ]  # constriant[I].FirstPos
                                        consI1PosV = consI1Pos - 1
                                        # Check if 1st edge in the wire, cl[0/-1], has pointOnEdge constraint
                                        # and if only 1 edge, and both end may has constraints,
                                        # test one end first:  set rule that to go ahead
                                        # - startEndOfEdges is 0, and firstPos Vertex = 1 :  | <1-0
                                        # - startEndOfEdges is -1, and firstPos Vertex = 0 :     1-0> |
                                        if not (cl[se] == pointOnObjContent[j][0][0]):
                                            continue
                                        if len(cEdgesF2) == 1:
                                            if not (
                                                (se == 0 and consI1PosV == 1)
                                                or (se == -1 and consI1PosV == 0)
                                            ):
                                                continue
                                        # Cut 1st edge in wire cl[0] with trimexWallEdges
                                        #
                                        # Get 1st edge other end vertex opposite to ptOnObject to test
                                        # 0: Curve itself, 1: Starting point, 2: Ending point
                                        # vertex = firstPos -1
                                        consI1PosVEnd = (
                                            consI1PosV ^ 1
                                        )  # xor, x ^ 1 : 1 -> 0, 0 -> 1, x ^ 3 : 2 -> 1, 1 -> 2

                                        # 1. Get 1st edge of 'OffsetMode'(None) wire in the Wire cl[0]
                                        cEdgesF2eSe = cEdgesF2[se]
                                        # Check if edges[0] / [se] was reversed: yes if brNEdges2[0] present (not None), invert if so
                                        if brNEdges2[se]:
                                            consI1PosVEnd2 = consI1PosVEnd ^ 1  # reverse direction
                                            reversed2 = True
                                        else:
                                            consI1PosVEnd2 = consI1PosVEnd
                                            reversed2 = False
                                        cEdgesF2Test = cEdgesF2eSe.Vertexes[consI1PosVEnd2]
                                        # check starting point pos and if edge direction was reversed
                                        # extend edge by doubling length (extend to infinity not works)
                                        cEdgesF2eSeLs = Part.LineSegment(
                                            cEdgesF2eSe.Vertexes[0].Point,
                                            cEdgesF2eSe.Vertexes[1].Point,
                                        )
                                        if (
                                            consI1PosV ^ reversed2
                                        ):  # if consI1PosV XOR reversed Cases
                                            cEdgesF2eSeLsLP = cEdgesF2eSeLs.LastParameter
                                            cEdgesF2eSeExtLs = cEdgesF2eSeLs.trim(
                                                0, cEdgesF2eSeLsLP * 2
                                            )
                                        else:
                                            cEdgesF2eSeLsLP = cEdgesF2eSeLs.LastParameter
                                            cEdgesF2eSeExtLs = cEdgesF2eSeLs.trim(
                                                -cEdgesF2eSeLsLP, cEdgesF2eSeLsLP
                                            )
                                        cEdgesF2eSeExtLsS = cEdgesF2eSeExtLs.toShape()
                                        cEdgesF2eSeCut = cEdgesF2eSeExtLsS.cut(trimexWallEdges[j])
                                        cEdgesF2eSeCutEdges = cEdgesF2eSeCut.Edges
                                        # Check each vertex of resulted cutted edges to find which is connected
                                        for e2 in cEdgesF2eSeCutEdges:
                                            ptOnEdge = any(
                                                DraftGeomUtils.isPtOnEdge(v.Point, cEdgesF2Test)
                                                for v in e2.Vertexes
                                            )
                                            # if found, update cEdgesF2[0] with trimmed / extended one
                                            if ptOnEdge:
                                                # Update cEdgesF2 list
                                                cEdgesF2[se] = e2
                                                anyEdgeF2Replaced = True
                                                break

                                        # 2. Get 1st edge of 'BasewireMode'(None) wire in the Wire cl[0]
                                        cEdgesF1eSe = cEdgesF1[se]
                                        # Check if edges[0] / [se] was reversed: yes if brNEdges1[0] present (not None), invert if so
                                        if brNEdges1[se]:
                                            consI1PosVEnd1 = consI1PosVEnd ^ 1  # reverse direction
                                            reversed1 = True
                                        else:
                                            consI1PosVEnd1 = consI1PosVEnd
                                            reversed1 = False
                                        # cEdgesF1Test = cEdgesF1eSe.Vertexes[consI1PosVEnd2]
                                        cEdgesF1Test = cEdgesF1eSe.Vertexes[consI1PosVEnd1]
                                        cEdgesF1eSeLs = Part.LineSegment(
                                            cEdgesF1eSe.Vertexes[0].Point,
                                            cEdgesF1eSe.Vertexes[1].Point,
                                        )
                                        # TODO 2026.6.21: reversed2 -> reversed1, though should be same?
                                        if (
                                            consI1PosV ^ reversed1
                                        ):  # if consI1PosV XOR reversed Cases
                                            cEdgesF1eSeLsLP = cEdgesF1eSeLs.LastParameter
                                            cEdgesF1eSeExtLs = cEdgesF1eSeLs.trim(
                                                0, cEdgesF1eSeLsLP * 2
                                            )
                                        else:
                                            cEdgesF1eSeLsLP = cEdgesF1eSeLs.LastParameter
                                            cEdgesF1eSeExtLs = cEdgesF1eSeLs.trim(
                                                -cEdgesF1eSeLsLP, cEdgesF1eSeLsLP
                                            )
                                        cEdgesF1eSeExtLsS = cEdgesF1eSeExtLs.toShape()
                                        cEdgesF1eSeCut = cEdgesF1eSeExtLsS.cut(trimexWallEdges[j])
                                        cEdgesF1eSeCutEdges = cEdgesF1eSeCut.Edges
                                        # Check each vertex of resulted cutted edges to find which is connected
                                        for e1 in cEdgesF1eSeCutEdges:
                                            ptOnEdge = any(
                                                DraftGeomUtils.isPtOnEdge(v.Point, cEdgesF1Test)
                                                for v in e1.Vertexes
                                            )
                                            # if found, update cEdgesF1[0] with trimmed / extended one and w1
                                            if ptOnEdge:
                                                # Update cEdgesF1 list
                                                cEdgesF1[se] = e1
                                                anyEdgeF1Replaced = True
                                                break
                                        if anyEdgeF2Replaced and anyEdgeF1Replaced:
                                            break
                            # Update w2/w1 only if any edge is replaced
                            if anyEdgeF2Replaced:
                                w2 = Part.Wire(cEdgesF2)
                            if anyEdgeF1Replaced:
                                w1 = Part.Wire(cEdgesF1)
                            # 1: Should have trimexWallEdges cut by
                            #    Left/Right Edge to make 'end cap'
                            #    edge
                            face = DraftGeomUtils.bind(w1, w2, per_segment=True)
                            self.connectEdges.extend(cEdges2)
                            self.connectEdges.extend(cEdges1)
                            del widths[0:edgeNum]
                            del aligns[0:edgeNum]
                            del offsets[0:edgeNum]

                            if face:

                                if layers and (layers[i] < 0):
                                    # layers with negative values are not drawn
                                    continue

                                if baseface:
                                    # To allow exportIFC.py to work properly on
                                    # sketch, which use only 1st face / wire,
                                    # do not fuse baseface here So for a sketch
                                    # with multiple wires, each returns
                                    # individual face (rather than fusing
                                    # together) for exportIFC.py to work
                                    # properly
                                    # "ArchWall - Based on Sketch Issues" - https://forum.freecad.org/viewtopic.php?f=39&t=31235

                                    # "Bug #2408: [PartDesign] .fuse is splitting edges it should not"
                                    # - https://forum.freecad.org/viewtopic.php?f=10&t=20349&p=346237#p346237
                                    # - bugtracker - https://freecad.org/tracker/view.php?id=2408

                                    # Try Part.Shell before removeSplitter
                                    # - https://forum.freecad.org/viewtopic.php?f=10&t=20349&start=10
                                    # - 1st finding : if a rectangle + 1 line, can't removesSplitter properly...
                                    # - 2nd finding : if 2 faces do not touch, can't form a shell; then, subsequently for remaining faces even though touch each faces, can't form a shell

                                    baseface.append(face)
                                    # The above make Refine methods below (in else) useless, regardless removeSpitters yet to be improved for cases do not work well
                                    """  Whether layers or not, all baseface.append(face) """

                                else:
                                    baseface = [face]

                                    """  Whether layers or not, all baseface = [face] """

                        if baseface:
                            base, placement = self.rebase(baseface)

                    elif not (base and placement):
                        FreeCAD.Console.PrintWarning(
                            translate(
                                "Arch",
                                "No supported edges in Base object of {0} (line, circle, arc, ellipse)",
                            ).format(obj.Label)
                            + "\n"
                        )

        # Build Wall from scratch if there is no obj.Base or even obj.Base is not valid
        else:
            base, placement = self.build_base_from_scratch(obj)

        if base and placement:
            normal.normalize()
            extrusion = normal.multiply(height)
            if placement.Rotation.Angle > 0:
                extrusion = placement.inverse().Rotation.multVec(extrusion)
            return (base, extrusion, placement)
        return None

    def calc_endpoints(self, obj):
        """Returns the global start and end points of a baseless wall's centerline."""
        # The wall's shape is centered, so its endpoints in local coordinates
        # are at (-Length/2, 0, 0) and (+Length/2, 0, 0).
        p1_local = FreeCAD.Vector(-obj.Length.Value / 2, 0, 0)
        p2_local = FreeCAD.Vector(obj.Length.Value / 2, 0, 0)

        # Transform these local points into global coordinates using the wall's placement.
        p1_global = obj.Placement.multVec(p1_local)
        p2_global = obj.Placement.multVec(p2_local)

        return [p1_global, p2_global]

    def set_from_endpoints(self, obj, pts):
        """Sets the Length and Placement of a baseless wall from two global points."""
        if len(pts) < 2:
            return

        p1 = pts[0]
        p2 = pts[1]

        # Recalculate the wall's properties based on the new endpoints
        new_length = p1.distanceToPoint(p2)
        new_midpoint = (p1 + p2) * 0.5
        new_direction = (p2 - p1).normalize()

        # Calculate the rotation required to align the local X-axis with the new direction
        new_rotation = FreeCAD.Rotation(FreeCAD.Vector(1, 0, 0), new_direction)

        # Apply the new properties to the wall object
        obj.Length = new_length
        obj.Placement.Base = new_midpoint
        obj.Placement.Rotation = new_rotation

    def handleComponentRemoval(self, obj, subobject):
        """
        Overrides the default component removal to implement smart debasing
        when the Base object is being removed.
        """
        import Arch
        from PySide import QtGui

        # Check if the component being removed is this wall's Base
        if hasattr(obj, "Base") and obj.Base == subobject:
            if Arch.is_debasable(obj):
                # This is a valid, single-line wall. Perform a clean debase.
                Arch.debaseWall(obj)
            else:
                # This is a complex wall. Behavior depends on GUI availability.
                if FreeCAD.GuiUp:
                    # --- GUI Path: Warn the user and ask for confirmation. ---
                    from PySide import QtGui

                    msg_box = QtGui.QMessageBox()
                    msg_box.setWindowTitle(translate("ArchComponent", "Unsupported Base"))
                    msg_box.setText(
                        translate(
                            "ArchComponent", "The base of this wall is not a single straight line."
                        )
                    )
                    msg_box.setInformativeText(
                        translate(
                            "ArchComponent",
                            "Removing the base of this complex wall will alter its shape and reset its position.\n\n"
                            "Do you want to proceed?",
                        )
                    )
                    msg_box.setStandardButtons(QtGui.QMessageBox.Yes | QtGui.QMessageBox.Cancel)
                    msg_box.setDefaultButton(QtGui.QMessageBox.Cancel)
                    if msg_box.exec_() == QtGui.QMessageBox.Yes:
                        # User confirmed, perform the standard removal
                        super(_Wall, self).handleComponentRemoval(obj, subobject)
                else:
                    # --- Headless Path: Do not perform the destructive action. Print a warning. ---
                    FreeCAD.Console.PrintWarning(
                        f"Skipping removal of complex base for wall '{obj.Label}'. "
                        "This interactive action is not supported in headless mode.\n"
                    )
        else:
            # If it's not the base (e.g., an Addition), use the default behavior
            # from the parent Component class.
            super(_Wall, self).handleComponentRemoval(obj, subobject)

    def get_width(self, obj, widths=True):
        """Returns a width and a list of widths for this wall.
        If widths is False, only the main width is returned"""
        import ArchSketchObject

        # Set 'default' width - for filling in any item in the list == 0 or None
        if obj.Width.Value:
            width = obj.Width.Value
        else:
            width = 200  # 'Default' width value
        if not widths:
            return width

        lwidths = []
        if (
            hasattr(obj, "ArchSketchData")
            and obj.ArchSketchData
            and Draft.getType(obj.Base) == "ArchSketch"
        ):
            if hasattr(obj.Base, "Proxy"):
                if hasattr(obj.Base.Proxy, "getWidths"):
                    lwidths = obj.Base.Proxy.getWidths(
                        obj.Base, propSetUuid=self.ArchSkPropSetPickedUuid
                    )
        if not lwidths:
            if obj.OverrideWidth:
                if (
                    obj.Base
                    and obj.Base.isDerivedFrom("Sketcher::SketchObject")
                    and hasattr(ArchSketchObject, "sortSketchWidth")
                ):
                    lwidths = ArchSketchObject.sortSketchWidth(
                        obj.Base, obj.OverrideWidth, obj.ArchSketchEdges
                    )
                else:
                    lwidths = obj.OverrideWidth
            elif obj.Width:
                lwidths = [obj.Width.Value]
            else:
                return None
        return width, lwidths

    def get_layers(self, obj):
        """Returns a list of layers"""
        layers = []
        width = self.get_width(obj, widths=False)
        if hasattr(obj, "Material"):
            if obj.Material:
                if hasattr(obj.Material, "Materials"):
                    thicknesses = [abs(t) for t in obj.Material.Thicknesses]
                    restwidth = width - sum(thicknesses)
                    varwidth = 0
                    if restwidth > 0:
                        varwidth = [t for t in thicknesses if t == 0]
                        if varwidth:
                            varwidth = restwidth / len(varwidth)
                    for t in obj.Material.Thicknesses:
                        if t:
                            layers.append(t)
                        elif varwidth:
                            layers.append(varwidth)
        return layers

    def _make_blocks(self, obj, base_face, extv):
        """Cut a wall's base face into block-sized pieces and stack them.

        Uses self.basewires (a list of lists of edges representing the wall's centerline) to compute
        vertical cutting planes at block boundaries. The base face is then cut and extruded in
        alternating rows to produce a brick-like pattern.

        Parameters
        ----------
        obj : FreeCAD.DocumentObject
            The wall object. Its block properties (BlockLength, BlockHeight, Joint, OffsetFirst,
            OffsetSecond) control the block layout.
        base_face : Part.Face
            The 2D cross-section face to be cut into blocks and extruded.
        extv : FreeCAD.Vector
            The extrusion vector (direction and magnitude of the wall height).

        Returns
        -------
        Part.Compound or None
            A compound of block solids, or None if blocks could not be computed.
        """
        import Part

        if len(self.basewires) != 1:
            FreeCAD.Console.PrintWarning(
                translate("Arch", "Cannot compute blocks for wall") + obj.Label + "\n"
            )
            return None

        n = FreeCAD.Vector(extv)
        n.normalize()
        cuts1 = []
        cuts2 = []
        if obj.BlockLength.Value:
            for i in range(2):
                if i == 0:
                    offset = obj.OffsetFirst.Value
                else:
                    offset = obj.OffsetSecond.Value

                # only 1 wire (first) is supported
                # TODO - Can support multiple wires?

                # self.basewires was list of list of edges,
                # no matter Base is DWire, Sketch or else
                # See discussion - https://forum.freecad.org/viewtopic.php?t=86365
                baseEdges = self.basewires[0]

                for edge in baseEdges:
                    while offset < (edge.Length - obj.Joint.Value):
                        if offset:
                            t = edge.tangentAt(offset)
                            p = t.cross(n)
                            p.multiply(1.1 * obj.Width.Value + obj.Offset.Value)
                            p1 = edge.valueAt(offset).add(p)
                            p2 = edge.valueAt(offset).add(p.negative())
                            sh = Part.LineSegment(p1, p2).toShape()
                            if obj.Joint.Value:
                                sh = sh.extrude(-t.multiply(obj.Joint.Value))
                            sh = sh.extrude(n)
                            if i == 0:
                                cuts1.append(sh)
                            else:
                                cuts2.append(sh)
                        offset += obj.BlockLength.Value + obj.Joint.Value
                    offset -= edge.Length

        blocks = []
        if obj.BlockHeight.Value:
            fsize = obj.BlockHeight.Value + obj.Joint.Value
            bh = obj.BlockHeight.Value
        else:
            fsize = obj.Height.Value
            bh = obj.Height.Value
        bvec = FreeCAD.Vector(n)
        bvec.multiply(bh)
        svec = FreeCAD.Vector(n)
        svec.multiply(fsize)
        if cuts1:
            faces1 = base_face.cut(cuts1).Faces
        else:
            faces1 = base_face.Faces
        blocks1 = Part.makeCompound([f.extrude(bvec) for f in faces1])
        if cuts2:
            faces2 = base_face.cut(cuts2).Faces
        else:
            faces2 = base_face.Faces
        blocks2 = Part.makeCompound([f.extrude(bvec) for f in faces2])
        interval = extv.Length / (fsize)
        entire = int(interval)
        rest = interval - entire
        for i in range(entire):
            if i % 2:  # odd
                b = Part.Shape(blocks2)
            else:
                b = Part.Shape(blocks1)
            if i:
                t = FreeCAD.Vector(svec)
                t.multiply(i)
                b.translate(t)
            blocks.append(b)
        if rest:
            rest = extv.Length - (entire * fsize)
            rvec = FreeCAD.Vector(n)
            rvec.multiply(rest)
            if entire % 2:
                b = Part.makeCompound([f.extrude(rvec) for f in faces2])
            else:
                b = Part.makeCompound([f.extrude(rvec) for f in faces1])
            t = FreeCAD.Vector(svec)
            t.multiply(entire)
            b.translate(t)
            blocks.append(b)
        if blocks:
            return Part.makeCompound(blocks)
        return None

    def build_base_from_scratch(self, obj):
        """Generate the 2D profile for extruding a baseless Arch Wall.

        This function creates the rectangular face or faces that form the wall's cross-section,
        which is then used by the caller for extrusion. It handles both single- and multi-layer wall
        configurations.

        Parameters
        ----------
        obj : FreeCAD.DocumentObject
            The wall object being built. Its Length, Align, and layer
            properties are used.

        Returns
        -------
        tuple of (list of Part.Face, FreeCAD.Placement)
            A tuple containing two elements:
            1. A list of one or more Part.Face objects representing the cross-section.
            2. An identity Placement, as the geometry is in local coordinates.

        Notes
        -----
        The geometry follows the convention where `Align='Left'` offsets the wall in the negative-Y
        direction (the geometric right).
        """
        import Part

        def _create_face_from_coords(half_length, y_min, y_max):
            """Creates a rectangular Part.Face centered on the X-axis, defined by Y coordinates."""
            bottom_left = Vector(-half_length, y_min, 0)
            bottom_right = Vector(half_length, y_min, 0)
            top_right = Vector(half_length, y_max, 0)
            top_left = Vector(-half_length, y_max, 0)
            return Part.Face(
                Part.makePolygon([bottom_left, bottom_right, top_right, top_left, bottom_left])
            )

        layers = self.get_layers(obj)
        width = self.get_width(obj, widths=False)
        align = obj.Align
        wall_offset = obj.Offset.Value

        # Use a small default for zero dimensions to ensure a valid shape can be created.
        safe_length = obj.Length.Value or 0.5

        if not layers:
            safe_width = width or 0.5
            layers = [safe_width]  # Treat a single-layer wall as a multi-layer wall with one layer.

        # --- Calculate and Create Geometry ---
        base_faces = []

        # The total width is needed to calculate the starting offset for alignment.
        totalwidth = sum([abs(layer) for layer in layers])

        # The offset acts as a cursor, tracking the current position along the Y-axis.
        offset = 0
        if align == "Center":
            offset = -totalwidth / 2
        elif align == "Left":
            # Per convention, 'Left' is on the geometric right (-Y direction).
            offset = -totalwidth - wall_offset
        elif align == "Right":
            offset = wall_offset

        # Loop through all layers and create a face for each.
        for layer in layers:
            # A negative layer value is not drawn, so its geometry is skipped.
            if layer > 0:
                half_length = safe_length / 2
                layer_y_min = offset
                layer_y_max = offset + layer
                face = _create_face_from_coords(half_length, layer_y_min, layer_y_max)
                base_faces.append(face)

            # The offset is always increased by the absolute thickness of the layer.
            offset += abs(layer)

        placement = FreeCAD.Placement()

        # Set basewires so blocks calculation can use the centerline edge.
        p1 = Vector(-safe_length / 2, 0, 0)
        p2 = Vector(safe_length / 2, 0, 0)
        self.basewires = [[Part.LineSegment(p1, p2).toShape()]]

        return base_faces, placement


if FreeCAD.GuiUp:

    class WallTaskPanel(ArchComponent.ComponentTaskPanel):
        def __init__(self, obj):
            ArchComponent.ComponentTaskPanel.__init__(self)
            self.obj = obj
            self.wallWidget = QtGui.QWidget()
            self.wallWidget.setWindowTitle(translate("Arch", "Wall Options"))

            layout = QtGui.QFormLayout(self.wallWidget)
            loader = FreeCADGui.UiLoader()

            # Length
            self.length = loader.createWidget("Gui::QuantitySpinBox")
            FreeCADGui.ExpressionBinding(self.length).bind(self.obj, "Length")
            self.length.setProperty("value", self.obj.Length)
            self.length.setToolTip(
                translate("App::Property", self.obj.getDocumentationOfProperty("Length"))
            )
            layout.addRow(translate("Arch", "Length"), self.length)

            # Width
            self.width = loader.createWidget("Gui::QuantitySpinBox")
            FreeCADGui.ExpressionBinding(self.width).bind(self.obj, "Width")
            self.width.setProperty("value", self.obj.Width)
            self.width.setToolTip(
                translate("App::Property", self.obj.getDocumentationOfProperty("Width"))
            )
            layout.addRow(translate("Arch", "Width"), self.width)

            # Height
            self.height = loader.createWidget("Gui::QuantitySpinBox")
            FreeCADGui.ExpressionBinding(self.height).bind(self.obj, "Height")
            self.height.setProperty("value", self.obj.Height)
            self.height.setToolTip(
                translate("App::Property", self.obj.getDocumentationOfProperty("Height"))
            )
            layout.addRow(translate("Arch", "Height"), self.height)

            alignTooltip = translate("App::Property", self.obj.getDocumentationOfProperty("Align"))
            self.alignLayout = QtGui.QHBoxLayout()
            self.alignLeft = QtGui.QRadioButton(translate("Arch", "Left"))
            self.alignCenter = QtGui.QRadioButton(translate("Arch", "Center"))
            self.alignRight = QtGui.QRadioButton(translate("Arch", "Right"))
            self.alignLeft.setToolTip(alignTooltip)
            self.alignCenter.setToolTip(alignTooltip)
            self.alignRight.setToolTip(alignTooltip)
            self.alignLayout.addWidget(self.alignLeft)
            self.alignLayout.addWidget(self.alignCenter)
            self.alignLayout.addWidget(self.alignRight)
            self.alignLayout.addStretch()

            self.alignGroup = QtGui.QButtonGroup(self.wallWidget)
            self.alignGroup.addButton(self.alignLeft)
            self.alignGroup.addButton(self.alignCenter)
            self.alignGroup.addButton(self.alignRight)
            self.alignGroup.buttonClicked.connect(self.setAlign)

            if obj.Align == "Left":
                self.alignLeft.setChecked(True)
            elif obj.Align == "Right":
                self.alignRight.setChecked(True)
            else:
                self.alignCenter.setChecked(True)

            layout.addRow(translate("Arch", "Alignment"), self.alignLayout)

            # Wall Options first, then Components (inherited self.form)
            self.form = [self.wallWidget, self.form]

        def setAlign(self, button):
            if button == self.alignLeft:
                self.obj.Align = "Left"
            elif button == self.alignRight:
                self.obj.Align = "Right"
            else:
                self.obj.Align = "Center"
            self.obj.recompute()

        def accept(self):
            self.obj.Length = self.length.property("value")
            self.obj.Width = self.width.property("value")
            self.obj.Height = self.height.property("value")
            return super().accept()


class _ViewProviderWall(ArchComponent.ViewProviderComponent):
    """The view provider for the wall object.

    Parameters
    ----------
    vobj: <Gui.ViewProviderDocumentObject>
        The view provider to turn into a wall view provider.
    """

    def __init__(self, vobj):
        ArchComponent.ViewProviderComponent.__init__(self, vobj)
        vobj.ShapeColor = ArchCommands.getDefaultColor("Wall")

    def getIcon(self):
        """Return the path to the appropriate icon.

        If a clone, return the cloned wall icon path. Otherwise return the
        Arch wall icon.

        Returns
        -------
        str
            Path to the appropriate icon .svg file.
        """

        import Arch_rc

        if hasattr(self, "Object"):
            if self.Object.CloneOf:
                return ":/icons/Arch_Wall_Clone.svg"
            elif (not self.Object.Base) and self.Object.Additions and not self.Object.Length.Value:
                # The wall is an assembly: it is built from additions only, yet it is not
                # strictly a baseless wall, since baseless walls are parametric.
                return ":/icons/Arch_Wall_Tree_Assembly.svg"
        return ":/icons/Arch_Wall_Tree.svg"

    def attach(self, vobj):
        """Add display modes' data to the coin scenegraph.

        Add each display mode as a coin node, whose parent is this view
        provider.

        Each display mode's node includes the data needed to display the object
        in that mode. This might include colors of faces, or the draw style of
        lines. This data is stored as additional coin nodes which are children
        of the display mode node.

        Add the textures used in the Footprint display mode.
        """

        self.Object = vobj.Object
        from pivy import coin

        tex = coin.SoTexture2()
        image = Draft.loadTexture(Draft.svgpatterns()["simple"][1], 128)
        if not image is None:
            tex.image = image
        texcoords = coin.SoTextureCoordinatePlane()
        s = params.get_param_arch("patternScale")
        texcoords.directionS.setValue(s, 0, 0)
        texcoords.directionT.setValue(0, s, 0)
        self.fcoords = coin.SoCoordinate3()
        self.fset = coin.SoIndexedFaceSet()
        sep = coin.SoSeparator()
        sep.addChild(tex)
        sep.addChild(texcoords)
        sep.addChild(self.fcoords)
        sep.addChild(self.fset)
        vobj.RootNode.addChild(sep)
        ArchComponent.ViewProviderComponent.attach(self, vobj)

    def updateData(self, obj, prop):
        """Method called when the host object has a property changed.

        If the host object's Placement, Shape, or Material has changed, and the
        host object has a Material assigned, give the shape the color and
        transparency of the Material.

        Parameters
        ----------
        obj: <App::FeaturePython>
            The host object that has changed.
        prop: string
            The name of the property that has changed.
        """

        if prop in ["Placement", "Shape", "Material"]:
            if obj.ViewObject.DisplayMode == "Footprint":
                obj.ViewObject.Proxy.setDisplayMode("Footprint")
            if hasattr(obj, "Material"):
                if obj.Material and obj.Shape:
                    if hasattr(obj.Material, "Materials"):
                        activematerials = [
                            obj.Material.Materials[i]
                            for i in range(len(obj.Material.Materials))
                            if obj.Material.Thicknesses[i] >= 0
                        ]
                        if len(activematerials) == len(obj.Shape.Solids):
                            cols = []
                            for i, mat in enumerate(activematerials):
                                c = obj.ViewObject.ShapeColor
                                c = (c[0], c[1], c[2], 1.0 - obj.ViewObject.Transparency / 100.0)
                                if "DiffuseColor" in mat.Material:
                                    if "(" in mat.Material["DiffuseColor"]:
                                        c = tuple(
                                            [
                                                float(f)
                                                for f in mat.Material["DiffuseColor"]
                                                .strip("()")
                                                .split(",")
                                            ]
                                        )
                                if "Transparency" in mat.Material:
                                    c = (
                                        c[0],
                                        c[1],
                                        c[2],
                                        1.0 - float(mat.Material["Transparency"]),
                                    )
                                cols.extend([c for j in range(len(obj.Shape.Solids[i].Faces))])
                            obj.ViewObject.DiffuseColor = cols
        ArchComponent.ViewProviderComponent.updateData(self, obj, prop)
        if len(obj.ViewObject.DiffuseColor) > 1:
            # force-reset colors if changed
            obj.ViewObject.DiffuseColor = obj.ViewObject.DiffuseColor

    def getDisplayModes(self, vobj):
        """Define the display modes unique to the Arch Wall.

        Define mode Footprint, which only displays the footprint of the wall.
        Also add the display modes of the Arch Component.

        Returns
        -------
        list of str
            List containing the names of the new display modes.
        """

        modes = ArchComponent.ViewProviderComponent.getDisplayModes(self, vobj) + [
            QT_TRANSLATE_NOOP("DisplayModes", "Footprint")
        ]
        return modes

    def setDisplayMode(self, mode):
        """Method called when the display mode changes.

        Called when the display mode changes, this method can be used to set
        data that wasn't available when .attach() was called.

        When Footprint is set as display mode, find the faces that make up the
        footprint of the wall, and give them a lined texture. Then display
        the wall as a wireframe.

        Then pass the displaymode onto Arch Component's .setDisplayMode().

        Parameters
        ----------
        mode: str
            The name of the display mode the view provider has switched to.

        Returns
        -------
        str:
            The name of the display mode the view provider has switched to.
        """

        self.fset.coordIndex.deleteValues(0)
        self.fcoords.point.deleteValues(0)
        if mode == "Footprint":
            if hasattr(self, "Object"):
                faces = self.Object.Proxy.getFootprint(self.Object)
                if faces:
                    verts = []
                    fdata = []
                    idx = 0
                    for face in faces:
                        tri = face.tessellate(1)
                        for v in tri[0]:
                            verts.append([v.x, v.y, v.z])
                        for f in tri[1]:
                            fdata.extend([f[0] + idx, f[1] + idx, f[2] + idx, -1])
                        idx += len(tri[0])
                    self.fcoords.point.setValues(verts)
                    self.fset.coordIndex.setValues(0, len(fdata), fdata)
            return "Wireframe"
        return ArchComponent.ViewProviderComponent.setDisplayMode(self, mode)

    def setEdit(self, vobj, mode):
        if mode != 0:
            return None
        taskd = WallTaskPanel(vobj.Object)
        taskd.update()
        FreeCADGui.Control.showDialog(taskd)
        return True

    def setupContextMenu(self, vobj, menu):

        if FreeCADGui.activeWorkbench().name() != "BIMWorkbench":
            return

        super().contextMenuAddEdit(menu)

        actionFlipDirection = QtGui.QAction(
            QtGui.QIcon(":/icons/Arch_Wall_Tree.svg"), translate("Arch", "Flip Direction"), menu
        )
        QtCore.QObject.connect(
            actionFlipDirection, QtCore.SIGNAL("triggered()"), self.flipDirection
        )
        menu.addAction(actionFlipDirection)

        super().contextMenuAddToggleSubcomponents(menu)

    def flipDirection(self):

        if hasattr(self, "Object") and self.Object:
            obj = self.Object
            if obj.Align == "Left":
                obj.Align = "Right"
                FreeCAD.ActiveDocument.recompute()
            elif obj.Align == "Right":
                obj.Align = "Left"
                FreeCAD.ActiveDocument.recompute()
