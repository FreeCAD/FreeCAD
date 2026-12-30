# SPDX-License-Identifier: LGPL-2.1-or-later

from __future__ import annotations

import asyncio
import sys
import unittest
from abc import ABC, abstractmethod
from collections import namedtuple
from dataclasses import dataclass
from functools import cached_property, partialmethod
from pathlib import Path
from unittest import mock

EXT_ROOT = Path(__file__).resolve().parents[2] / "Ext"
if str(EXT_ROOT) not in sys.path:
    sys.path.insert(0, str(EXT_ROOT))

# These tests run without a FreeCAD build, so stub the module during the import only.
_app = mock.MagicMock()
with mock.patch.dict(sys.modules, {"FreeCAD": _app}):
    from freecad.experimental import experimental  # noqa: E402

_warn = _app.Console.PrintDeveloperWarning


class ExperimentalTest(unittest.TestCase):
    def setUp(self) -> None:
        _warn.reset_mock()

    def test_function_warns_with_and_without_reason(self) -> None:
        @experimental
        def bare(a):
            return a

        @experimental(reason="Testing")
        def explained(a):
            return a

        self.assertEqual(bare(1), 1)
        self.assertNotIn("Reason:", _warn.call_args.args[0])
        self.assertEqual(explained(2), 2)
        self.assertIn("'explained' is experimental", _warn.call_args.args[0])
        self.assertIn("Reason: Testing", _warn.call_args.args[0])
        self.assertEqual(_warn.call_count, 2)

    def test_class_with_init_warns_once(self) -> None:
        @experimental
        class Api:
            def __init__(self, a):
                self.a = a

        self.assertEqual(Api(1).a, 1)
        self.assertEqual(_warn.call_count, 1)

    def test_class_with_arguments_in_new(self) -> None:
        @experimental
        class Point(namedtuple("Point", "x y")):
            pass

        self.assertEqual(Point(1, y=2), (1, 2))
        self.assertEqual(_warn.call_count, 1)

    def test_class_without_constructor_still_rejects_arguments(self) -> None:
        @experimental
        class Api:
            pass

        self.assertIsInstance(Api(), Api)
        with self.assertRaisesRegex(TypeError, "takes no arguments"):
            Api(1)

    def test_dataclass_in_either_order(self) -> None:
        @experimental
        @dataclass
        class Above:
            x: int

        @dataclass
        @experimental
        class Below:
            x: int

        self.assertEqual(Above(1).x, 1)
        self.assertEqual(Below(x=2).x, 2)
        self.assertEqual(_warn.call_count, 2)

    def test_subclass_warns_without_calling_super_init(self) -> None:
        @experimental
        class Base:
            pass

        class Derived(Base):
            def __init__(self, a):
                self.a = a

        self.assertEqual(Derived(1).a, 1)
        self.assertEqual(_warn.call_count, 1)

    def test_class_and_static_methods_in_either_order(self) -> None:
        for name, decorate in (("bare", experimental), ("reason", experimental(reason="Testing"))):
            with self.subTest(form=name):
                _warn.reset_mock()

                class Api:
                    @decorate
                    @classmethod
                    def class_above(cls, a):
                        return cls, a

                    @classmethod
                    @decorate
                    def class_below(cls, a):
                        return cls, a

                    @decorate
                    @staticmethod
                    def static_above(a):
                        return a

                    @staticmethod
                    @decorate
                    def static_below(a):
                        return a

                for owner in (Api, Api()):
                    self.assertEqual(owner.class_above(1), (Api, 1))
                    self.assertEqual(owner.class_below(1), (Api, 1))
                    self.assertEqual(owner.static_above(1), 1)
                    self.assertEqual(owner.static_below(1), 1)
                self.assertEqual(_warn.call_count, 8)

    def test_property_in_either_order(self) -> None:
        for name, decorate in (("bare", experimental), ("reason", experimental(reason="Testing"))):
            with self.subTest(form=name):
                _warn.reset_mock()

                class Api:
                    @decorate
                    @property
                    def above(self):
                        """Above doc."""
                        return 1

                    @property
                    @decorate
                    def below(self):
                        return 2

                self.assertEqual(Api().above, 1)
                self.assertIn("'above' is experimental", _warn.call_args.args[0])
                self.assertEqual(Api().below, 2)
                self.assertEqual(_warn.call_count, 2)
                self.assertEqual(Api.above.__doc__, "Above doc.")
                with self.assertRaises(AttributeError):
                    Api().above = 3

    def test_property_decorated_on_last_accessor_covers_all(self) -> None:
        class Api:
            @property
            def x(self):
                return self._x

            @x.setter
            def x(self, value):
                self._x = value

            @experimental
            @x.deleter
            def x(self):
                del self._x

        api = Api()
        api.x = 1
        self.assertEqual(_warn.call_count, 1)
        self.assertEqual(api.x, 1)
        self.assertEqual(_warn.call_count, 2)
        del api.x
        self.assertEqual(_warn.call_count, 3)

    def test_cached_property_in_either_order(self) -> None:
        for name, decorate in (("bare", experimental), ("reason", experimental(reason="Testing"))):
            with self.subTest(form=name):
                _warn.reset_mock()

                class Api:
                    @decorate
                    @cached_property
                    def above(self):
                        """Above doc."""
                        return object()

                    @cached_property
                    @decorate
                    def below(self):
                        return object()

                api = Api()
                self.assertIs(api.above, api.above)
                self.assertIs(api.below, api.below)
                self.assertEqual(_warn.call_count, 2)
                self.assertEqual(Api.above.__doc__, "Above doc.")

    def test_unsupported_target_is_rejected(self) -> None:
        for decorate in (experimental, experimental(reason="Testing")):
            with self.assertRaisesRegex(TypeError, "partialmethod"):
                decorate(partialmethod(print))

    def test_mixin_before_base_with_new(self) -> None:
        @experimental
        class Mixin:
            pass

        class Text(Mixin, str):
            pass

        class Error(Mixin, Exception):
            pass

        self.assertEqual(Text("a"), "a")
        self.assertEqual(Error("b").args, ("b",))
        self.assertEqual(_warn.call_count, 2)

    def test_dataclass_with_slots(self) -> None:
        @dataclass(slots=True)
        @experimental
        class Api:
            x: int

        self.assertEqual(Api(1).x, 1)
        self.assertEqual(_warn.call_count, 1)

    def test_abstract_members_stay_abstract(self) -> None:
        class Api(ABC):
            @experimental
            @property
            @abstractmethod
            def prop(self): ...

            @experimental
            @classmethod
            @abstractmethod
            def class_method(cls): ...

            @experimental
            @staticmethod
            @abstractmethod
            def static_method(): ...

        self.assertEqual(Api.__abstractmethods__, {"prop", "class_method", "static_method"})

    def test_async_and_generator_functions_still_run(self) -> None:
        @experimental
        async def coroutine():
            return 1

        @experimental
        def generator():
            yield 2

        self.assertEqual(asyncio.run(coroutine()), 1)
        self.assertEqual(list(generator()), [2])
        self.assertEqual(_warn.call_count, 2)

    def test_empty_parentheses_and_positional_reason(self) -> None:
        self.assertEqual(experimental()(lambda: 1)(), 1)
        self.assertNotIn("Reason:", _warn.call_args.args[0])
        self.assertEqual(experimental("Testing")(lambda: 2)(), 2)
        self.assertTrue(_warn.call_args.args[0].endswith("Reason: Testing\n"))


if __name__ == "__main__":
    unittest.main()
