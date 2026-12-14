# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2025 Dimitrios Pana <dimitriospana75@gmail.com>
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

"""Drop-cutter surface generation using OpenCamLib.

Wraps OCL's BatchDropCutter, PathDropCutter, and AdaptivePathDropCutter
algorithms.  Includes CL-point filtering via LineCLFilter and G-code
generation from drop-cutter results.
"""

import math
import Path
import time

__title__ = "Surface Drop-Cutter Generator"
__author__ = "sliptonic (Brad Collette)"
__url__ = "https://www.freecad.org"

if False:
    Path.Log.setLevel(Path.Log.Level.DEBUG, Path.Log.thisModule())
    Path.Log.trackModule(Path.Log.thisModule())
else:
    Path.Log.setLevel(Path.Log.Level.INFO, Path.Log.thisModule())


from Path.Base.Generator.surface_common import _get_ocl

# ---------------------------------------------------------------------------
# BatchDropCutter — grid-based surface scan
# ---------------------------------------------------------------------------


def batch_dropcutter(stl, cutter, polylines, min_z, threads=None):
    """Run OCL BatchDropCutter on a list of pre-discretized polylines.

    Uses KDTree acceleration and OpenMP parallelism (via ``setThreads()``).
    This is the preferred method for complex, dense patterns (Spiral, Offset, etc.) as
    it leverages OCL's internal KD-Tree for massive spatial acceleration.

    Args:
        stl: ``ocl.STLSurf`` mesh.
        cutter: OCL cutter object.
        polylines: A list of scan lines, where each line is a list of (x,y,z) tuples.
        min_z: Minimum Z depth.
        threads: Number of OpenMP threads (*None* = auto-detect).

    Returns:
        A list of (x, y, z) tuples with Z-heights set by the drop-cutter
    """
    ocl = _get_ocl()

    bdc = ocl.BatchDropCutter()
    bdc.setSTL(stl)
    bdc.setCutter(cutter)

    if threads is not None and threads > 0:
        bdc.setThreads(threads)

    # Flatten the list of lines into a single stream of points.
    total_points = 0
    for line in polylines:
        for pt in line:
            bdc.appendPoint(ocl.CLPoint(pt[0], pt[1], min_z))
            total_points += 1

    t0 = time.time()
    bdc.run()
    t1 = time.time()

    Path.Log.debug("batch_dropcutter: {} points in {:.3f}s".format(total_points, t1 - t0))

    # Extract results
    results = []
    for cl in bdc.getCLPoints():
        results.append((cl.x, cl.y, cl.z))

    return results


# ---------------------------------------------------------------------------
# PathDropCutter — path-based surface scan
# ---------------------------------------------------------------------------


def path_dropcutter(stl, cutter, polylines, min_z, sampling):
    """Run OCL PathDropCutter along a path (Line/Arc segments).

    Fixed-interval sampling.  Use for circular/arc scan paths where
    BatchDropCutter is not applicable.

    Args:
        stl: ``ocl.STLSurf`` mesh.
        cutter: OCL cutter object.
        ocl_path: ``ocl.Path`` (sequence of Line/Arc).
        min_z: Minimum Z depth.
        sampling: Sampling interval along the path (mm).

    Returns:
        List of ``(x, y, z)`` tuples.
    """
    ocl = _get_ocl()

    ocl_path = ocl.Path()
    for line in polylines:
        if len(line) < 2:
            continue
        for i in range(len(line) - 1):
            p1 = ocl.Point(line[i][0], line[i][1], min_z)
            p2 = ocl.Point(line[i + 1][0], line[i + 1][1], min_z)
            ocl_path.append(ocl.Line(p1, p2))

    pdc = ocl.PathDropCutter()
    pdc.setSTL(stl)
    pdc.setCutter(cutter)
    pdc.setZ(min_z)
    pdc.setSampling(sampling)
    pdc.setPath(ocl_path)

    t0 = time.time()
    pdc.run()
    t1 = time.time()

    Path.Log.debug("path_dropcutter: {:.3f}s".format(t1 - t0))

    return [(cl.x, cl.y, cl.z) for cl in pdc.getCLPoints()]


# ---------------------------------------------------------------------------
# AdaptivePathDropCutter — adaptive-sampling path scan
# ---------------------------------------------------------------------------


def adaptive_path_dropcutter(stl, cutter, polylines, min_z, sampling, min_sampling=None):
    """Run OCL AdaptivePathDropCutter along a path.

    Automatically refines sampling in areas of high curvature.
    Preferred over fixed-interval PathDropCutter for quality-critical
    finishing.

    Args:
        stl: ``ocl.STLSurf`` mesh.
        cutter: OCL cutter object.
        ocl_path: ``ocl.Path`` (sequence of Line/Arc).
        min_z: Minimum Z depth.
        sampling: Base sampling interval (mm).
        min_sampling: Minimum sampling interval for adaptive refinement.
                      If *None*, defaults to ``sampling / 10``.

    Returns:
        List of ``(x, y, z)`` tuples.
    """
    ocl = _get_ocl()

    ocl_path = ocl.Path()
    for line in polylines:
        if len(line) < 2:
            continue
        for i in range(len(line) - 1):
            p1 = ocl.Point(line[i][0], line[i][1], min_z)
            p2 = ocl.Point(line[i + 1][0], line[i + 1][1], min_z)
            ocl_path.append(ocl.Line(p1, p2))

    if min_sampling is None:
        min_sampling = sampling / 10.0

    apdc = ocl.AdaptivePathDropCutter()
    apdc.setSTL(stl)
    apdc.setCutter(cutter)
    apdc.setZ(min_z)
    apdc.setSampling(sampling)
    apdc.setMinSampling(min_sampling)
    apdc.setPath(ocl_path)

    t0 = time.time()
    apdc.run()
    t1 = time.time()

    Path.Log.debug("adaptive_path_dropcutter: {:.3f}s".format(t1 - t0))

    return [(cl.x, cl.y, cl.z) for cl in apdc.getCLPoints()]


# ---------------------------------------------------------------------------
# Refine Path: probe the steps that fall between two samples
# ---------------------------------------------------------------------------
#
# Where two neighbouring drop-cutter samples fall either side of a wall edge, the
# straight move between them cuts through the wall's corner, as deep as the wall.
# The same happens, less deeply, wherever the cutter height kinks between samples.
# refine_steps() finds those gaps and adds drop-cutter points inside them, until
# the straight moves follow the cutter height within a tolerance.


def _xy_distance(a, b):
    return math.hypot(b[0] - a[0], b[1] - a[1])


def _step_gaps(scan_lines, min_step):
    """(line, index) of every pair of neighbouring samples whose heights differ
    by more than min_step: the only places a step or a steep kink can hide."""
    return [
        (n, i)
        for n, line in enumerate(scan_lines)
        for i in range(len(line) - 1)
        if abs(line[i][2] - line[i + 1][2]) > min_step
    ]


class DropProber:
    """Drops the cutter at any points, building its search tree only once, on
    the first call. (A BatchDropCutter builds it again on every run, 0.4 s on a
    56,000-triangle mesh.)"""

    def __init__(self, stl, cutter, min_z):
        self.stl, self.cutter, self.min_z = stl, cutter, min_z
        self._pdc = None

    def drop(self, points):
        """Cutter heights at points [(x, y), ...]; returns [(x, y, z), ...]."""
        if not points:
            return []
        ocl = _get_ocl()
        if self._pdc is None:
            self._pdc = ocl.PathDropCutter()
            self._pdc.setSTL(self.stl)
            self._pdc.setCutter(self.cutter)
            self._pdc.setZ(self.min_z)
            # So far apart that each line of the path gives only its two ends.
            self._pdc.setSampling(1e9)
        corners = list(points) if len(points) > 1 else [points[0], points[0]]
        path = ocl.Path()
        for (x0, y0), (x1, y1) in zip(corners, corners[1:]):
            path.append(ocl.Line(ocl.Point(x0, y0, self.min_z), ocl.Point(x1, y1, self.min_z)))
        self._pdc.setPath(path)
        self._pdc.run()
        found = self._pdc.getCLPoints()
        ends = found[0::2] + found[-1:]  # the start of each line, then the last end
        return [(p.x, p.y, max(p.z, self.min_z)) for p in ends[: len(points)]]


def _probe_spans(prober, spans, count):
    """Drop the cutter at count - 1 evenly spaced points inside each span (a, b).
    Returns one list of points per span."""
    inside = []
    for a, b in spans:
        for k in range(1, count):
            t = k / count
            inside.append((a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t))
    points = prober.drop(inside)
    return [points[k * (count - 1) : (k + 1) * (count - 1)] for k in range(len(spans))]


def _off_chord(a, b, points, tolerance):
    """True when a probed point lies farther than tolerance from the straight
    move a -> b, so the move does not follow the cutter height there."""
    length = _xy_distance(a, b) or 1.0
    for p in points:
        on_chord = a[2] + (b[2] - a[2]) * _xy_distance(a, p) / length
        if abs(p[2] - on_chord) > tolerance:
            return True
    return not points


def _splice(chain, probed, tolerance):
    """Insert the probed points into the chain, for the gaps they do not lie
    straight across. probed maps a gap's start index to its points.

    Returns the new chain and, for each gap that got points, the range of its
    new sub-gaps (first, last)."""
    new, spliced = [], []
    for j, p in enumerate(chain):
        new.append(p)
        points = probed.get(j)
        if points is None or not _off_chord(p, chain[j + 1], points, tolerance):
            continue
        first = len(new) - 1
        new.extend(points)
        spliced.append((first, first + len(points) + 1))
    return new, spliced


def _kinked_gaps(chain, first, last, tolerance):
    """Sub-gaps in chain[first:last] that need another round: wider than the
    tolerance, and their slope changes against a neighbouring gap (a step or a
    kink) by more than 8 * tolerance in height, which is about one tolerance of
    chord error."""
    rise = [chain[q + 1][2] - chain[q][2] for q in range(len(chain) - 1)]
    kinked = []
    for q in range(first, last):
        if _xy_distance(chain[q], chain[q + 1]) <= tolerance:
            continue
        before = abs(rise[q] - rise[q - 1]) if q > 0 else 0.0
        after = abs(rise[q] - rise[q + 1]) if q + 1 < len(rise) else 0.0
        if max(before, after) > 8.0 * tolerance:
            kinked.append(q)
    return kinked


def _refine_round(prober, chains, active, count, tolerance):
    """Probe the active gaps of every chain once; returns the gaps for the next round."""
    order = [(c, j) for c in sorted(active) for j in active[c]]
    found = _probe_spans(prober, [(chains[c][j], chains[c][j + 1]) for c, j in order], count)
    probed = {}
    for (c, j), points in zip(order, found):
        probed.setdefault(c, {})[j] = points

    next_round = {}
    for c, by_start in probed.items():
        chains[c], spliced = _splice(chains[c], by_start, tolerance)
        again = [
            q for first, last in spliced for q in _kinked_gaps(chains[c], first, last, tolerance)
        ]
        if again:
            next_round[c] = again
    return next_round


def _insert_chains(scan_lines, gaps, chains):
    """Put each refined gap's inner points back into its scan line."""
    inserts = {}
    for (n, i), chain in zip(gaps, chains):
        inserts.setdefault(n, {})[i] = chain[1:-1]
    refined = []
    for n, line in enumerate(scan_lines):
        if n not in inserts:
            refined.append(line)
            continue
        new = []
        for i, p in enumerate(line):
            new.append(p)
            new.extend(inserts[n].get(i, ()))
        refined.append(new)
    return refined


def refine_steps(scan_lines, prober, tolerance=0.005, min_step=0.05):
    """Probe the gaps where the cutter height steps or kinks between two samples.

    Every gap with a height change above min_step gets one probe at its middle.
    A gap whose probe lies on its straight move is left alone. Otherwise the probe
    is kept, and each sub-gap where the slope changes is probed again (three
    points at a time) until it is narrower than the tolerance.

    Args:
        scan_lines: List of scan lines, each a list of (x, y, z) drop-cutter points.
        prober: DropProber on the mesh and cutter the points were dropped with.
        tolerance: Chord and width tolerance (mm).
        min_step: Smallest height change between two samples that is probed (mm).

    Returns:
        The scan lines with the probed points added.
    """
    gaps = _step_gaps(scan_lines, min_step)
    if not gaps:
        return scan_lines

    # One chain of points per gap, refined in rounds.
    chains = [[scan_lines[n][i], scan_lines[n][i + 1]] for n, i in gaps]
    active = {c: [0] for c in range(len(chains))}
    count = 2  # the first round is one probe at the middle of each gap
    while active:
        active = _refine_round(prober, chains, active, count, tolerance)
        count = 4

    return _insert_chains(scan_lines, gaps, chains)
