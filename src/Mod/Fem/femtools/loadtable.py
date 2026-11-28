# SPDX-License-Identifier: LGPL-2.1-or-later

# ***************************************************************************
# *   Copyright (c) 2026 The FreeCAD project association <fpa@freecad.org>  *
# *                                                                         *
# *   This file is part of FreeCAD.                                         *
# *                                                                         *
# *   FreeCAD is free software: you can redistribute it and/or modify it    *
# *   under the terms of the GNU Lesser General Public License as           *
# *   published by the Free Software Foundation, either version 2.1 of the  *
# *   License, or (at your option) any later version.                       *
# *                                                                         *
# *   FreeCAD is distributed in the hope that it will be useful, but        *
# *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
# *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU      *
# *   Lesser General Public License for more details.                       *
# *                                                                         *
# *   You should have received a copy of the GNU Lesser General Public      *
# *   License along with FreeCAD. If not, see                               *
# *   <https://www.gnu.org/licenses/>.                                      *
# *                                                                         *
# ***************************************************************************

__title__ = "FreeCAD FEM tables of loads given at points"
__author__ = "The FreeCAD project association"
__url__ = "https://www.freecad.org"

## @package loadtable
#  \ingroup FEM
#  \brief a load known at points (x, y, z, value), read from a sheet, a CSV file or rows

import csv
import re

import numpy as np

from FreeCAD import Base, Units

HEADER_UNIT = re.compile(r"\[([^\]]*)\]")
# A cell is a number then unit names, never an expression
NUMBER = re.compile(r"([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)[^\S\n]*(.*)")
# One digit only, a longer exponent wraps around modulo 256 in Units
FACTOR = r"([^\W\d_]+)(?:\^(-?[1-9]))?"
UNIT_NAME = re.compile(rf"(1/)?{FACTOR}(?:\s*[*/]\s*{FACTOR})*")
COLUMNS = ("x", "y", "z", "value")
_unit_names = {}


def _plural(count, word):
    return f"{count} {word}" + ("" if count == 1 else "s")


def _short(text):
    text = " ".join(str(text).split())
    return text if len(text) <= 40 else text[:37] + "..."


def _looks_like_data(name):
    found = NUMBER.fullmatch(name.strip())
    return bool(found) and (not found.group(2) or bool(UNIT_NAME.fullmatch(found.group(2))))


def _shown(unit):
    # The unit as the user schema writes it, t/s^3 is shown as W/m^2
    return Units.Quantity(f"1 {unit}").getUserPreferred()[2]


def _expected(value_unit):
    return [Units.Quantity("1 mm").Unit] * 3 + [Units.Quantity(f"1 {value_unit}").Unit]


def _unit(text, example, owner):
    # Units.Quantity reads 'metre' as m + e and dies, the expression parser refuses it
    # No alias can take a unit name, the cache holds for any owner
    if text in _unit_names:
        return _unit_names[text]
    unknown = f"'{text}' is not a unit FreeCAD reads, like {example}"
    if not text:
        raise ValueError(f"no unit between the brackets, like [{example}]")
    if not UNIT_NAME.fullmatch(text):
        raise ValueError(f"'{text}' is not unit names joined by * and /, like {example}")
    quantity = Units.Quantity(1.0, Units.Unit())
    divide = text.startswith("1/")
    for operator, name, power in re.findall(rf"([*/]?)\s*{FACTOR}", text.removeprefix("1/")):
        divide = operator == "/" or (divide and not operator)
        if name not in _unit_names:
            try:
                _unit_names[name] = owner.evalExpression(f"1 {name}")
            except Base.ParserError:
                raise ValueError(unknown) from None
        try:
            factor = _unit_names[name] ** int(power or 1)
            quantity = quantity / factor if divide else quantity * factor
        except ArithmeticError:
            raise ValueError(f"'{text}' has an exponent FreeCAD can't hold") from None
    _unit_names[text] = quantity
    return quantity


def _cell(cell, column, column_unit, example, owner, no_unit):
    # A cell keeps its own unit, a bare number takes the one of its column
    if isinstance(cell, Units.Quantity):
        quantity = cell
    elif isinstance(cell, (int, float)):
        quantity = Units.Quantity(float(cell), Units.Unit())
    else:
        text = str(cell).strip()
        found = NUMBER.fullmatch(text)
        if not text:
            raise ValueError(f"empty cell in column {COLUMNS[column]}")
        if not found:
            raise ValueError(f"'{_short(text)}' is not a number followed by a unit")
        number, unit = found.groups()
        if re.match(r",\d", unit):
            raise ValueError(f"'{text}' has a decimal comma, write 1.5")
        if re.match(r"\d(?!/)", unit):
            raise ValueError(f"'{text}' has a space inside a number")
        scale = _unit(unit, example, owner) if unit else Units.Quantity(1.0, Units.Unit())
        quantity = float(number) * scale
    if quantity.Unit == Units.Unit():
        if column_unit is None:
            raise ValueError(
                f"column {COLUMNS[column]} has no unit, {no_unit.format(example=example)}"
            )
        quantity = quantity.Value * column_unit
    return quantity


def _to_points(rows, units, value_unit, where, owner, no_unit):
    # Each entry is (number, cells, shown), number being the row or line the user sees
    expected = _expected(value_unit)
    examples = ["mm"] * 3 + [_shown(value_unit)]
    points = []
    for number, cells, shown in rows:
        while cells and cells[-1] == "":
            cells, shown = cells[:-1], shown[:-1]
        if len(cells) != 4:
            hint = ", if a number has a decimal comma write 1.5" if len(cells) > 4 else ""
            raise ValueError(
                f"Load table {where} {number} has {_plural(len(cells), 'value')}, "
                f"give x, y, z and value only{hint}"
            )
        try:
            point = []
            for column, (cell, unit, text) in enumerate(zip(cells, units, shown)):
                quantity = _cell(cell, column, unit, examples[column], owner, no_unit)
                if quantity.Unit != expected[column]:
                    if column < 3:
                        raise ValueError(f"'{_short(text)}' is not a length")
                    raise ValueError(
                        f"'{_short(text)}' does not have the dimension of the value, "
                        f"like {examples[3]}"
                    )
                point.append(quantity.getValueAs(value_unit if column == 3 else "mm").Value)
                if not np.isfinite(point[-1]):
                    raise ValueError(f"'{_short(text)}' is not finite")
        except ValueError as error:
            cells_shown = ", ".join(_short(text) for text in shown)
            raise ValueError(f"Load table {where} {number} ({cells_shown}): {error}") from None
        points.append(point)
    if not points:
        raise ValueError("Load table has no points, give rows of x, y, z and value")
    return np.array(points, dtype=float).reshape(-1, 4)


def _header_units(names, value_unit, where, number, owner):
    # The unit of each column as a quantity of 1, None when the header gives none
    while names and names[-1] == "":
        names = names[:-1]
    if len(names) != 4:
        other_separator = len(names) == 1 and re.search("[;\t]", names[0])
        hint = ", the separator is a comma" if other_separator else ""
        raise ValueError(
            f"Load table header has {_plural(len(names), 'column')} ({', '.join(names)}), "
            f"give x, y, z and value only, like 'x [mm]'{hint}"
        )
    if any(_looks_like_data(name) for name in names):
        raise ValueError(
            f"Load table {where} {number} ({', '.join(names)}) reads as data, it has to be the "
            f"header, like 'x [mm], y [mm], z [mm], value [{_shown(value_unit)}]'"
        )
    expected = _expected(value_unit)
    units = []
    for column, name in enumerate(names):
        found = HEADER_UNIT.search(name)
        if not found:
            units.append(None)
            continue
        try:
            example = "mm" if column < 3 else _shown(value_unit)
            unit = _unit(found.group(1).strip(), example, owner)
        except ValueError as error:
            raise ValueError(f"Load table header '{name}': {error}") from None
        if unit.Unit != expected[column]:
            if column < 3:
                kind = "a length"
            else:
                kind = f"a unit of the value, like {_shown(value_unit)}"
            raise ValueError(f"Load table header '{name}': '{found.group(1)}' is not {kind}")
        units.append(unit)
    return units


def points_from_rows(rows, value_unit, owner):
    """Rows "x, y, z, value", each cell with its unit, read through the expressions of owner"""
    entries = []
    for number, row in enumerate(rows, start=1):
        if row.strip():
            cells = [cell.strip() for cell in row.split(",")]
            entries.append((number, cells, cells))
    no_unit = "write it in the cell like '1 {example}'"
    return _to_points(entries, [None] * 4, value_unit, "row", owner, no_unit)


def points_from_csv(path, value_unit, owner):
    """CSV file, first line "x [mm], y [mm], z [mm], flux [W/m^2]" then the values"""
    if not path:
        raise ValueError("Load table has no CSV file, choose one")
    lines, end = [], 0
    try:
        with open(path, newline="", encoding="utf-8-sig") as handle:
            reader = csv.reader(handle)
            for line in reader:
                # A quoted cell can span lines, a record starts after the previous one
                lines.append((end + 1, [cell.strip() for cell in line]))
                end = reader.line_num
    except UnicodeDecodeError:
        raise ValueError(
            f"Load table file {path} is not UTF-8 text, save it as CSV UTF-8"
        ) from None
    except csv.Error as error:
        raise ValueError(f"Load table line {end + 1} of {path}: {error}") from None
    except OSError:
        raise ValueError(
            f"Load table file {path} can't be read, check that it is a file you can open"
        ) from None
    lines = [(number, line) for number, line in lines if any(line)]
    if not lines:
        raise ValueError(
            f"Load table file {path} is empty, give a header like 'x [mm]' then the values"
        )
    units = _header_units(lines[0][1], value_unit, "line", lines[0][0], owner)
    rows = [(n, line, line) for n, line in lines[1:]]
    no_unit = "write it in the cell or in the header like '[{example}]'"
    return _to_points(rows, units, value_unit, "line", owner, no_unit)


def points_from_sheet(sheet, value_unit):
    """Spreadsheet, columns A to D, row 1 the same header as a CSV file"""
    if sheet is None:
        raise ValueError("Load table has no spreadsheet, choose one")
    if sheet.TypeId != "Spreadsheet::Sheet":
        raise ValueError(f"Load table object '{sheet.Label}' is not a spreadsheet, choose one")
    if "Invalid" in sheet.State:
        raise ValueError(
            f"Load table spreadsheet '{sheet.Label}' has an error in a cell, check its formulas"
        )
    # A cell edited since the last recompute, or fed by an object edited since, holds its
    # old value
    for source in [sheet] + sheet.OutListRecursive:
        if "Touched" in source.State:
            fed = "" if source is sheet else f", it depends on '{source.Label}' which"
            raise ValueError(
                f"Load table spreadsheet '{sheet.Label}'{fed} is not recomputed, recompute it"
            )
    header = [sheet.getContents(f"{col}1") for col in "ABCD"]
    shown = ", ".join(text.lstrip("'=") for text in header)
    if not any(header):
        raise ValueError(
            "Load table row 1 is empty, it has to be the header, "
            f"like 'x [mm], y [mm], z [mm], value [{_shown(value_unit)}]'"
        )
    # A text cell starts with one apostrophe that's not part of its text
    if any(text and not text.startswith("'") for text in header):
        raise ValueError(
            f"Load table row 1 ({shown}) reads as data, it has to be the "
            f"header, like 'x [mm], y [mm], z [mm], value [{_shown(value_unit)}]'"
        )
    units = _header_units([text[1:] for text in header], value_unit, "row", 1, sheet)
    used = [re.fullmatch(r"([A-D])(\d+)", cell) for cell in sheet.getNonEmptyCells()]
    last = max([int(found.group(2)) for found in used if found] + [1])
    rows = []
    for row in range(2, last + 1):
        contents = [sheet.getContents(f"{col}{row}") for col in "ABCD"]
        if not any(contents):
            continue
        cells = [sheet.get(f"{col}{row}") if text else "" for col, text in zip("ABCD", contents)]
        rows.append((row, cells, [text.lstrip("'=") for text in contents]))
    no_unit = "write it in the cell or in the header like '[{example}]'"
    return _to_points(rows, units, value_unit, "row", sheet, no_unit)


def points_from_object(obj, value_unit):
    """The table a constraint points to, whatever its source"""
    if obj.TableSource == "Spreadsheet":
        return points_from_sheet(obj.TableSheet, value_unit)
    if obj.TableSource == "File":
        return points_from_csv(obj.TableFile, value_unit, obj)
    return points_from_rows(obj.TableRows, value_unit, obj)


def interpolate(points, queries, neighbours=4, power=2.0, budget=2e7):
    """Inverse distance weighting of points (x, y, z, value) at the query positions

    A query on a data point takes its value. Queries go by chunks sized so the
    distance arrays hold about budget numbers whatever the table length.
    """
    xyz, values = points[:, :3], points[:, 3]
    queries = np.asarray(queries, dtype=float).reshape(-1, 3)
    count = min(neighbours, len(values))
    chunk = max(1, int(budget // (3 * len(values))))
    result = np.empty(len(queries))
    for start in range(0, len(queries), chunk):
        block = queries[start : start + chunk]
        dist = np.linalg.norm(block[:, None, :] - xyz[None, :, :], axis=2)
        nearest = np.argpartition(dist, count - 1, axis=1)[:, :count]
        near_dist = np.take_along_axis(dist, nearest, axis=1)
        weights = 1.0 / np.maximum(near_dist, 1e-12) ** power
        result[start : start + len(block)] = (weights * values[nearest]).sum(axis=1) / weights.sum(
            axis=1
        )
    return result
