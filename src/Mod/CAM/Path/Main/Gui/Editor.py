# SPDX-License-Identifier: LGPL-2.1-or-later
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

import FreeCAD
from freecad.deprecation import deprecated
from PySide import QtCore, QtGui


class GCodeHighlighter(QtGui.QSyntaxHighlighter):
    def __init__(self, document):
        def convertcolor(c):
            return QtGui.QColor(int((c >> 24) & 0xFF), int((c >> 16) & 0xFF), int((c >> 8) & 0xFF))

        super().__init__(document)
        prefs = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Mod/CAM")
        self._max_lines = prefs.GetInt("MaxHighlighterSize", 1000) + 1
        self._enabled = document.blockCount() <= self._max_lines
        document.blockCountChanged.connect(self._on_block_count)

        p = FreeCAD.ParamGet("User parameter:BaseApp/Preferences/Editor")
        colors = []
        c = p.GetUnsigned("Number")
        if c:
            colors.append(convertcolor(c))
        else:
            colors.append(QtCore.Qt.red)
        c = p.GetUnsigned("Keyword")
        if c:
            colors.append(convertcolor(c))
        else:
            colors.append(QtGui.QColor(0, 170, 0))
        c = p.GetUnsigned("Define name")
        if c:
            colors.append(convertcolor(c))
        else:
            colors.append(QtGui.QColor(160, 160, 164))

        self.highlightingRules = []
        numberFormat = QtGui.QTextCharFormat()
        numberFormat.setForeground(colors[0])
        self.highlightingRules.append((QtCore.QRegularExpression("[\\-0-9\\.]"), numberFormat))
        keywordFormat = QtGui.QTextCharFormat()
        keywordFormat.setForeground(colors[1])
        keywordFormat.setFontWeight(QtGui.QFont.Bold)
        keywordPatterns = ["\\bG[0-9]+\\b", "\\bM[0-9]+\\b"]
        self.highlightingRules.extend(
            [(QtCore.QRegularExpression(pattern), keywordFormat) for pattern in keywordPatterns]
        )
        speedFormat = QtGui.QTextCharFormat()
        speedFormat.setFontWeight(QtGui.QFont.Bold)
        speedFormat.setForeground(colors[2])
        self.highlightingRules.append((QtCore.QRegularExpression("\\bF[0-9\\.]+\\b"), speedFormat))

    def _on_block_count(self, count):
        enabled = count <= self._max_lines
        if enabled == self._enabled:
            return

        # Refresh unchanged blocks when crossing the highlight limit.
        self._enabled = enabled
        self.rehighlight()

    def highlightBlock(self, text):
        if self.document().blockCount() > self._max_lines:
            return

        for pattern, fmt in self.highlightingRules:
            expression = QtCore.QRegularExpression(pattern)
            index = expression.match(text)
            while index.hasMatch():
                length = index.capturedLength()
                self.setFormat(index.capturedStart(), length, fmt)
                index = expression.match(text, index.capturedStart() + length)


def create_code_editor(parent=None):
    import FreeCADGui

    loader = FreeCADGui.UiLoader()
    if parent is None:
        editor = loader.createWidget("Gui::TextEditor")
    else:
        editor = loader.createWidget("Gui::TextEditor", parent)
    editor._gcode_highlighter = GCodeHighlighter(editor.document())

    @deprecated(deprecated_in="27.1", removed_in="27.3", replacement="setPlainText()")
    def setText(text):
        editor.setPlainText(text)

    editor.setText = setText
    return editor


@deprecated(deprecated_in="27.1", removed_in="27.3", replacement="create_code_editor()")
def CodeEditor(parent=None):
    return create_code_editor(parent)
