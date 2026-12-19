# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2026 The FreeCAD project association <fpa@freecad.org>  *
# *                                                                         *
# *   This file is part of the FreeCAD CAx development system.              *
# *                                                                         *
# *   This program is free software; you can redistribute it and/or modify  *
# *   it under the terms of the GNU Lesser General Public License (LGPL)    *
# *   as published by the Free Software Foundation; either version 2 of     *
# *   the License, or (at your option) any later version.                   *
# *   for detail see the LICENCE text file.                                 *
# *                                                                         *
# *   This program is distributed in the hope that it will be useful,       *
# *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
# *   GNU Library General Public License for more details.                  *
# *                                                                         *
# *   You should have received a copy of the GNU Library General Public     *
# *   License along with this program; if not, write to the Free Software   *
# *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  *
# *   USA                                                                   *
# *                                                                         *
# ***************************************************************************

__title__ = "FreeCAD FEM temperature dependent material tables"
__author__ = "The FreeCAD project association"
__url__ = "https://www.freecad.org"

## @package materialtables
#  \ingroup FEM
#  \brief temperature dependent material tables, from Materials arrays to solver rows

import math
import re
import sys

from FreeCAD import Units

# FEM material property: (Materials 2DArray property, columns kept after the temperature)
TABLES = {
    "ElasticTable": ("ElasticProperties", ("YoungsModulus", "PoissonRatio")),
    "ConductivityTable": ("ThermalProperties", ("ThermalConductivity",)),
    "SpecificHeatTable": ("ThermalProperties", ("SpecificHeat",)),
    "ExpansionTable": ("ThermalProperties", ("ThermalExpansionCoefficient",)),
}

# Units the values of a row are checked against, "" for a ratio, and a row to show the form
ROW_FORMS = {
    "ElasticTable": (("MPa", ""), "293.15 K, 119000 MPa, 0.34"),
    "ConductivityTable": (("W/m/K",), "293.15 K, 401 W/m/K"),
    "SpecificHeatTable": (("J/kg/K",), "293.15 K, 385 J/kg/K"),
    "ExpansionTable": (("1/K",), "293.15 K, 1.65e-05 1/K"),
}

# A cell starts with a number, the parser reads a bare unit as 1 of it and an empty cell as DBL_MIN
NUMBER_FIRST = re.compile(r"\s*[-+]?\.?\d")
NUMBER = re.compile(r"([-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)\s*(.*)", re.ASCII)
# A unit is names joined by * and /, like W/m/K, 1/K or kg/(mm*s^2)
FACTOR = r"(µ?[A-Za-z]+)(?:\^(?:(-?[1-7])|\((-?[1-7])\)))?"
PRODUCT = rf"{FACTOR}(?:\s*[*/]\s*{FACTOR})*"
TERM = rf"(?:{FACTOR}|\(\s*{PRODUCT}\s*\))"
# A / without its 1 takes a single term, the parser would divide by all that follows
UNIT = re.compile(rf"/\s*{TERM}|(?:1\s*/\s*)?{TERM}(?:\s*[*/]\s*{TERM})*")
UNIT_TOKEN = re.compile(rf"{FACTOR}|([*/()])")


def is_blank(quantity):
    # An empty card cell is parsed as a dimensionless DBL_MIN, see "empty input" in Base/Quantity.y
    return quantity.Unit == Units.Unit() and quantity.Value == sys.float_info.min


def rows_from_material(material, table):
    """Rows of a FEM table read from a Materials array, a row with an empty cell is dropped

    Each row is one string "temperature, value, ..." written without locale, the form
    the FEM material map already uses for scalars.
    """
    array_name, columns = TABLES[table]
    if not material.hasPhysicalProperty(array_name):
        return []
    names = [column.Name for column in material.PropertyObjects[array_name].Columns]
    indices = [names.index("Temperature")] + [names.index(name) for name in columns]

    rows = []
    for cells in material.getPhysicalValue(array_name).Array:
        kept = [cells[i] for i in indices]
        if any(is_blank(cell) for cell in kept):
            continue
        rows.append(", ".join(str(cell) for cell in kept))
    return rows


def tables_from_material(material):
    return {table: rows_from_material(material, table) for table in TABLES}


def quantity_name(unit):
    if unit == Units.Unit():
        return "ratio"
    return unit.Type


def with_article(name):
    return ("an " if name[0] in "AEIOUaeiou" else "a ") + name


def one_of(unit):
    """1 of a unit that matches UNIT, its names are parsed one by one and multiplied here"""
    product = Units.Quantity(1.0, Units.Unit())
    divide = divide_group = False
    for name, power, power_in_brackets, sign in UNIT_TOKEN.findall(unit):
        if sign == "(":
            divide, divide_group = False, divide
        elif sign == ")":
            divide_group = False
        elif sign:
            divide = sign == "/"
        else:
            # The parser adds up 'Cel' or 'eCeAK', and ends the process when their units differ
            # No sum in its grammar starts with a unit : after K* it takes one name or refuses
            Units.Unit(f"K*{name}")
            factor = Units.Quantity(f"1 {name}") ** int(power or power_in_brackets or 1)
            product = product / factor if divide != divide_group else product * factor
    return product


def one_quantity(text):
    """The quantity of a cell, None if it isn't one number followed by its unit

    Units.Quantity doesn't get the cell : it reads '300 K 400 K' as 700 K, and '119 000 MPa'
    or '210 m^9' raise a C++ exception no except can catch.
    """
    found = NUMBER.fullmatch(text.replace("\N{GREEK SMALL LETTER MU}", "µ"))
    if not found:
        return None
    number, unit = found.groups()
    if not unit:
        return Units.Quantity(float(number), Units.Unit())
    # '1/K' alone is a unit without its number
    if not UNIT.fullmatch(unit) or (number == "1" and unit.startswith("/")):
        return None
    try:
        return float(number) * one_of(unit)
    except (ValueError, ArithmeticError):
        return None


def read_row(row, units):
    """(cells, None) for a row that can be read, else (None, the reason in words)"""
    texts = row.split(",")
    if len(texts) != len(units) + 1:
        return None, f"it has {len(texts)} cells, {len(units) + 1} expected"
    cells = []
    for text, unit in zip(texts, ("K",) + units):
        cell_text = text.strip()
        if not cell_text:
            return None, "a cell is empty"
        if not NUMBER_FIRST.match(text):
            return None, f"'{cell_text}' doesn't start with a number"
        cell = one_quantity(cell_text)
        if cell is None:
            return None, f"'{cell_text}' isn't one number followed by its unit"
        # 1e400 parses to inf
        if not math.isfinite(cell.Value):
            return None, f"'{cell_text}' isn't finite"
        expected = Units.Quantity("1 " + unit).Unit if unit else Units.Unit()
        if cell.Unit != expected:
            wanted = with_article(quantity_name(expected))
            if cell.Unit == Units.Unit():
                reason = f"'{cell_text}' has no unit, {wanted} is expected"
            elif not cell.Unit.Type:
                # W/mK and the like have no name in FreeCAD
                reason = f"'{cell_text}' isn't {wanted}"
            else:
                reason = f"'{cell_text}' is {with_article(cell.Unit.Type)}, {wanted} is expected"
            # C is read as the coulomb, typed by hand or saved by an older array editor
            if not cells and cell.Unit.Type == "ElectricCharge":
                reason += ". C is the coulomb, not the degree Celsius"
            return None, reason
        cells.append(cell)
    if cells[0].getValueAs("K").Value < 0:
        return None, "the temperature is below 0 K"
    return cells, None


def sorted_rows(rows, table, owner):
    """Rows as (temperature in K, [quantities]), by rising temperature

    CalculiX does not sort a table: given in falling order it keeps the first value
    and does not interpolate, with no warning. The rows are typed by hand, a row that
    can't be read raises a ValueError naming it.
    """
    units, example = ROW_FORMS[table]
    parsed = []
    for row in rows:
        # The list editor leaves an empty item after a last Enter
        if not row.strip():
            continue
        cells, reason = read_row(row, units)
        if cells is None:
            raise ValueError(
                f"{owner}, {table}: can't read the row '{row}', {reason}. "
                f"Edit it in the {table} property of {owner} as '{example}', the temperature first."
            )
        parsed.append((cells[0].getValueAs("K").Value, cells[1:]))
    parsed.sort(key=lambda entry: entry[0])
    return parsed
