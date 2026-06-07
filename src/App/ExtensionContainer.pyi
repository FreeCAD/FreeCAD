# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

from Base.Metadata import export, constmethod
from PropertyContainer import PropertyContainer


@export(
    Initialization=True,
)
class ExtensionContainer(PropertyContainer):
    """
    Base class for all objects which can be extended
    Author: Stefan Troeger (stefantroeger@gmx.net)
    Licence: LGPL
    """

    def __init__(self) -> None: ...

    def addExtension(self, identifier: str, proxy: object = None, /) -> None:
        """
        Adds an extension to the object. Requires the string identifier for the python extension as argument
        """

    @constmethod
    def hasExtension(self, identifier: str, derived: bool = True, /) -> bool:
        """
        Returns if this object has the specified extension
        """
