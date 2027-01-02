# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

"""Read the BIM workbench’s IFC property-set enumeration data."""

import csv
import os

import FreeCAD


def readPsetEnumerationData(csvfile):
    """Read the enumerated IFC properties from a csv file.

    Each line of the file is ``pset;property;enumeration name;value;value…``.
    Returns a dict ``{(property set, property): (enumeration name, [values])}``,
    empty if the file does not exist."""

    result = {}
    if os.path.exists(csvfile):
        with open(csvfile, "r") as f:
            for row in csv.reader(f, delimiter=";"):
                if len(row) > 3:
                    result[(row[0], row[1])] = (row[2], row[3:])
    return result


def readPsetEnumerations(csvfile):
    """Read the allowed values of enumerated IFC properties from a csv file.

    Returns a dict ``{(property set, property): [values]}``."""

    data = readPsetEnumerationData(csvfile)
    return {key: values for key, (name, values) in data.items()}


def getPsetEnumerationsPath():
    "returns the path of the csv file holding the allowed values of enumerated properties"

    return os.path.join(FreeCAD.getResourceDir(), "Mod", "BIM", "Presets", "pset_enumerations.csv")
