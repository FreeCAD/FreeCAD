# SPDX-License-Identifier: LGPL-2.1-or-later

from collections.abc import Callable
from typing import Any, TypeVar

"""
This file keeps auxiliary metadata to be used by the Python API stubs.
"""

_ClassT = TypeVar("_ClassT")
_FuncT = TypeVar("_FuncT", bound=Callable[..., Any])
_T = TypeVar("_T")

def export(**kwargs: Any) -> Callable[[_ClassT], _ClassT]:
    """
    A decorator to attach metadata to a class.

    Constructibility is inferred from __init__; do not pass Constructor.
    """

def module(**kwargs: Any) -> None:
    """
    Attach metadata to a generated Python extension module surface.
    """

def callback(symbol: str, /) -> Callable[[_FuncT], _FuncT]:
    """
    Bind a module function declaration to an existing C++ callback symbol.
    """

def constmethod(method: _FuncT, /) -> _FuncT: ...
def no_args(method: _FuncT, /) -> _FuncT: ...
def cxx_type(name: str, /) -> str:
    """
    Mark a generated PyCXX accessor type in typing.Annotated metadata.
    """
    ...

def forward_declarations(source_code: str, /) -> Callable[[_ClassT], _ClassT]:
    """
    A decorator to attach forward declarations to a class.
    """

def class_declarations(source_code: str, /) -> Callable[[_ClassT], _ClassT]:
    """
    A decorator to attach forward declarations to a class.
    """

def typing_only(method: _FuncT, /) -> _FuncT:
    """
    Mark a method as typing-only so it is ignored by binding code generation.
    Use class-body if TYPE_CHECKING blocks for typing-only attributes.
    """

def bootstrap_export(method: _FuncT, /) -> _FuncT:
    """
    Mark a module function for export from bootstrap-only module import paths.
    """

def sequence_protocol(**kwargs: Any) -> Callable[[_ClassT], _ClassT]:
    """
    A decorator to attach sequence protocol metadata to a class.
    """

def deprecated_attributes(**kwargs: str | dict[str, str]):
    """
    A decorator to attach per-attribute deprecation messages to a class.
    """

def deprecated(
    *,
    deprecated_in: str,
    removed_in: str,
    replacement: str | None = None,
    details: str | None = None,
) -> Callable[[_T], _T]:
    """Attach structured lifecycle metadata to a deprecated Python API."""
