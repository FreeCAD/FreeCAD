<!--
SPDX-License-Identifier: LGPL-2.1-or-later
SPDX-FileCopyrightText: 2025 Furgo
SPDX-FileNotice: Part of the FreeCAD project.
-->

# Import module test fixtures

Test data files used by `importtests`, such as CAD files for the importers.

These files are copied into the build tree and installed under
`Mod/Import/importtests/fixtures` so tests can reference them at runtime.
Add each new file to `importtests_FIXTURES` in `src/Mod/Import/CMakeLists.txt`,
and get its path in a test with:

```python
from importtests.fixtures import fixture_path

path = fixture_path("example.dxf")
```

Record below where each file comes from.

## File sources

`rectangle_lines.dxf`: four lines forming a 10 mm x 5 mm rectangle.
Generated with [ezdxf](https://ezdxf.mozman.at) 1.4.4:

```python
import ezdxf

doc = ezdxf.new("R2000", units=ezdxf.units.MM)
msp = doc.modelspace()
for start, end in [((0, 0), (10, 0)), ((10, 0), (10, 5)), ((10, 5), (0, 5)), ((0, 5), (0, 0))]:
    msp.add_line(start, end, dxfattribs={"layer": "0"})
doc.saveas("rectangle_lines.dxf")
```

`polyline_meshes.dxf`: three POLYLINE entities: a polyface mesh (10 mm cube at
x = 40..50, with negative face indices), a 3 x 2 polygon mesh (flat 10 mm x 10 mm grid
at x = 20..30) and a closed 3D polyline (triangle at z = 20) whose VERTEX records have
flag 32. Written as a minimal R12 file with this script:

```python
def tag(code, value):
    return f"{code:>3}\n{value}\n"

def vertex(x, y, z, flags, indices=()):
    out = tag(0, "VERTEX") + tag(8, "0")
    out += tag(10, float(x)) + tag(20, float(y)) + tag(30, float(z)) + tag(70, flags)
    for code, index in zip((71, 72, 73, 74), indices):
        out += tag(code, index)
    return out

def polyline(flags, vertices, m=0, n=0):
    out = tag(0, "POLYLINE") + tag(8, "0") + tag(66, 1)
    out += tag(10, 0.0) + tag(20, 0.0) + tag(30, 0.0) + tag(70, flags)
    if m:
        out += tag(71, m) + tag(72, n)
    return out + "".join(vertices) + tag(0, "SEQEND") + tag(8, "0")

# Polyface mesh: 10 mm cube at x = 40..50, faces with invisible-edge (negative) indices.
corners = [(40, 0, 0), (50, 0, 0), (50, 10, 0), (40, 10, 0),
           (40, 0, 10), (50, 0, 10), (50, 10, 10), (40, 10, 10)]
faces = [(1, -2, 3, 4), (5, 8, -7, 6), (1, 5, 6, 2), (2, 6, 7, 3), (3, 7, 8, -4), (4, 8, 5, 1)]
cube = polyline(64, [vertex(*p, 192) for p in corners]
                + [vertex(0, 0, 0, 128, f) for f in faces], m=len(corners), n=len(faces))

# Polygon mesh: 3 x 2 vertices, a flat 10 mm x 10 mm grid at x = 20..30 made of two faces.
grid = polyline(16, [vertex(20 + 10 * j, 5 * i, 0, 64) for i in range(3) for j in range(2)],
                m=3, n=2)

# Closed 3D polyline (flags 1 + 8) whose vertices carry the 3D vertex flag 32.
triangle = polyline(9, [vertex(x, y, 20, 32) for x, y in ((0, 0), (10, 0), (0, 10))])

text = (tag(0, "SECTION") + tag(2, "HEADER")
        + tag(9, "$ACADVER") + tag(1, "AC1009")
        + tag(9, "$INSUNITS") + tag(70, 4)
        + tag(0, "ENDSEC")
        + tag(0, "SECTION") + tag(2, "TABLES")
        + tag(0, "TABLE") + tag(2, "LAYER") + tag(70, 1)
        + tag(0, "LAYER") + tag(2, "0") + tag(70, 0) + tag(62, 7) + tag(6, "CONTINUOUS")
        + tag(0, "ENDTAB") + tag(0, "ENDSEC")
        + tag(0, "SECTION") + tag(2, "ENTITIES")
        + cube + grid + triangle
        + tag(0, "ENDSEC") + tag(0, "EOF"))
with open("polyline_meshes.dxf", "w", newline="\n") as f:
    f.write(text)
```

`construction_lines_minsert.dxf`: an XLINE and a RAY in a drawing whose extents
($EXTMIN/$EXTMAX) span 100 x 50 mm, and a MINSERT of block `CELL` (3 columns 10 mm
apart, 2 rows 20 mm apart).

`lines_w_dimension.dxf`: two lines meeting at a corner, a linear dimension along one
of them and an angular dimension (35°) between them, as exported from a CAD program.
Its dimension blocks are named `DIMBLOCK1-Ebene 0` and `DIMBLOCK2-Ebene 0`; the second
draws the 35° arc around the corner, the arrowheads and the text.

`construction_lines_minsert.dxf` was written by this script:

```python
def tag(code, value):
    return f"{code:>3}\n{value}\n"

def point(code, x, y, z):
    return tag(code, float(x)) + tag(code + 10, float(y)) + tag(code + 20, float(z))

def section(name, body):
    return tag(0, "SECTION") + tag(2, name) + body + tag(0, "ENDSEC")

def header(*variables):
    return section("HEADER", tag(9, "$ACADVER") + tag(1, "AC1015") + "".join(variables))

def table(name, *entries):
    return tag(0, "TABLE") + tag(2, name) + tag(70, len(entries)) + "".join(entries) + tag(0, "ENDTAB")

LAYER_0 = tag(0, "LAYER") + tag(2, "0") + tag(70, 0) + tag(62, 7) + tag(6, "CONTINUOUS")

def line(start, end):
    return tag(0, "LINE") + tag(8, "0") + point(10, *start) + point(11, *end)

def block(name, flags, *entities):
    return (tag(0, "BLOCK") + tag(8, "0") + tag(2, name) + tag(70, flags) + point(10, 0, 0, 0)
            + tag(3, name) + "".join(entities) + tag(0, "ENDBLK") + tag(8, "0"))

def write(name, text):
    with open(name, "w", newline="\n") as f:
        f.write(text + tag(0, "EOF"))

# Construction lines and a block grid. The drawing extents (100 x 50) make construction lines
# reach 10 * |(100, 50, 0)| = 1118.03 mm beyond their base point.
write("construction_lines_minsert.dxf",
      header(tag(9, "$INSUNITS") + tag(70, 4),
             tag(9, "$EXTMIN") + point(10, 0, 0, 0),
             tag(9, "$EXTMAX") + point(10, 100, 50, 0))
      + section("TABLES", table("LAYER", LAYER_0))
      + section("BLOCKS", block("CELL", 0, line((0, 0, 0), (2, 0, 0))))
      + section("ENTITIES",
                tag(0, "XLINE") + tag(8, "0") + point(10, 10, 10, 0) + point(11, 1, 0, 0)
                + tag(0, "RAY") + tag(8, "0") + point(10, 0, 0, 0) + point(11, 0, 2, 0)
                # MINSERT: 3 columns 10 apart, 2 rows 20 apart
                + tag(0, "INSERT") + tag(8, "0") + tag(2, "CELL") + point(10, 200, 0, 0)
                + tag(70, 3) + tag(71, 2) + tag(44, 10.0) + tag(45, 20.0)))

```
