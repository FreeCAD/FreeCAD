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

# Where two neighbouring drop-cutter samples fall either side of a wall edge, the
# straight move between them cuts through the wall's corner, as deep as the wall.
# The same happens, less deeply, wherever the cutter height kinks between samples.
#
# refine_steps() finds those gaps and halves them with the drop cutter until
# the straight moves follow the cutter height within a tolerance:
#
#   1. Open every gap whose height changes (a step or a kink can only hide there).
#   2. Each round (_refine_round) drops the cutter at the middle of every open
#      gap. A middle that lies off the straight move is kept, and each half is
#      a gap of its own for the next round.
#   3. Put the probed points back into the scan lines (_insert_chains).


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

        # Build the drop cutter, and with it the search tree, on the first call.
        if self._pdc is None:
            self._pdc = ocl.PathDropCutter()
            self._pdc.setSTL(self.stl)
            self._pdc.setCutter(self.cutter)
            self._pdc.setZ(self.min_z)
            # A sampling distance this long makes each line give only its two ends.
            self._pdc.setSampling(1e9)

        # Drop along a polyline through the points (a single point is a line of
        # length zero).
        corners = list(points) if len(points) > 1 else [points[0], points[0]]
        path = ocl.Path()
        for (x0, y0), (x1, y1) in zip(corners, corners[1:]):
            path.append(ocl.Line(ocl.Point(x0, y0, self.min_z), ocl.Point(x1, y1, self.min_z)))
        self._pdc.setPath(path)
        self._pdc.run()

        # Each line gives its start and its end: take every start, then the last end.
        found = self._pdc.getCLPoints()
        ends = found[0::2] + found[-1:]

        return [(p.x, p.y, max(p.z, self.min_z)) for p in ends[: len(points)]]


def _refine_round(prober, chains, open_gaps, tolerance, min_step):
    """Probe the middle of every open gap once.

    open_gaps lists (chain index, start index) of the gaps to probe. Returns the
    gaps for the next round."""
    # Drop the cutter at the middle of every open gap at once.
    middles = []
    # The middle of each open gap, in XY.
    for chain_index, index in open_gaps:
        start, end = chains[chain_index][index], chains[chain_index][index + 1]
        middles.append(((start[0] + end[0]) / 2.0, (start[1] + end[1]) / 2.0))

    probed = {}
    # Hand each chain the probed middles of its gaps, by the gap's start index.
    for (chain_index, index), middle in zip(open_gaps, prober.drop(middles)):
        probed.setdefault(chain_index, {})[index] = middle

    next_round = []
    # Rebuild every chain that was probed this round.
    for chain_index, middles_by_start in probed.items():
        chain, new = chains[chain_index], []
        # Copy each point, followed by its gap's middle if the middle is kept.
        for index, start in enumerate(chain):
            new.append(start)
            middle = middles_by_start.get(index)
            if middle is None:
                continue  # this gap was not probed in this round

            # The straight move start -> end passes the middle at their average
            # height. Close to it, the move already follows the cutter height.
            end = chain[index + 1]
            if abs(middle[2] - (start[2] + end[2]) / 2.0) <= tolerance:
                continue

            # Keep the middle. Each half is a gap of its own: it stays open while
            # its height still changes and it is wider than the tolerance.
            new.append(middle)
            # The two halves: start -> middle, then middle -> end.
            for a, b, a_index in ((start, middle, len(new) - 2), (middle, end, len(new) - 1)):
                width = math.hypot(b[0] - a[0], b[1] - a[1])
                if abs(b[2] - a[2]) > min_step and width > tolerance:
                    next_round.append((chain_index, a_index))
        chains[chain_index] = new

    return next_round


def _insert_chains(scan_lines, gaps, chains):
    """Put each refined gap's inner points back into its scan line.

    gaps[k] is (line index, sample index) of a gap's first sample, and
    chains[k] is that gap refined: its two samples with the probed points
    between them.
    """
    inserts = {}

    # Collect, per scan line, the points to add after each sample: the chain
    # without its two ends, which are samples already in the line.
    for (line_index, sample_index), chain in zip(gaps, chains):
        inserts.setdefault(line_index, {})[sample_index] = chain[1:-1]

    refined = []
    # Rebuild the scan lines in their original order.
    for line_index, line in enumerate(scan_lines):
        # A line with no refined gaps is kept as it is.
        if line_index not in inserts:
            refined.append(line)
            continue

        new = []
        # Copy each sample, followed by the points probed in the gap after it.
        for sample_index, point in enumerate(line):
            new.append(point)
            new.extend(inserts[line_index].get(sample_index, ()))
        refined.append(new)

    return refined


def refine_steps(scan_lines, prober, tolerance=0.005, min_step=0.05):
    """Probe the gaps where the cutter height steps or kinks between two samples.

    Every gap with a height change above min_step gets a probe at its middle.
    A gap whose probe lies on its straight move is left alone. Otherwise the probe
    is kept and both halves are treated the same way, until they are narrower
    than the tolerance or their height no longer changes.

    Args:
        scan_lines: List of scan lines, each a list of (x, y, z) drop-cutter points.
        prober: DropProber on the mesh and cutter the points were dropped with.
        tolerance: Chord and width tolerance (mm).
        min_step: Smallest height change between two samples that is probed (mm).

    Returns:
        The scan lines with the probed points added.
    """
    gaps = []  # (line index, sample index) of each gap's first sample
    chains = []  # each gap's points: its two samples, with the probes added between them

    # Only a gap whose height changes can hide a step or a steep kink.
    for line_index, line in enumerate(scan_lines):
        for sample_index, (start, end) in enumerate(zip(line, line[1:])):
            if abs(end[2] - start[2]) > min_step:
                gaps.append((line_index, sample_index))
                chains.append([start, end])

    if not gaps:
        return scan_lines

    # Halve the open gaps round by round until none is left open.
    open_gaps = [(chain_index, 0) for chain_index in range(len(chains))]
    while open_gaps:
        open_gaps = _refine_round(prober, chains, open_gaps, tolerance, min_step)

    return _insert_chains(scan_lines, gaps, chains)
