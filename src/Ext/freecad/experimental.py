# SPDX-License-Identifier: LGPL-2.1-or-later

"""
Python API metadata decorators for experimental features.
"""

import functools
from collections.abc import Callable
from typing import Any, TypeVar, overload

import FreeCAD as App

_T = TypeVar("_T")


@overload
def experimental(reason: str | None = None) -> Callable[[_T], _T]: ...
@overload
def experimental(reason: _T) -> _T: ...
def experimental(reason: Any = None) -> Any:
    """
    A decorator that marks functions, methods, and classes as experimental.

    - Functions/Methods: Emits a warning when called, including class and static methods.
    - Properties: Emits a warning on each get, set, and delete. Accessors added afterwards are
      not covered, so with ``@x.setter`` decorate only the last accessor.
    - Cached properties: Emits a warning when the value is computed, not on cached reads.
    - Classes: Emits a warning when the class or a subclass is instantiated.

    Args:
        reason (str, optional): Additional context or explanation for why it's experimental.
    """

    def decorator(target):
        if isinstance(target, (classmethod, staticmethod)):
            return type(target)(decorator(target.__func__))
        if isinstance(target, functools.cached_property):
            return type(target)(decorator(target.func))
        if isinstance(target, property):
            return type(target)(
                target.fget and decorator(target.fget),
                target.fset and decorator(target.fset),
                target.fdel and decorator(target.fdel),
                target.__doc__,
            )
        if not callable(target):
            raise TypeError(f"@experimental does not support {type(target).__name__} objects")

        target_name = getattr(target, "__name__", "Object")
        msg = f"'{target_name}' is experimental and may change or be removed in future versions."
        if reason:
            msg += f" Reason: {reason}"
        msg += "\n"

        if isinstance(target, type):
            # Wrap __new__, not __init__: subclasses may skip __init__ and @dataclass generates it.
            original_new: Callable[..., Any] = target.__new__

            @functools.wraps(original_new)
            def wrapped_new(cls, *args, **kwargs):
                App.Console.PrintDeveloperWarning(msg)
                new = original_new
                if new is object.__new__ and target in cls.__mro__:
                    # As a mixin, target may precede a base that has its own __new__.
                    new = super(target, cls).__new__
                if new is not object.__new__:
                    return new(cls, *args, **kwargs)
                # object.__new__ rejects arguments once __new__ is overridden.
                if cls.__init__ is object.__init__ and (args or kwargs):
                    raise TypeError(f"{cls.__name__}() takes no arguments")
                return new(cls)

            target.__new__ = staticmethod(wrapped_new)
            return target

        # Handle Functions and Methods: Warn upon call
        @functools.wraps(target)
        def wrapper(*args, **kwargs):
            App.Console.PrintDeveloperWarning(msg)
            return target(*args, **kwargs)

        return wrapper

    # Support both @experimental and @experimental(reason="...") syntax
    if reason is None or isinstance(reason, str):
        return decorator

    return experimental()(reason)
