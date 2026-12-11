# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2017 Yorik van Havre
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

"""This module contains FreeCAD commands for the BIM workbench"""

import math
import os
import re

import FreeCAD
import FreeCADGui
from FreeCAD import Units


def _parse_vector(text):
    """Parse a Vector(x,y,z) string safely without eval()."""
    match = re.match(r"^\s*Vector\s*\(\s*([^,]+)\s*,\s*([^,]+)\s*,\s*([^,)]+)\s*\)\s*$", text)
    if not match:
        raise ValueError("Invalid Vector string: " + text)
    return FreeCAD.Vector(float(match.group(1)), float(match.group(2)), float(match.group(3)))


QT_TRANSLATE_NOOP = FreeCAD.Qt.QT_TRANSLATE_NOOP
translate = FreeCAD.Qt.translate


class BIM_ProjectManager:

    def GetResources(self):

        return {
            "Pixmap": "BIM_ProjectManager",
            "MenuText": QT_TRANSLATE_NOOP("BIM_ProjectManager", "Setup Project"),
            "ToolTip": QT_TRANSLATE_NOOP("BIM_ProjectManager", "Creates or manages a BIM project"),
        }

    def Activated(self):

        # Only raise the dialog if it is already open
        if getattr(self, "form", None):
            self.form.raise_()
            return

        import FreeCADGui
        import ArchBuildingPart
        from PySide import QtGui

        self.project = None
        self.site = None
        self.building = None

        self.form = FreeCADGui.PySideUic.loadUi(":/ui/dialogProjectManager.ui")

        # Center the dialog over FreeCAD window
        mw = FreeCADGui.getMainWindow()
        self.form.move(
            mw.frameGeometry().topLeft() + mw.rect().center() - self.form.rect().center()
        )

        # Icons
        self.form.setWindowIcon(QtGui.QIcon(":/icons/BIM_ProjectManager.svg"))
        self.form.buttonSave.setIcon(QtGui.QIcon(":/icons/document-save.svg"))
        self.form.buttonAdd.setIcon(QtGui.QIcon(":/icons/list-add.svg"))
        self.form.buttonDel.setIcon(QtGui.QIcon(":/icons/list-remove.svg"))

        # Set things up
        self.form.buildingUse.addItems(ArchBuildingPart.BuildingTypes)
        self.form.presets.currentIndexChanged.connect(self.getPreset)
        self.form.buttonSave.clicked.connect(self.savePreset)
        self.form.createFile.toggled.connect(self.changeCreateFile)
        self.form.buttonAdd.clicked.connect(self.addGroup)
        self.form.buttonDel.clicked.connect(self.delGroup)
        self.form.buttonBox.accepted.connect(self.accept)
        self.form.buttonBox.rejected.connect(self.reject)
        self.form.rejected.connect(self.reject)
        self.fillPresets()

        # Detect existing objects
        doc = FreeCAD.ActiveDocument
        if doc:
            if hasattr(doc, "Proxy") and hasattr(doc.Proxy, "ifcfile"):
                # Active document is a project
                self.project = doc
            else:
                projects = [
                    o for o in doc.findObjects("Part::FeaturePython") if hasattr(o.Proxy, "ifcfile")
                ]
                if projects:
                    self.project = projects[0]
            if self.project:
                from nativeifc import ifc_tools

                sites = ifc_tools.get_children(self.project, ifctype="IfcSite")
                sites = list(filter(None, [ifc_tools.get_object(s) for s in sites]))
                self.form.projectName.setText(self.project.Label)
            else:
                sites = [o for o in doc.Objects if getattr(o, "IfcType", "") == "Site"]
            if sites:
                self.site = sites[0]
                self.form.siteName.setText(self.site.Label)
                if hasattr(self.site, "Address"):
                    self.form.siteAddress.setText(self.site.Address)
                elif hasattr(self.site, "SiteAddress"):
                    self.form.siteAddress.setText(self.site.SiteAddress)
                if hasattr(self.site, "Longitude"):
                    self.form.siteLongitude.setValue(self.site.Longitude)
                elif hasattr(self.site, "RefLongitude"):
                    self.form.siteLongitude.setValue(self.site.RefLongitude)
                if hasattr(self.site, "Latitude"):
                    self.form.siteLatitude.setValue(self.site.Latitude)
                elif hasattr(self.site, "RefLatitude"):
                    self.form.siteLatitude.setValue(self.site.RefLatitude)
                if hasattr(self.site, "Elevation"):
                    self.form.siteElevation.setProperty("value", self.site.Elevation)
                elif hasattr(self.site, "RefElevation"):
                    self.form.siteElevation.setProperty("value", self.site.RefElevation)
                if hasattr(self.site, "Declination"):
                    self.form.siteDeclination.setValue(self.site.Declination)
            buildings = []
            if self.site and self.project:
                from nativeifc import ifc_tools

                buildings = ifc_tools.get_children(self.site, ifctype="IfcBuilding")
                buildings = list(filter(None, [ifc_tools.get_object(b) for b in buildings]))
            if not buildings:
                buildings = [o for o in doc.Objects if getattr(o, "IfcType", "") == "Building"]
            if buildings:
                self.building = buildings[0]
                self.form.buildingName.setText(self.building.Label)
            levels = []
            if self.building and self.project:
                from nativeifc import ifc_tools

                levels = ifc_tools.get_children(self.building, ifctype="IfcBuildingStorey")
                levels = list(filter(None, [ifc_tools.get_object(l) for l in levels]))
            if not levels:
                levels = [o for o in doc.Objects if getattr(o, "IfcType", "") == "Building Storey"]
            if levels:
                self.form.countLevels.setValue(len(levels))

        self.changeCreateFile()

        # Show dialog
        self.form.show()

    def reject(self):

        self.form.hide()
        del self.form
        return True

    def accept(self):

        import Arch
        import Draft
        import FreeCADGui
        import Part
        from draftutils import params
        from draftutils import utils

        axes = []
        outline = None
        outtext = None
        human = None
        grp = None

        if self.form.createFile.isChecked():
            self.project = None
            self.site = None
            self.building = None

        # Reading form values
        buildingWidth = self.form.buildingWidth.property("rawValue")
        buildingLength = self.form.buildingLength.property("rawValue")
        distVAxes = self.form.distVAxes.property("rawValue")
        distHAxes = self.form.distHAxes.property("rawValue")
        levelHeight = self.form.levelHeight.property("rawValue")
        color = self.form.lineColor.property("color").getRgbF()[:3]

        # Document creation
        doc = FreeCAD.ActiveDocument
        if self.form.createFile.isChecked():
            doc = FreeCAD.newDocument()
            if self.form.projectName.text():
                doc.Label = self.form.projectName.text()
        if doc:
            FreeCAD.setActiveDocument(doc.Name)

        # Project creation
        if self.form.groupProject.isChecked():
            if self.project is None:
                from nativeifc import ifc_tools

                if self.form.radioNativeUnlocked.isChecked():
                    self.project = ifc_tools.create_document_object(doc, silent=True)
                    if self.form.projectName.text():
                        self.project.Label = self.form.projectName.text()
                elif self.form.radioNativeLocked.isChecked():
                    self.project = ifc_tools.convert_document(doc, silent=True)

        # Site creation or edition
        if self.form.groupSite.isChecked():
            if not self.site:
                self.site = Arch.makeSite()
            if self.project:
                from nativeifc import ifc_tools

                self.site = ifc_tools.aggregate(self.site, self.project)
            self.site.Label = self.form.siteName.text()
            if hasattr(self.site, "Address"):
                self.site.Address = self.form.siteAddress.text()
            elif hasattr(self.site, "SiteAddress"):
                self.site.SiteAddress = self.form.siteAddress.text()
            if hasattr(self.site, "Longitude"):
                self.site.Longitude = self.form.siteLongitude.value()
            elif hasattr(self.site, "RefLongitude"):
                self.site.RefLongitude = self.form.siteLongitude.value()
            if hasattr(self.site, "Latitude"):
                self.site.Latitude = self.form.siteLatitude.value()
            elif hasattr(self.site, "RefLatitude"):
                self.site.RefLatitude = self.form.siteLatitude.value()
            if hasattr(self.site, "Declination"):
                self.site.Declination = self.form.siteDeclination.value()
            elev = self.form.siteElevation.property("value")
            if hasattr(self.site, "Elevation"):
                self.site.Elevation = elev
            elif hasattr(self.site, "RefElevation"):
                self.site.RefElevation = elev

        # Building creation or edition
        if self.form.groupBuilding.isChecked():
            building_group_before_aggregate = []
            if not self.building:
                self.building = Arch.makeBuilding()
            if self.project:
                from nativeifc import ifc_tools

                building_group_before_aggregate = self.building.Group
                if self.site:
                    self.building = ifc_tools.aggregate(self.building, self.site)
                else:
                    self.building = ifc_tools.aggregate(self.building, self.project)
            elif self.site:
                self.site.Group = [self.building]
            self.building.Label = self.form.buildingName.text()
            if hasattr(self.building, "BuildingType"):
                self.building.BuildingType = self.form.buildingUse.currentText()

            # Detect existing BuildingLayout contents
            building_groups = self.building.Group + building_group_before_aggregate
            grps = [o for o in building_groups if o.Name.startswith("BuildingLayout")]
            if grps:
                grp = grps[0]
            if grp:
                axes = [o for o in grp.Group if utils.get_type(o) in ("Axis", "AxisSystem")]
                outlines = [o for o in grp.Group if utils.get_type(o) == "Rectangle"]
                if outlines:
                    outline = outlines[0]
                outtexts = [o for o in grp.Group if utils.get_type(o) == "Text"]
                if outtexts:
                    outtext = outtexts[0]
                humans = [o for o in grp.Group if o.Name.startswith("Human")]
                if humans:
                    human = humans[0]
            else:
                if (
                    self.form.countVAxes.value()
                    or self.form.countHAxes.value()
                    or (buildingWidth and buildingLength)
                    or self.form.buildingName.text()
                    or self.form.addHumanFigure.isChecked()
                ):
                    grp = doc.addObject("App::DocumentObjectGroup", "BuildingLayout")
                    grp.Label = translate("BIM", "Building Layout")
            if grp is not None:
                self.building.addObject(grp)

            # Axes
            axisV = None
            if not axes and self.form.countVAxes.value() and distVAxes:
                axisV = Arch.makeAxis(
                    num=self.form.countVAxes.value(), size=distVAxes, name="vaxis"
                )
                axisV.Label = translate("BIM", "Vertical Axes")
                axisV.ViewObject.BubblePosition = "Both"
                axisV.ViewObject.LineWidth = self.form.lineWidth.value()
                axisV.ViewObject.FontSize = params.get_param("textheight")
                axisV.ViewObject.BubbleSize = params.get_param("textheight") * 1.43
                axisV.ViewObject.LineColor = color
            axisH = None
            if not axes and self.form.countHAxes.value() and distHAxes:
                axisH = Arch.makeAxis(
                    num=self.form.countHAxes.value(), size=distHAxes, name="haxis"
                )
                axisH.Label = translate("BIM", "Horizontal Axes")
                axisH.ViewObject.BubblePosition = "Both"
                axisH.ViewObject.NumberingStyle = "A,B,C"
                axisH.ViewObject.LineWidth = self.form.lineWidth.value()
                axisH.ViewObject.FontSize = params.get_param("textheight")
                axisH.ViewObject.BubbleSize = params.get_param("textheight") * 1.43
                axisH.Placement.Rotation = FreeCAD.Rotation(FreeCAD.Vector(0, 0, 1), 90)
                axisH.ViewObject.LineColor = color
            if axisV is not None and axisH is not None:
                axisG = Arch.makeAxisSystem([axisH, axisV])
                axisG.Label = translate("BIM", "Axes")
                grp.addObject(axisG)
            else:
                if axisV is not None:
                    grp.addObject(axisV)
                if axisH is not None:
                    grp.addObject(axisH)

            # Outline
            if buildingWidth and buildingLength:
                if outline is None:
                    outline = Draft.make_rectangle(buildingLength, buildingWidth, face=False)
                    outline.Label = translate("BIM", "Building Outline")
                    outline.ViewObject.DrawStyle = "Dashed"
                    grp.addObject(outline)
                outline.ViewObject.LineColor = color
                outline.ViewObject.LineWidth = self.form.lineWidth.value() * 2
                outline.Length = buildingLength
                outline.Height = buildingWidth

            # Label
            if self.form.buildingName.text():
                buildingname = self.form.buildingName.text()
                if outtext is None:
                    outtext = Draft.make_text(
                        [buildingname],
                        FreeCAD.Vector(
                            params.get_param("textheight") * 0.3,
                            -params.get_param("textheight") * 1.43,
                            0,
                        ),
                    )
                    outtext.Label = translate("BIM", "Building Label")
                    grp.addObject(outtext)
                else:
                    outtext.Text = [buildingname]
                outtext.ViewObject.TextColor = color

            # Human
            if self.form.addHumanFigure.isChecked():
                if human is None:
                    from draftguitools import gui_trackers

                    pts = gui_trackers.gridTracker.get_human_figure(None)
                    human = FreeCAD.ActiveDocument.addObject("Part::Feature", "Human")
                    human.Shape = Part.makePolygon(pts)
                    human.Placement.move(FreeCAD.Vector(500, 500, 0))
                    grp.addObject(human)

            if self.form.countLevels.value() and not levelHeight:
                from PySide import QtGui

                msg = QtGui.QMessageBox(self.form)
                msg.setIcon(QtGui.QMessageBox.Warning)
                msg.setWindowTitle(translate("BIM", "Zero Level Height"))
                msg.setText(translate("BIM", "Level height is zero. No levels will be created."))
                msg.setInformativeText(
                    translate("BIM", "Set the level height to a non-zero value.")
                )
                msg.exec()

            if self.form.countLevels.value() and levelHeight:
                groups = []
                for i in range(self.form.groupsList.count()):
                    groups.append(self.form.groupsList.item(i).text())
                existing_levels = [
                    o for o in building_groups if utils.get_type(o) == "BuildingPart"
                ]
                h = (
                    max([o.Placement.Base.z + o.Height.Value for o in existing_levels])
                    if existing_levels
                    else 0
                )
                for i in range(self.form.countLevels.value()):
                    lev = Arch.makeFloor()
                    lev.Label = translate("BIM", "Level") + " " + str(i + len(existing_levels))
                    lev.Height = levelHeight
                    lev.Placement.move(FreeCAD.Vector(0, 0, h))
                    if self.project and self.building:
                        from nativeifc import ifc_tools

                        lev = ifc_tools.aggregate(lev, self.building)
                    elif self.building:
                        self.building.addObject(lev)
                    h += levelHeight
                    for group in groups:
                        levGroup = FreeCAD.ActiveDocument.addObject("App::DocumentObjectGroup")
                        levGroup.Label = group
                        if self.project:
                            from nativeifc import ifc_tools

                            ifc_tools.aggregate(levGroup, lev)
                        else:
                            lev.addObject(levGroup)

        FreeCAD.ActiveDocument.recompute()

        # Fit zoom
        if outline:
            FreeCADGui.Selection.clearSelection()
            FreeCADGui.Selection.addSelection(outline)
            FreeCADGui.ActiveDocument.ActiveView.sendMessage("ViewSelection")
            FreeCADGui.Selection.clearSelection()

        # Aggregate layout group
        if self.building and grp:
            if hasattr(self.building, "IfcClass"):
                from nativeifc import ifc_tools

                ifc_tools.aggregate(grp, self.building)

        self.form.hide()

        FreeCAD.ActiveDocument.recompute()
        if hasattr(FreeCADGui, "Snapper"):
            FreeCADGui.Snapper.show()
        if self.form.radioNativeLocked.isChecked():
            from nativeifc import ifc_status

            ifc_status.set_button(True, True)
        return self.reject()

    def changeCreateFile(self, create=None):
        if create is None:
            create = self.form.createFile.isChecked()

        if create:
            self.form.groupProject.setEnabled(True)
        elif self.project is None:
            self.form.groupProject.setEnabled(True)
        else:
            self.form.groupProject.setEnabled(False)

    def addGroup(self):
        from PySide import QtCore, QtGui

        it = QtGui.QListWidgetItem(translate("BIM", "New Group"))
        it.setFlags(it.flags() | QtCore.Qt.ItemIsEditable)
        self.form.groupsList.addItem(it)

    def delGroup(self):
        r = self.form.groupsList.currentRow()
        if r >= 0:
            self.form.groupsList.takeItem(r)

    def savePreset(self):
        import Arch
        from PySide import QtGui

        res = QtGui.QInputDialog.getText(
            None,
            translate("BIM", "Save Preset"),
            translate("BIM", "Preset name"),
            QtGui.QLineEdit.Normal,
            "DefaultProject",
        )
        if res[1]:
            name = res[0]
            presetdir = os.path.join(FreeCAD.getUserAppDataDir(), "BIM")
            if not os.path.isdir(presetdir):
                os.mkdir(presetdir)

            groups = []
            for i in range(self.form.groupsList.count()):
                groups.append(self.form.groupsList.item(i).text())

            form = self.form

            presets: dict[str, object] = {
                "createFile": int(form.createFile.isChecked()),
                "groupProject": int(form.groupProject.isChecked()),
                "lockedIfc": int(self.form.radioNativeLocked.isChecked()),
                "projectName": form.projectName.text(),
                "groupSite": int(form.groupSite.isChecked()),
                "siteName": form.siteName.text(),
                "siteAddress": form.siteAddress.text(),
                "siteLongitude": form.siteLongitude.value(),
                "siteLatitude": form.siteLatitude.value(),
                "siteDeclination": form.siteDeclination.value(),
                "siteElevation": form.siteElevation.property("value").UserString,
                "groupBuilding": int(form.groupBuilding.isChecked()),
                "buildingName": form.buildingName.text(),
                "buildingUse": form.buildingUse.currentIndex(),
                "buildingLength": form.buildingLength.property("value").UserString,
                "buildingWidth": form.buildingWidth.property("value").UserString,
                "countVAxes": form.countVAxes.value(),
                "distVAxes": form.distVAxes.property("value").UserString,
                "countHAxes": form.countHAxes.value(),
                "distHAxes": form.distHAxes.property("value").UserString,
                "countLevels": form.countLevels.value(),
                "levelHeight": form.levelHeight.property("value").UserString,
                "lineWidth": form.lineWidth.value(),
                "lineColor": form.lineColor.property("color").getRgbF()[:3],
                "groups": ";;".join(groups),
                "addHumanFigure": int(form.addHumanFigure.isChecked()),
            }

            preset = f"# FreeCAD BIM Project setup preset { name }\n"

            for key, value in presets.items():
                preset += f"{ key }={ value }\n"

            f = open(os.path.join(presetdir, name + ".txt"), "w")
            f.write(preset)
            f.close()
            self.fillPresets()

    def fillPresets(self):
        self.form.presets.clear()
        self.form.presets.addItem(translate("BIM", "User preset"))
        presetdir = os.path.join(FreeCAD.getUserAppDataDir(), "BIM")
        if os.path.isdir(presetdir):
            for f in os.listdir(presetdir):
                if f.endswith(".txt"):
                    self.form.presets.addItem(os.path.splitext(f)[0])

    def getPreset(self, preset):
        import Arch
        from PySide import QtGui

        preset = self.form.presets.itemText(preset)
        pfile = os.path.join(FreeCAD.getUserAppDataDir(), "BIM", preset + ".txt")
        if os.path.exists(pfile):
            f = open(pfile, "r")
            buf = f.read()
            f.close()
            lines = buf.split("\n")
            for line in lines:
                if line:
                    if line[0] != "#":
                        s = line.split("=")
                        if s[0] == "createFile":
                            self.form.createFile.setChecked(bool(int(s[1])))
                        elif s[0] == "groupProject":
                            self.form.groupProject.setChecked(bool(int(s[1])))
                        elif s[0] == "lockedIfc":
                            val = bool(int(s[1]))
                            self.form.radioNativeLocked.setChecked(val)
                            self.form.radioNativeUnlocked.setChecked(not val)
                        elif s[0] == "projectName":
                            self.form.projectName.setText(s[1])
                        elif s[0] == "groupSite":
                            self.form.groupSite.setChecked(bool(int(s[1])))
                        elif s[0] == "siteName":
                            self.form.siteName.setText(s[1])
                        elif s[0] == "siteAddress":
                            self.form.siteAddress.setText(s[1])
                        elif s[0] == "siteLongitude":
                            self.form.siteLongitude.setValue(float(s[1]))
                        elif s[0] == "siteLatitude":
                            self.form.siteLatitude.setValue(float(s[1]))
                        elif s[0] in ("siteDeclination", "siteDeviation"):
                            self.form.siteDeclination.setValue(float(s[1]))
                        elif s[0] == "siteElevation":
                            self.form.siteElevation.setProperty("value", Units.Quantity(s[1]))
                        elif s[0] == "groupBuilding":
                            self.form.groupBuilding.setChecked(bool(int(s[1])))
                        elif s[0] == "buildingName":
                            self.form.buildingName.setText(s[1])
                        elif s[0] == "buildingUse":
                            self.form.buildingUse.setCurrentIndex(int(s[1]))
                        elif s[0] == "buildingLength":
                            self.form.buildingLength.setProperty("value", Units.Quantity(s[1]))
                        elif s[0] == "buildingWidth":
                            self.form.buildingWidth.setProperty("value", Units.Quantity(s[1]))
                        elif s[0] == "countVAxes":
                            self.form.countVAxes.setValue(int(s[1]))
                        elif s[0] == "distVAxes":
                            self.form.distVAxes.setProperty("value", Units.Quantity(s[1]))
                        elif s[0] == "countHAxes":
                            self.form.countHAxes.setValue(int(s[1]))
                        elif s[0] == "distHAxes":
                            self.form.distHAxes.setProperty("value", Units.Quantity(s[1]))
                        elif s[0] == "countLevels":
                            self.form.countLevels.setValue(int(s[1]))
                        elif s[0] == "levelHeight":
                            self.form.levelHeight.setProperty("value", Units.Quantity(s[1]))
                        elif s[0] == "lineWidth":
                            self.form.lineWidth.setValue(int(s[1]))
                        elif s[0] == "lineColor":
                            col = tuple([float(t) for t in s[1].strip("(").strip(")").split(",")])
                            col = QtGui.QColor.fromRgbF(*col)
                            self.form.lineColor.setProperty("color", col)
                        elif s[0] == "groups":
                            groups = s[1].split(";;")
                            self.form.groupsList.clear()
                            self.form.groupsList.addItems(groups)
                        elif s[0] == "addHumanFigure":
                            self.form.addHumanFigure.setChecked(bool(int(s[1])))


FreeCADGui.addCommand("BIM_ProjectManager", BIM_ProjectManager())
