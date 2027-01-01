#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-2.1-or-later

import os
import re
import tempfile
import unittest
import zipfile

import FreeCAD

from .TechDrawTestUtilities import createPageWithSVGTemplate

# the view draws one sheet pixel as 1/96 inch on the page
PX_PER_MM = 96.0 / 25.4


class DrawViewSpreadsheetTest(unittest.TestCase):
    """TextSize and LineWidth of a spreadsheet view are lengths in mm."""

    def setUp(self):
        self.document = FreeCAD.newDocument("TDSpreadsheet")
        self.page = createPageWithSVGTemplate(self.document)
        self.sheet = self.document.addObject("Spreadsheet::Sheet", "Sheet")
        self.sheet.set("A1", "ITEM")
        self.sheet.set("B1", "42")
        self.view = self.document.addObject("TechDraw::DrawViewSpreadsheet", "SheetView")
        self.view.Source = self.sheet
        self.view.CellStart = "A1"
        self.view.CellEnd = "B1"
        self.page.addView(self.view)
        self.savedFiles = []

    def tearDown(self):
        for name in list(FreeCAD.listDocuments().keys()):
            FreeCAD.closeDocument(name)
        for path in self.savedFiles:
            if os.path.exists(path):
                os.remove(path)

    def _fontSizes(self, view):
        return [float(v) for v in re.findall(r'font-size="([0-9.eE+-]+)"', view.Symbol)]

    def _strokeWidths(self, view):
        return [float(v) for v in re.findall(r"stroke-width:([0-9.eE+-]+);", view.Symbol)]

    def testTextSizeAndLineWidthInMM(self):
        """TextSize and LineWidth in mm are drawn in sheet pixels in the generated SVG."""
        self.view.TextSize = 3.5
        self.view.LineWidth = 0.35
        self.document.recompute()

        self.assertEqual(str(self.view.TextSize.Unit), str(FreeCAD.Units.Length))
        fontSizes = self._fontSizes(self.view)
        self.assertTrue(fontSizes)
        for size in fontSizes:
            self.assertAlmostEqual(size, 3.5 * PX_PER_MM, places=3)
        strokeWidths = self._strokeWidths(self.view)
        self.assertTrue(strokeWidths)
        for width in strokeWidths:
            self.assertAlmostEqual(width, 0.35 * PX_PER_MM / self.view.Scale, places=3)

    def testOldPixelValuesConvertedOnLoad(self):
        """A file whose TextSize and LineWidth are App::PropertyFloat in pixels opens with the
        same drawn size, now expressed in mm."""
        self.view.TextSize = 1.0
        self.view.LineWidth = 1.0
        self.document.recompute()

        newFile = os.path.join(tempfile.gettempdir(), "td_spreadsheet_textsize_new.FCStd")
        oldFile = os.path.join(tempfile.gettempdir(), "td_spreadsheet_textsize_old.FCStd")
        self.savedFiles += [newFile, oldFile]
        self.document.saveAs(newFile)
        FreeCAD.closeDocument(self.document.Name)

        # write the file as an older FreeCAD did: both properties App::PropertyFloat, in pixels
        oldValues = {"TextSize": "12", "LineWidth": "0.35"}
        with zipfile.ZipFile(newFile) as zin, zipfile.ZipFile(oldFile, "w") as zout:
            for item in zin.infolist():
                data = zin.read(item.filename)
                if item.filename == "Document.xml":
                    xml = data.decode("utf-8")
                    for name, value in oldValues.items():
                        xml, count = re.subn(
                            r'(<Property name="' + name + r'" type=")App::PropertyLength("[^>]*>\s*'
                            r'<Float value=")[^"]*(")',
                            r"\g<1>App::PropertyFloat\g<2>" + value + r"\g<3>",
                            xml,
                        )
                        self.assertEqual(count, 1, name)
                    data = xml.encode("utf-8")
                zout.writestr(item, data)

        reloaded = FreeCAD.openDocument(oldFile)
        view = reloaded.getObject("SheetView")
        self.assertAlmostEqual(view.TextSize.Value, 12 / PX_PER_MM, places=6)
        self.assertAlmostEqual(view.LineWidth.Value, 0.35 / PX_PER_MM, places=6)

        view.touch()
        reloaded.recompute()
        for size in self._fontSizes(view):
            self.assertAlmostEqual(size, 12.0, places=3)
        for width in self._strokeWidths(view):
            self.assertAlmostEqual(width, 0.35 / view.Scale, places=3)


if __name__ == "__main__":
    unittest.main()
