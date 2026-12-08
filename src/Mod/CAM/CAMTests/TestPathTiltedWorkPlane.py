# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileCopyrightText: 2026 sliptonic <shopinthewoods@gmail.com>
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

"""The post's tilted-work-plane output.

An operation on a work plane stores its path plane-relative. The machine's
rotation strategy decides what the post makes of it: DWO commands the
rotaries and rotates the path into the frame the machine reaches; TWP
declares the plane in the post's plane command and leaves the path alone.
These tests pin the emitted lines for each dialect, the sequencing between
operations, tool changes and the return to the table-parallel pose, the
pre- and post-rotary blocks around every rotary move, the refusals, and the
sanity warning for a machine whose block is empty.
"""

import random
import unittest

import FreeCAD
import Path
import Path.Main.Job as PathJob
import Path.Main.Workplane as PathWorkplane
import Path.Op.Custom as PathCustom
import Path.Base.Generator.rotation as rotation
import CAMTests.PathTestUtils as PathTestUtils
import PathScripts.PathUtils as PathUtils
from Path.Post import TiltedWorkPlane
from Path.Post.TiltedWorkPlane import PlaneCommand
from Path.Post.CAMErrors import CAMValueError
from Path.Post.PostList import Postable
from Machine.models.machine import Machine, RotaryAxis, AxisRole, RotationStrategy

from FreeCAD import Rotation, Vector

X = Vector(1, 0, 0)
Y = Vector(0, 1, 0)
Z = Vector(0, 0, 1)


class TestPlaneAngles(unittest.TestCase):
    """The angle conventions, checked against rotations composed by hand."""

    def test_eulerZXZ_readsBackAComposedIntrinsicRotation(self):
        # G68.2: about Z by I, then the new X by J, then the newest Z by K
        r = Rotation(Z, 30).multiply(Rotation(X, 45)).multiply(Rotation(Z, 10))
        i, j, k = TiltedWorkPlane.euler_zxz(r)
        self.assertAlmostEqual(i, 30, places=6)
        self.assertAlmostEqual(j, 45, places=6)
        self.assertAlmostEqual(k, 10, places=6)

    def test_spatialABC_readsBackAComposedFixedAxisRotation(self):
        # PLANE SPATIAL: about fixed X by A, then fixed Y by B, then fixed Z by C
        r = Rotation(Z, 30).multiply(Rotation(Y, 20)).multiply(Rotation(X, 45))
        a, b, c = TiltedWorkPlane.spatial_abc(r)
        self.assertAlmostEqual(a, 45, places=6)
        self.assertAlmostEqual(b, 20, places=6)
        self.assertAlmostEqual(c, 30, places=6)

    def test_aTiltAboutXIsTheMiddleAngleAlone(self):
        self.assertEqual(TiltedWorkPlane.euler_zxz(Rotation(X, 45)), (0.0, 45.0, 0.0))
        self.assertEqual(TiltedWorkPlane.spatial_abc(Rotation(X, 45)), (45.0, 0.0, 0.0))

    def test_tableParallelPlaneIsAllZeros(self):
        self.assertEqual(TiltedWorkPlane.euler_zxz(Rotation()), (0.0, 0.0, 0.0))
        self.assertEqual(TiltedWorkPlane.spatial_abc(Rotation()), (0.0, 0.0, 0.0))

    def test_inPlaneRotationOnlyIsASingleZAngle(self):
        # The singular case: a plane parallel to the table with a turned X.
        # Only the sum of the first and last angle is defined.
        i, j, k = TiltedWorkPlane.euler_zxz(Rotation(Z, 90))
        self.assertAlmostEqual(j, 0, places=6)
        self.assertAlmostEqual((i + k) % 360, 90, places=6)

    def test_everyDecompositionRebuildsItsRotation(self):
        rng = random.Random(7)
        for _ in range(200):
            axis = Vector(rng.uniform(-1, 1), rng.uniform(-1, 1), rng.uniform(-1, 1))
            if axis.Length < 1e-6:
                continue
            r = Rotation(axis, rng.uniform(-180, 180))
            zxz = Rotation()
            zxz.setEulerAngles("IZXZ", *TiltedWorkPlane.euler_zxz(r))
            self.assertTrue(zxz.isSame(r, 1e-9), "ZXZ rebuild differs for %s" % r)
            a, b, c = TiltedWorkPlane.spatial_abc(r)
            zyx = Rotation()
            zyx.setEulerAngles("IZYX", c, b, a)
            self.assertTrue(zyx.isSame(r, 1e-9), "spatial rebuild differs for %s" % r)


def _machineCA(strategy):
    m = Machine(name="Test CA Machine")
    m.rotary_axes["C"] = RotaryAxis(
        name="C",
        rotation_vector=Vector(0, 0, 1),
        role=AxisRole.TABLE_ROTARY,
        parent="A",
        sequence=0,
    )
    m.rotary_axes["A"] = RotaryAxis(
        name="A",
        rotation_vector=Vector(1, 0, 0),
        min_limit=-120,
        max_limit=120,
        role=AxisRole.TABLE_ROTARY,
        parent=None,
        sequence=1,
    )
    m.kinematics.rotation_strategy = strategy
    return m


def _tiltedAboutX(degrees=45):
    """The tool axis of a plane tilted about X: Rotation(X, degrees) applied to Z."""
    return Rotation(X, degrees).multVec(Z)


PATH = [
    Path.Command("G0", {"X": 0, "Y": 0, "Z": 5}),
    Path.Command("G1", {"X": 10, "Y": 0, "Z": -2}),
    Path.Command("G2", {"X": 20, "Y": 10, "Z": -2, "I": 10, "J": 0}),
]

DECLARE = "G68.2 X30.000 Y10.000 Z5.000 I0.000 J45.000 K0.000"
CLEAR = "G53 G0 Z0\nG53 G0 X-300 Y0"


def _gcode(path):
    return [c.toGCode() for c in path.Commands]


def _xyz(command):
    return tuple(round(command.Parameters[k], 3) for k in "XYZ")


def _mm(user_string):
    """A sanity report value, in mm whatever unit schema the report used."""
    quantity = FreeCAD.Units.Quantity(user_string)
    if quantity.Unit.Type == "":
        return quantity.Value  # a bare zero carries no unit
    return quantity.getValueAs("mm").Value


class _PlaneFixture(PathTestUtils.PathTestBase):
    """A job on a box, a C/A machine, and helpers to make planes and operations."""

    def setUp(self):
        self.doc = FreeCAD.newDocument("TestPathTiltedWorkPlane")
        self.box = self.doc.addObject("Part::Box", "Box")
        self.box.Length, self.box.Width, self.box.Height = 100, 100, 50
        self.doc.recompute()
        self.job = PathJob.Create("Job", [self.box], None)
        self.doc.recompute()
        self.machine = _machineCA(RotationStrategy.TWP)
        self.job.Proxy.getMachine = lambda: self.machine
        self.job.PostProcessorArgs = "--no-show-editor"

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)

    # helpers

    def _processor(self, machine=None, plane_command=None, pre=None, post=None, **values):
        from Path.Post.Processor import PostProcessor

        processor = PostProcessor(None, tooltip=None, tooltipargs=None, units=None)
        processor._machine = self.machine if machine is None else machine
        if processor._machine is not None:
            processor._merge_machine_config()
        if plane_command is not None:
            processor.PLANE_COMMAND = plane_command
        if pre is not None:
            processor.values["PRE_ROTARY_MOVE"] = pre
        if post is not None:
            processor.values["POST_ROTARY_MOVE"] = post
        processor.values.update(values)
        return processor

    def _plane(self, axis=None, origin=Vector(30, 10, 5), x=None):
        axis = _tiltedAboutX() if axis is None else axis
        plane = PathWorkplane.createWorkplaneFromToolAxis(self.job, axis, origin=origin)
        if x is not None:
            placement = plane.Placement
            normal = placement.Rotation.multVec(Z)
            placement.Rotation = Rotation(x, normal.cross(x), normal)
            plane.Placement = placement
        return plane

    def _op(self, label, plane=None):
        """A Custom op on the plane, with a fixed plane-relative path."""
        op = PathCustom.Create(label, parentJob=self.job)
        op.Workplane = plane
        self.doc.recompute()
        # Custom rebuilds its path from Gcode on execute; assign after.
        op.Path = Path.Path(list(PATH))
        return op

    @staticmethod
    def _item(op):
        return Postable(
            item_type="operation", label=op.Label, path=Path.Path(op.Path.Commands), source=op
        )

    @staticmethod
    def _tool_change():
        return Postable(
            item_type="tool_controller",
            label="TC",
            path=Path.Path([Path.Command("M6", {"T": 1})]),
            source=None,
            data={"tool_number": 1},
        )

    def _expand(self, items, processor=None):
        processor = processor or self._processor()
        return processor._expand_workplane_frames([("Job", items)])[0][1]

    @staticmethod
    def _shape(items):
        """A readable trace: the text of str items, the type of the rest."""
        out = []
        for item in items:
            if item.item_type == "str":
                out.append(item.data["str"])
            elif item.item_type == "rotation":
                out.append("rotation:" + item.path.Commands[0].toGCode())
            else:
                out.append(item.item_type)
        return out


class TestTiltedWorkPlanePost(_PlaneFixture):
    # the dialects

    def test_fanucDeclaresThePlaneAndLeavesThePathInPlaneCoordinates(self):
        op = self._op("Tilted", self._plane())
        items = self._expand([self._item(op)])
        self.assertEqual(self._shape(items), [DECLARE, "G53.1", "operation", "G69"])
        self.assertEqual(_gcode(items[2].path), _gcode(op.Path), "path emitted as stored")

    def test_haasDialect(self):
        op = self._op("Tilted", self._plane())
        items = self._expand([self._item(op)], self._processor(plane_command=PlaneCommand.G268))
        self.assertEqual(
            self._shape(items),
            [
                "G268 X30.000 Y10.000 Z5.000 I45.000 J0.000 K0.000 Q123",
                "G253",
                "operation",
                "G269",
            ],
        )

    def test_heidenhainDialect(self):
        op = self._op("Tilted", self._plane())
        items = self._expand(
            [self._item(op)], self._processor(plane_command=PlaneCommand.PLANE_SPATIAL)
        )
        self.assertEqual(
            self._shape(items),
            [
                "PLANE SPATIAL SPA45.000 SPB0.000 SPC0.000 TURN FMAX",
                "operation",
                "PLANE RESET STAY",
            ],
        )

    def test_theOriginFollowsTheOutputUnits(self):
        from Machine.models.machine import OutputUnits

        self.machine.output.units = OutputUnits.IMPERIAL
        op = self._op("Tilted", self._plane(origin=Vector(25.4, 50.8, 0)))
        processor = self._processor(AXIS_PRECISION=4)
        shape = self._shape(self._expand([self._item(op)], processor))
        self.assertEqual(shape[0], "G68.2 X1.0000 Y2.0000 Z0.0000 I0.0000 J45.0000 K0.0000")

    def test_thePostPropertiesReplaceAnyLine(self):
        op = self._op("Tilted", self._plane())
        processor = self._processor(
            TWP_DECLARE="G68.2 P0 X{x} Y{y} Z{z} I{a1} J{a2} K{a3}",
            TWP_ALIGN="",  # empty: the dialect's own line
            TWP_CANCEL="G69 (plane off)",
        )
        self.assertEqual(
            self._shape(self._expand([self._item(op)], processor)),
            [
                "G68.2 P0 X30.000 Y10.000 Z5.000 I0.000 J45.000 K0.000",
                "G53.1",
                "operation",
                "G69 (plane off)",
            ],
        )

    def test_theProgramPositionsTheRotariesWhenTheControlDoesNot(self):
        op = self._op("Tilted", self._plane())
        items = self._expand(
            [self._item(op)], self._processor(TWP_CONTROL_POSITIONS_ROTARIES=False)
        )
        shape = self._shape(items)
        self.assertTrue(shape[0].startswith("rotation:G0"), shape)
        self.assertEqual(shape[1:], [DECLARE, "operation", "G69"])
        positions = dict(rotation.solve_orientation(self.machine, _tiltedAboutX()).angles)
        moved = {k: v for c in items[0].path.Commands for k, v in c.Parameters.items()}
        for axis, angle in positions.items():
            self.assertAlmostEqual(moved[axis], angle, places=6)

    # the rotary sequence

    def _rotary_moves(self, *ops):
        items = self._expand([op if isinstance(op, Postable) else self._item(op) for op in ops])
        return [
            [sorted(c.Parameters) for c in item.path.Commands]
            for item in items
            if item.item_type == "rotation"
        ]

    def test_theRotariesMoveOneSequenceNumberAtATime(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        moves = self._rotary_moves(self._op("Tilted", self._plane()))
        self.assertEqual(moves, [[["C"], ["A"]]], "C is sequence 0, A is 1")

    def test_rotariesThatShareASequenceNumberMoveTogether(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        self.machine.rotary_axes["C"].sequence = 1
        moves = self._rotary_moves(self._op("Tilted", self._plane()))
        self.assertEqual(moves, [[["A", "C"]]])

    def test_aRotaryAlreadyInPlaceIsLeftOut(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        moves = self._rotary_moves(self._op("Tilted", self._plane()), self._op("Plain", None))
        self.assertEqual(moves[1], [["A"]], "C stays at 0 on the way home")

    def test_aRotaryWithoutASequenceNumberMovesFirst(self):
        raw = self.machine.to_dict()
        raw["machine"]["axes"]["A"]["sequence"] = None
        self.machine = Machine.from_dict(raw)
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        moves = self._rotary_moves(self._op("Tilted", self._plane()))
        self.assertEqual(moves, [[["A", "C"]]], "read as sequence 0, C's")

    def test_aFixtureChangeAloneMovesNoRotary(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        other = self._plane()
        other.Fixture = "G55"
        moves = self._rotary_moves(self._op("A", self._plane()), self._op("B", other))
        self.assertEqual(moves, [[["C"], ["A"]]], "already in place under G55")

    def test_aToolChangeCommandsEveryRotaryAgain(self):
        """Where the rotaries are is not assumed after a tool change."""
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        plane = self._plane()
        moves = self._rotary_moves(self._op("A", plane), self._tool_change(), self._op("B", plane))
        self.assertEqual(moves, [[["C"], ["A"]], [["C"], ["A"]]])

    # the rotary blocks

    def test_theBlocksWrapTheWholePoseChange(self):
        op = self._op("Tilted", self._plane())
        shape = self._shape(self._expand([self._item(op)], self._processor(pre=CLEAR, post="M11")))
        self.assertEqual(shape, [CLEAR, DECLARE, "G53.1", "M11", "operation", "G69"])

    def test_theBlocksWrapAProgramCommandedRotaryMoveOnce(self):
        """_expand_rotary_move wraps rotary words it finds; the move emitted
        here is already wrapped and must not be wrapped again."""
        op = self._op("Tilted", self._plane())
        processor = self._processor(pre=CLEAR, post="M11", TWP_CONTROL_POSITIONS_ROTARIES=False)
        postables = processor._expand_workplane_frames([("Job", [self._item(op)])])
        processor._expand_rotary_move(postables)
        shape = self._shape(postables[0][1])
        self.assertEqual(shape.count(CLEAR), 1, shape)
        self.assertEqual(shape.count("M11"), 1, shape)
        self.assertEqual(shape[0], CLEAR)
        self.assertTrue(shape[1].startswith("rotation:G0"), shape)
        self.assertEqual(shape[2:], [DECLARE, "M11", "operation", "G69"])

    def test_rotaryWordsInsideAPathAreStillWrapped(self):
        """A wrapped fourth-axis path carries A on its own moves; those keep
        the blocks _expand_rotary_move always gave them."""
        op = PathCustom.Create("Wrapped", parentJob=self.job)
        self.doc.recompute()
        op.Path = Path.Path(
            [
                Path.Command("G0", {"X": 0, "Y": 0, "Z": 5}),
                Path.Command("G1", {"X": 10, "A": 90}),
                Path.Command("G1", {"X": 20, "A": 180}),
            ]
        )
        processor = self._processor(machine=Machine(name="3 axis"), pre="M10", post="M11")
        postables = processor._expand_workplane_frames([("Job", [self._item(op)])])
        processor._expand_rotary_move(postables)
        kinds = [i.item_type for i in postables[0][1]]
        texts = [i.data.get("str") for i in postables[0][1] if i.item_type == "str"]
        self.assertEqual(texts, ["M10", "M11"])
        self.assertEqual(kinds, ["command", "str", "command", "str"])

    # sequencing

    def test_operationsOnTheSamePlaneShareOneDeclaration(self):
        plane = self._plane()
        a, b = self._op("A", plane), self._op("B", plane)
        self.assertEqual(
            self._shape(self._expand([self._item(a), self._item(b)])),
            [DECLARE, "G53.1", "operation", "operation", "G69"],
        )

    def test_aToolChangeCancelsThePlaneAndItIsDeclaredAgainAfter(self):
        plane = self._plane()
        a, b = self._op("A", plane), self._op("B", plane)
        shape = self._shape(
            self._expand(
                [self._item(a), self._tool_change(), self._item(b)], self._processor(pre=CLEAR)
            )
        )
        self.assertEqual(
            shape,
            [
                CLEAR,
                DECLARE,
                "G53.1",
                "operation",
                "G69",
                "tool_controller",
                CLEAR,
                DECLARE,
                "G53.1",
                "operation",
                "G69",
            ],
        )

    def test_returningToTheTableCancelsThePlaneAndCommandsTheRotariesHome(self):
        tilted = self._op("Tilted", self._plane())
        plain = self._op("Plain", None)
        items = self._expand([self._item(tilted), self._item(plain)], self._processor(pre=CLEAR))
        shape = self._shape(items)
        self.assertEqual(shape[:5], [CLEAR, DECLARE, "G53.1", "operation", CLEAR])
        self.assertEqual(shape[5], "G69")
        self.assertTrue(shape[6].startswith("rotation:G0"), shape)
        self.assertEqual(shape[7:], ["operation"])
        for angle in items[6].path.Commands[0].Parameters.values():
            self.assertAlmostEqual(angle, 0.0, places=6)

    def test_aTurnedXOnTheSameTiltRedeclaresWithoutMovingTheRotaries(self):
        axis = _tiltedAboutX()
        first = self._plane(axis)
        turned = self._plane(axis, x=Vector(-1, 0, 0))
        a, b = self._op("A", first), self._op("B", turned)
        shape = self._shape(
            self._expand([self._item(a), self._item(b)], self._processor(pre=CLEAR))
        )
        self.assertEqual(shape[:4], [CLEAR, DECLARE, "G53.1", "operation"])
        self.assertEqual(shape[4], "G69", "the first plane is cancelled")
        self.assertTrue(shape[5].startswith("G68.2"), "the turned plane is declared")
        self.assertEqual(shape[6:], ["G53.1", "operation", "G69"])
        self.assertNotIn(CLEAR, shape[4:], "no rotary move, so no block")

    # the plane's fixture

    @staticmethod
    def _job_fixture(word="G54"):
        return Postable(
            item_type="fixture", label="Fixture", path=Path.Path([Path.Command(word)]), source=None
        )

    def _fixture_words(self, items):
        return [i.path.Commands[0].Name for i in items if i.item_type == "fixture"]

    def test_aPlaneFixtureIsSelectedBeforeThePlaneIsDeclared(self):
        plane = self._plane()
        plane.Fixture = "G55"
        op = self._op("Tilted", plane)
        items = self._expand([self._job_fixture(), self._item(op)], self._processor(pre=CLEAR))
        self.assertEqual(
            self._shape(items), ["fixture", CLEAR, "fixture", DECLARE, "G53.1", "operation", "G69"]
        )
        self.assertEqual(self._fixture_words(items), ["G54", "G55"])
        self.assertTrue(items[2].data.get("work_plane_fixture"))

    def test_aPlaneFixtureUnderDwoPrecedesTheRotaryMove(self):
        self.machine = _machineCA(RotationStrategy.DWO)
        plane = self._plane()
        plane.Fixture = "G55"
        op = self._op("Tilted", plane)
        items = self._expand([self._item(op)], self._processor(pre=CLEAR, post="M11"))
        shape = self._shape(items)
        self.assertEqual(shape[:2], [CLEAR, "fixture"])
        self.assertTrue(shape[2].startswith("rotation:G0"), shape)
        self.assertEqual(shape[3:], ["M11", "operation"])

    def test_theJobFixtureIsSelectedAgainAfterAPlaneWithItsOwn(self):
        plane = self._plane()
        plane.Fixture = "G55"
        tilted = self._op("Tilted", plane)
        plain = self._op("Plain", None)
        items = self._expand(
            [self._job_fixture(), self._item(tilted), self._item(plain)], self._processor(pre=CLEAR)
        )
        shape = self._shape(items)
        self.assertEqual(
            shape[:7], ["fixture", CLEAR, "fixture", DECLARE, "G53.1", "operation", CLEAR]
        )
        self.assertEqual(shape[7:9], ["G69", "fixture"], "cancel the plane, then the Job's fixture")
        self.assertTrue(shape[9].startswith("rotation:G0"), shape)
        self.assertEqual(shape[10:], ["operation"])
        self.assertEqual(self._fixture_words(items), ["G54", "G55", "G54"])

    def test_operationsOnOnePlaneSelectItsFixtureOnce(self):
        plane = self._plane()
        plane.Fixture = "G55"
        a, b = self._op("A", plane), self._op("B", plane)
        items = self._expand([self._job_fixture(), self._item(a), self._item(b)])
        self.assertEqual(self._fixture_words(items), ["G54", "G55"])

    def test_aFixtureChangeAloneRedeclaresThePlaneWithoutMovingTheRotaries(self):
        axis = _tiltedAboutX()
        first, second = self._plane(axis), self._plane(axis)
        second.Fixture = "G56"
        a, b = self._op("A", first), self._op("B", second)
        shape = self._shape(
            self._expand([self._item(a), self._item(b)], self._processor(pre=CLEAR))
        )
        self.assertEqual(shape[:4], [CLEAR, DECLARE, "G53.1", "operation"])
        self.assertEqual(shape[4:6], ["G69", "fixture"], "cancel before the fixture changes")
        self.assertEqual(shape[6:], [DECLARE, "G53.1", "operation", "G69"])
        self.assertEqual(shape.count(CLEAR), 1, "no rotary move, so no second block")

    def test_aDatumPlaneFixtureWorksWithoutARotaryMachine(self):
        plane = self._plane(Z, origin=Vector(30, 10, 5))
        plane.Fixture = "G55"
        datum = self._op("Datum", plane)
        plain = self._op("Plain", None)
        datum.Path = Path.Path(list(PATH))  # the second op's recompute rebuilt the first
        items = self._expand(
            [self._job_fixture(), self._item(datum), self._item(plain)],
            self._processor(machine=Machine(name="3 axis")),
        )
        self.assertEqual(
            self._shape(items), ["fixture", "fixture", "operation", "fixture", "operation"]
        )
        self.assertEqual(self._fixture_words(items), ["G54", "G55", "G54"])
        self.assertEqual(_xyz(items[2].path.Commands[1]), (40, 10, 3), "still placed")

    def test_aMalformedPlaneFixtureIsRefused(self):
        plane = self._plane()
        plane.Fixture = "vise 2"
        op = self._op("Tilted", plane)
        with self.assertRaises(CAMValueError) as raised:
            self._expand([self._item(op)])
        self.assertIn(plane.Label, str(raised.exception))
        self.assertIn("vise 2", str(raised.exception))

    def test_aRealPostSelectsThePlaneFixture(self):
        from Path.Post.Processor import PostProcessorFactory

        self.machine.output.comments.enabled = False
        self.machine.output.output_header = False
        self.machine.postprocessor_properties = {"pre_rotary_move": "G53 G0 Z0"}
        plane = self._plane()
        plane.Fixture = "G55"
        self._op("Tilted", plane)
        post = PostProcessorFactory.get_post_processor(self.job, "generic")
        post.reinitialize()
        post._machine = self.machine
        gcode = "\n".join(g for _, g in post.export2())
        lines = [line.strip() for line in gcode.splitlines()]
        self.assertIn("G55", lines)
        self.assertLess(lines.index("G54"), lines.index("G55"), "the Job's fixture comes first")
        self.assertLess(
            lines.index("G55"), lines.index(DECLARE), "then the plane's, then the plane"
        )

    # the other strategies

    def test_dwoCommandsTheRotariesAndRotatesThePath(self):
        self.machine = _machineCA(RotationStrategy.DWO)
        op = self._op("Tilted", self._plane())
        items = self._expand([self._item(op)], self._processor(pre=CLEAR, post="M11"))
        shape = self._shape(items)
        self.assertEqual(shape[0], CLEAR)
        self.assertTrue(shape[1].startswith("rotation:G0"), shape)
        self.assertEqual(shape[2:], ["M11", "operation"])
        positions = dict(rotation.solve_orientation(self.machine, _tiltedAboutX()).angles)
        chain = rotation.build_kinematic_chain(self.machine)
        R = rotation.compute_rotation_matrix(chain, positions)
        world = PathUtils.getPathWithPlacement(op)
        expected = PathUtils.applyPlacementToPath(FreeCAD.Placement(Vector(), R), world)
        self.assertEqual(_gcode(items[3].path), _gcode(expected))

    def test_aMachineWithNoStrategyRefusesATiltedOperation(self):
        self.machine = _machineCA(RotationStrategy.NONE)
        op = self._op("Tilted", self._plane())
        with self.assertRaises(CAMValueError) as raised:
            self._expand([self._item(op)])
        self.assertIn("Rotation strategy", str(raised.exception))

    def test_aMachineWithNoStrategyStillPostsAPlainOperation(self):
        self.machine = _machineCA(RotationStrategy.NONE)
        op = self._op("Plain", None)
        shape = self._shape(self._expand([self._item(op)]))
        self.assertTrue(shape[0].startswith("rotation:G0"), shape)
        self.assertEqual(shape[1:], ["operation"])

    def test_anUnreachablePlaneIsRefusedNamingThePlaneAndTheLimits(self):
        """The underside needs A at 180 on a +-120 trunnion. The operation
        generated all the same; the refusal is the post's, with the reason."""
        plane = self._plane(Vector(0, 0, -1))
        op = self._op("Under", plane)
        self.assertTrue(op.Path.Commands, "the operation still has its path")
        with self.assertRaises(CAMValueError) as raised:
            self._expand([self._item(op)])
        message = str(raised.exception)
        self.assertIn(plane.Label, message)
        self.assertIn(self.machine.name, message)
        self.assertIn("A -120 to 120", message)

    def test_sanityIgnoresADisabledOperation(self):
        self._op("A", self._plane(_tiltedAboutX(45)))
        b = self._op("B", self._plane(_tiltedAboutX(-45)))
        b.Active = False
        self.assertEqual(self._sanity_post("").get_sanity_checks(self.job), [])

    def test_sanitySkipsAnUnreachablePlane(self):
        self._op("Under", self._plane(Vector(0, 0, -1)))
        self._op("Plain", None)
        self.assertEqual(self._sanity_post("").get_sanity_checks(self.job), [])

    def test_aPostThatDoesNotListPostTransformRefusesIt(self):
        self.machine = _machineCA(RotationStrategy.POST_TRANSFORM)
        op = self._op("Tilted", self._plane())
        with self.assertRaises(CAMValueError):
            self._expand([self._item(op)])

    def test_aPostThatCannotEmitTheStrategyRefuses(self):
        op = self._op("Tilted", self._plane())
        processor = self._processor()
        processor.ROTATION_STRATEGIES = ("dwo",)
        with self.assertRaises(CAMValueError) as raised:
            self._expand([self._item(op)], processor)
        self.assertIn("TWP", str(raised.exception))

    # planes parallel to the table need no rotary axes

    def test_withoutARotaryMachineADatumPlaneIsPlacedIntoTheWorld(self):
        op = self._op("Datum", self._plane(Z, origin=Vector(30, 10, 5)))
        items = self._expand([self._item(op)], self._processor(machine=Machine(name="3 axis")))
        self.assertEqual(self._shape(items), ["operation"])
        self.assertEqual(_gcode(items[0].path), _gcode(PathUtils.getPathWithPlacement(op)))
        self.assertEqual(_xyz(items[0].path.Commands[1]), (40, 10, 3))

    def test_withoutARotaryMachineATurnedXIsPlacedIntoTheWorld(self):
        op = self._op("Turned", self._plane(Z, origin=Vector(0, 0, 0), x=Vector(0, 1, 0)))
        items = self._expand([self._item(op)], self._processor(machine=Machine(name="3 axis")))
        self.assertEqual(self._shape(items), ["operation"])
        self.assertEqual(_xyz(items[0].path.Commands[1]), (0, 10, -2))

    def test_withoutARotaryMachineATiltedPlaneIsRefused(self):
        op = self._op("Tilted", self._plane())
        three_axis = self._processor(machine=Machine(name="3 axis"))
        no_machine = self._processor(machine=Machine(name="3 axis"))
        no_machine._machine = None
        for processor in (three_axis, no_machine):
            with self.assertRaises(CAMValueError) as raised:
                self._expand([self._item(op)], processor)
            self.assertIn("rotary axes", str(raised.exception))

    def test_twpDoesNotDeclareADatumPlane(self):
        """A shift and a turn about Z need no plane command: the path goes
        out in world coordinates, and nothing is cancelled after it."""
        datum = self._op("Datum", self._plane(Z, origin=Vector(30, 10, 5)))
        turned = self._op("Turned", self._plane(Z, origin=Vector(0, 0, 0), x=Vector(0, 1, 0)))
        datum.Path = Path.Path(list(PATH))
        items = self._expand([self._item(datum), self._item(turned)])
        shape = self._shape(items)
        self.assertTrue(shape[0].startswith("rotation:G0"), shape)
        self.assertEqual(shape[1:], ["operation", "operation"], shape)
        self.assertEqual(_xyz(items[1].path.Commands[1]), (40, 10, 3))
        self.assertEqual(_xyz(items[2].path.Commands[1]), (0, 10, -2))

    def test_aMachineWithNoStrategyStillPostsADatumPlane(self):
        self.machine = _machineCA(RotationStrategy.NONE)
        op = self._op("Datum", self._plane(Z, origin=Vector(30, 10, 5)))
        items = self._expand([self._item(op)])
        shape = self._shape(items)
        self.assertTrue(shape[0].startswith("rotation:G0"), shape)
        self.assertEqual(_xyz(items[1].path.Commands[1]), (40, 10, 3))

    def test_sanityReportsDepthsInJobCoordinates(self):
        from Path.Main.Sanity.Sanity import CAMSanity
        from Path.Main.Sanity import ImageBuilder
        import tempfile

        # Below zero on purpose: a Path's bounding box includes its implicit
        # start at the origin, so a datum above zero never lowers the minimum.
        op = self._op("Datum", self._plane(Z, origin=Vector(30, 10, -5)))
        schema = FreeCAD.Units.getSchema()
        FreeCAD.Units.setSchema(0)  # mm: an imperial schema rounds the report to fractions
        try:
            with tempfile.TemporaryDirectory() as tmpdir:
                sanity = object.__new__(CAMSanity)
                sanity.job = self.job
                sanity.output_file = tmpdir + "/dummy.html"
                sanity.filelocation = tmpdir
                sanity.image_builder = ImageBuilder.DummyImageBuilder(tmpdir)
                sanity.data = {}
                data = sanity._runData()
        finally:
            FreeCAD.Units.setSchema(schema)
        opdata = [o for o in data["operations"] if o["opName"] == op.Label][0]
        self.assertAlmostEqual(_mm(opdata["minZ"]), -7, places=3)
        self.assertAlmostEqual(_mm(opdata["maxZ"]), 0, places=3)
        self.assertEqual(data["jobMinZ"], opdata["minZ"])

    def test_aThreeAxisJobIsUntouched(self):
        op = PathCustom.Create("Plain", parentJob=self.job)
        self.doc.recompute()
        op.Path = Path.Path(list(PATH))
        items = self._expand([self._item(op)], self._processor(machine=Machine(name="3 axis")))
        self.assertEqual(self._shape(items), ["operation"])
        self.assertEqual(_gcode(items[0].path), _gcode(op.Path))

    # legacy posts

    def test_aLegacyPostRefusesATiltedOperation(self):
        from Path.Post.Processor import PostProcessorFactory

        self._op("Tilted", self._plane())
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        with self.assertRaises(CAMValueError) as raised:
            post.export()
        self.assertIn("Legacy post-processor", str(raised.exception))

    def test_aLegacyPostIgnoresADisabledTiltedOperation(self):
        from Path.Post.Processor import PostProcessorFactory

        tilted = self._op("Tilted", self._plane())
        tilted.Active = False
        plain = self._op("Plain", None)
        plain.Path = Path.Path(list(PATH))
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        gcode = "\n".join(g for _, g in post.export())
        self.assertIn("G1 X10", gcode.replace("G1 X10.000", "G1 X10"))

    def test_aLegacyPostIgnoresATiltedOperationLeftOutOfTheSelection(self):
        from Path.Post.Processor import PostProcessorFactory

        self._op("Tilted", self._plane())
        plain = self._op("Plain", None)
        plain.Path = Path.Path(list(PATH))
        post = PostProcessorFactory.get_post_processor(
            {"job": self.job, "operations": [plain]}, "linuxcnc_legacy"
        )
        gcode = "\n".join(g for _, g in post.export())
        self.assertIn("G1 X10", gcode.replace("G1 X10.000", "G1 X10"))

    def test_aLegacyPostPostsADatumPlaneInWorldCoordinates(self):
        from Path.Post.Processor import PostProcessorFactory

        datum = self._op("Datum", self._plane(Z, origin=Vector(30, 10, -5)))
        self._op("Turned", self._plane(Z, origin=Vector(0, 0, 0), x=Vector(0, 1, 0)))
        datum.Path = Path.Path(list(PATH))  # the second op's recompute rebuilt the first
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        sections = post.export()
        gcode = sections[0][1]
        self.assertIn("X40.000 Y10.000 Z-7.000", gcode, "the datum's offset applied")
        self.assertIn("X0.000 Y10.000 Z-2.000", gcode, "the turned X applied")

    def test_aLegacyPostStillPostsAPlainJob(self):
        from Path.Post.Processor import PostProcessorFactory

        self._op("Plain", None)
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc_legacy")
        sections = post.export()
        self.assertTrue(sections and sections[0][1])

    # end to end

    def test_aRealPostEmitsTheProgram(self):
        """Through export2 with a shipped post: the block, the plane lines and
        the cut in plane coordinates land in the program, with the post's
        properties read from the machine."""
        from Path.Post.Processor import PostProcessorFactory

        self.machine.output.comments.enabled = False
        self.machine.output.output_header = False
        self.machine.postprocessor_properties = {
            "pre_rotary_move": "G53 G0 Z0",
            "twp_control_positions_rotaries": False,
        }
        self._op("Tilted", self._plane())
        post = PostProcessorFactory.get_post_processor(self.job, "generic")
        post.reinitialize()
        post._machine = self.machine
        sections = post.export2()
        gcode = "\n".join(g for _, g in sections)
        lines = [line.strip() for line in gcode.splitlines()]
        self.assertIn("G53 G0 Z0", lines)
        self.assertIn(DECLARE, lines)
        self.assertIn("G69", lines)
        self.assertTrue(any(line.startswith("G0 ") and "A" in line for line in lines), lines)
        self.assertIn("G1 X10.000 Y0.000 Z-2.000", lines)
        self.assertLess(lines.index("G53 G0 Z0"), lines.index(DECLARE))

    # the sanity warning

    def _sanity_post(self, pre, post=""):
        from Path.Post.Processor import PostProcessorFactory

        self.machine.postprocessor_properties = {"pre_rotary_move": pre, "post_rotary_move": post}
        post = PostProcessorFactory.get_post_processor(self.job, "generic")
        post._machine = self.machine
        post.apply_configuration_bundle()
        return post

    def test_sanityWarnsWhenTheRotariesMoveAndTheBlockIsEmpty(self):
        self._op("A", self._plane(_tiltedAboutX(45)))
        self._op("B", self._plane(_tiltedAboutX(-45)))
        squawks = self._sanity_post("").get_sanity_checks(self.job)
        self.assertEqual([s["squawkType"] for s in squawks], ["WARNING"])
        self.assertIn("Pre-Rotary Move", squawks[0]["Note"])

    def test_sanityIsQuietWithABlock(self):
        self._op("A", self._plane(_tiltedAboutX(45)))
        self._op("B", self._plane(_tiltedAboutX(-45)))
        self.assertEqual(self._sanity_post("G53 G0 Z0").get_sanity_checks(self.job), [])

    def test_sanityIsQuietWhenThePoseNeverChanges(self):
        plane = self._plane()
        self._op("A", plane)
        self._op("B", plane)
        self.assertEqual(self._sanity_post("").get_sanity_checks(self.job), [])

    def test_sanityIsQuietOnAThreeAxisMachine(self):
        self._op("A", None)
        self.machine = Machine(name="3 axis")
        self.assertEqual(self._sanity_post("").get_sanity_checks(self.job), [])

    def test_sanityWarnsAboutAMalformedPlaneFixture(self):
        plane = self._plane()
        plane.Fixture = "vise 2"
        self._op("A", plane)
        squawks = self._sanity_post("G53 G0 Z0").get_sanity_checks(self.job)
        self.assertEqual([s["squawkType"] for s in squawks], ["WARNING"])
        self.assertIn("vise 2", squawks[0]["Note"])

    def test_sanityWarnsWhenThePlaneFixtureIsOneTheJobRepeatsFor(self):
        self.job.Fixtures = ["G54", "G55"]
        plane = self._plane()
        plane.Fixture = "G55"
        self._op("A", plane)
        squawks = self._sanity_post("G53 G0 Z0").get_sanity_checks(self.job)
        self.assertEqual([s["squawkType"] for s in squawks], ["WARNING"])
        self.assertIn("G55", squawks[0]["Note"])

    def test_sanityWarnsUnderDWOWithoutAPostRotaryMove(self):
        self.machine = _machineCA(RotationStrategy.DWO)
        self._op("A", self._plane())
        squawks = self._sanity_post("G53 G0 Z0").get_sanity_checks(self.job)
        self.assertEqual([s["squawkType"] for s in squawks], ["WARNING"])
        self.assertIn("Post-Rotary Move", squawks[0]["Note"])
        post = self._sanity_post("G53 G0 Z0", "G54.2 P1")
        self.assertEqual(post.get_sanity_checks(self.job), [])

    def test_sanityIsQuietForAPlaneFixtureTheJobDoesNotRepeatFor(self):
        plane = self._plane()
        plane.Fixture = "G55"
        self._op("A", plane)
        self.assertEqual(self._sanity_post("G53 G0 Z0").get_sanity_checks(self.job), [])


class TestLinuxCNCTiltedWorkPlane(_PlaneFixture):
    """The LinuxCNC post against the syntax of LinuxCNC pull request #4374."""

    def _post(self, **properties):
        from Path.Post.Processor import PostProcessorFactory

        self.machine.output.comments.enabled = False
        self.machine.output.output_header = False
        self.machine.postprocessor_properties = dict(properties)
        post = PostProcessorFactory.get_post_processor(self.job, "linuxcnc")
        post.reinitialize()
        post._machine = self.machine
        return post

    @staticmethod
    def _lines(post):
        sections = post.export2()
        return [line.strip() for _, g in sections for line in g.splitlines()]

    def test_theProgramDeclaresAlignsCutsAndCancels(self):
        self._op("Tilted", self._plane())
        lines = self._lines(self._post(pre_rotary_move="G53 G0 Z0"))
        order = [
            "G17 G54 G40 G49 G80 G90 G64",
            "G53 G0 Z0",
            DECLARE,
            "G53.1",
            "G1 X10.000 Y0.000 Z-2.000",
            "G69",
        ]
        indexes = [lines.index(line) for line in order]
        self.assertEqual(indexes, sorted(indexes), lines)
        self.assertFalse(any(" A" in line and line.startswith("G0") for line in lines), lines)

    def test_theAlignLineTakesTheControlsOptions(self):
        self._op("Tilted", self._plane())
        lines = self._lines(self._post(twp_align="G53.1 P1 Q1"))
        self.assertIn("G53.1 P1 Q1", lines)
        self.assertNotIn("G53.1", lines)

    def test_theKinematicsSelectFollowsThePreambleOnlyWhenAPlaneNeedsIt(self):
        self._op("Plain", None)
        lines = self._lines(self._post(twp_kinematics_select="G12.1 P1"))
        self.assertNotIn("G12.1 P1", lines)
        self._op("Tilted", self._plane())
        lines = self._lines(self._post(twp_kinematics_select="G12.1 P1"))
        self.assertEqual(lines[lines.index("G17 G54 G40 G49 G80 G90 G64") + 1], "G12.1 P1")
        self.assertLess(lines.index("G12.1 P1"), lines.index(DECLARE))

    def test_thePlaneIsCancelledBeforeAFixtureChange(self):
        """The control refuses G54-G59.3 while a plane is active."""
        self.job.Fixtures = ["G54", "G55"]
        self._op("Tilted", self._plane())
        lines = self._lines(self._post())
        declares = [i for i, line in enumerate(lines) if line == DECLARE]
        cancels = [i for i, line in enumerate(lines) if line == "G69"]
        self.assertEqual(len(declares), 2, lines)
        self.assertEqual(len(cancels), 2, lines)
        g55 = lines.index("G55")
        self.assertTrue(any(c < g55 for c in cancels), "cancelled before G55")
        self.assertTrue(any(d > g55 for d in declares), "declared again after G55")

    def _notes(self, post, squawk_type):
        post.apply_configuration_bundle()
        return [
            s["Note"] for s in post.get_sanity_checks(self.job) if s["squawkType"] == squawk_type
        ]

    def test_dwoAndPostTransformCommandTheRotariesAndTurnThePath(self):
        """With no plane on the control, the post writes the rotary move and the path turned
        into the machine's frame, as the generic post does under DWO."""
        from Path.Post.Processor import PostProcessorFactory

        self._op("Tilted", self._plane())
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        generic = PostProcessorFactory.get_post_processor(self.job, "generic")
        generic.reinitialize()
        generic._machine = self.machine
        expected = [
            line.strip()
            for _, g in generic.export2()
            for line in g.splitlines()
            if line.strip().startswith(("G1 ", "G2 ", "G3 "))
        ]
        self.assertTrue(expected)
        for strategy in (RotationStrategy.DWO, RotationStrategy.POST_TRANSFORM):
            with self.subTest(strategy=strategy):
                self.machine.kinematics.rotation_strategy = strategy
                lines = self._lines(self._post(pre_rotary_move="G53 G0 Z0"))
                self.assertFalse(
                    any(line.startswith(("G68.2", "G53.1", "G69")) for line in lines), lines
                )
                self.assertTrue(any(line.startswith("G0 ") and " A" in line for line in lines))
                self.assertEqual(
                    [line for line in lines if line.startswith(("G1 ", "G2 ", "G3 "))], expected
                )

    def test_dwoWritesTheMacroCallAfterTheRotaryMove(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        self._op("Tilted", self._plane())
        lines = self._lines(self._post(post_rotary_move="O<dwo> call"))
        rotary = next(i for i, l in enumerate(lines) if l.startswith("G0 ") and " A" in l)
        self.assertGreater(lines.index("O<dwo> call"), rotary)

    def test_onlyTWPWritesTheKinematicsSelect(self):
        self._op("Tilted", self._plane())
        for strategy in (RotationStrategy.DWO, RotationStrategy.POST_TRANSFORM):
            with self.subTest(strategy=strategy):
                self.machine.kinematics.rotation_strategy = strategy
                lines = self._lines(self._post(twp_kinematics_select="G12.1 P1"))
                self.assertNotIn("G12.1 P1", lines)

    def test_dwoWarnsWithoutAPostRotaryMove(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.DWO
        self._op("Tilted", self._plane())
        warnings = self._notes(self._post(pre_rotary_move="G53 G0 Z0"), "WARNING")
        self.assertTrue(any("Post-Rotary Move" in n for n in warnings), warnings)
        post = self._post(pre_rotary_move="G53 G0 Z0", post_rotary_move="O<dwo> call")
        self.assertEqual(self._notes(post, "WARNING"), [])
        self.assertEqual(self._notes(post, "NOTE"), [])

    def test_postTransformNotesTheOffsetsThatBelongOnTheAxis(self):
        self.machine.kinematics.rotation_strategy = RotationStrategy.POST_TRANSFORM
        self.job.Fixtures = ["G55", "G56"]
        self._op("Tilted", self._plane())
        tilted = self._plane()
        tilted.Fixture = "g57"
        self._op("Tilted on G57", tilted)
        flat = self._plane(Z)
        flat.Fixture = "G58"
        self._op("Flat on G58", flat)
        post = self._post(pre_rotary_move="G53 G0 Z0")
        notes = self._notes(post, "NOTE")
        self.assertTrue(any("(G55, G56, G57)" in n and "rotary axis" in n for n in notes), notes)
        self.assertEqual(self._notes(post, "WARNING"), [])

    def test_twpHasNoPostTransformNote(self):
        self._op("Tilted", self._plane())
        notes = self._notes(self._post(pre_rotary_move="G53 G0 Z0"), "NOTE")
        self.assertFalse(any("rotary axis centerline" in n for n in notes), notes)

    def test_sanityWarnsThroughTheLinuxCNCPost(self):
        self._op("A", self._plane(_tiltedAboutX(45)))
        self._op("B", self._plane(_tiltedAboutX(-45)))
        post = self._post()
        post.apply_configuration_bundle()
        notes = [
            s["Note"] for s in post.get_sanity_checks(self.job) if s["squawkType"] == "WARNING"
        ]
        self.assertTrue(any("Pre-Rotary Move" in n for n in notes), notes)


class TestMachineRotationStrategy(unittest.TestCase):
    def test_defaultsDeclareNothing(self):
        k = Machine().kinematics
        self.assertEqual(k.rotation_strategy, RotationStrategy.NONE)
        self.assertFalse(k.dwo_supported)

    def test_roundTrip(self):
        k = Machine.from_dict(_machineCA(RotationStrategy.TWP).to_dict()).kinematics
        self.assertEqual(k.rotation_strategy, RotationStrategy.TWP)

    def test_dwoSupportedIsWrittenForOlderReaders(self):
        self.assertTrue(
            _machineCA(RotationStrategy.DWO).to_dict()["machine"]["kinematics"]["dwo_supported"]
        )
        self.assertFalse(
            _machineCA(RotationStrategy.TWP).to_dict()["machine"]["kinematics"]["dwo_supported"]
        )
