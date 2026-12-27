# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2024 Yorik van Havre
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


from . import ifc_tools  # lazy import


def edit_classification(obj):
    """Edits the classification of this object"""

    element = ifc_tools.get_ifc_element(obj)
    ifcfile = ifc_tools.get_ifcfile(obj)
    if not element or not ifcfile:
        return
    # TODO: remove previous reference?
    # ifc_tools.api_run("classification.remove_reference",
    #                   ifcfile, reference=ref, products=[obj])
    classifications = ifcfile.by_type("IfcClassification")
    classification = getattr(obj, "Classification", "")
    if classification:
        cname, code = classification.split(" ", 1)
        cnames = [c.Name for c in classifications]
        if cname in cnames:
            system = classifications[cnames.index(cname)]
        else:
            system = ifc_tools.api_run(
                "classification.add_classification", ifcfile, classification=cname
            )
        for ref in getattr(system, "HasReferences", []):
            if code in (ref.Name, ref.Identification):
                assign_reference(ifcfile, element, system, ref)
                break
        else:
            ifc_tools.api_run(
                "classification.add_reference",
                ifcfile,
                products=[element],
                classification=system,
                identification=code,
            )
    else:
        # classification property is empty
        # collect the references first, because removing one also deletes its relationships
        refs = {
            rel.RelatingClassification
            for rel in getattr(element, "HasAssociations", [])
            if rel.is_a("IfcRelAssociatesClassification")
            and rel.RelatingClassification.is_a("IfcClassificationReference")
        }
        for ref in refs:
            # this only removes the reference itself if it has no other users
            ifc_tools.api_run(
                "classification.remove_reference",
                ifcfile,
                reference=ref,
                products=[element],
            )
        # TODO: Remove IfcClassification too?


def assign_reference(ifcfile, element, system, ref):
    """Assigns an existing classification reference to the given element"""

    rels = ref.ClassificationRefForObjects
    if any(element in rel.RelatedObjects for rel in rels):
        return
    if rels:
        ifc_tools.api_run(
            "attribute.edit_attributes",
            ifcfile,
            product=rels[0],
            attributes={"RelatedObjects": [*rels[0].RelatedObjects, element]},
        )
    else:
        ifc_tools.api_run(
            "classification.add_reference",
            ifcfile,
            products=[element],
            classification=system,
            reference=ref,
        )


def show_classification(obj):
    """Loads the classification of this object"""

    element = ifc_tools.get_ifc_element(obj)
    ifcfile = ifc_tools.get_ifcfile(obj)
    if not element or not ifcfile:
        return
    for system in ifcfile.by_type("IfcClassification"):
        for ref in getattr(system, "HasReferences", []):
            for rel in ref.ClassificationRefForObjects:
                if element in rel.RelatedObjects:
                    if not "Classification" in obj.PropertiesList:
                        obj.addProperty("App::PropertyString", "Classification", "IFC", locked=True)
                    sname = system.Name
                    cname = ref.Name or ref.Identification
                    obj.Classification = sname + " " + cname
                    break
