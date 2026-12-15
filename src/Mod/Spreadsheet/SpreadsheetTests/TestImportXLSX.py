# SPDX-License-Identifier: LGPL-2.1-or-later
# SPDX-FileNotice: Part of the FreeCAD project.

import os
import tempfile
import unittest
import zipfile
from unittest.mock import patch, MagicMock

import FreeCAD

from importXLSX import FormulaTranslator, getText, handleStrings, insert, open, shiftFormula


class TestFormulaTranslator(unittest.TestCase):
    def test_translate_expressions(self):
        # With
        formulas_and_expressions = [
            ("1=2", "1==2"),
            ("a<b", "a<b"),
            ("a>b", "a>b"),
            ("1<>2", "1!=2"),
            ("a>=b", "a>=b"),
            ("a<=b", "a<=b"),
            ("a!b", "a.b"),
            ("a+b", "a+b"),
            ("a-b", "a-b"),
            ("a*b", "a*b"),
            ("a/b", "a/b"),
            ("a^b", "a^b"),
            ("c*(a+b)", "c*(a+b)"),
            ("IF(a=b, c, d)", "(a==b? c: d)"),
            ("ABS(a)", "abs(a)"),
            ("ACOS(a)", "pi/180deg*acos(a)"),
            ("ASIN(a)", "pi/180deg*asin(a)"),
            ("ATAN(a)", "pi/180deg*atan(a)"),
            ("ATAN2(a)", "pi/180deg*atan2(a)"),
            ("COS(a)", "cos(1rad*(a))"),
            ("COSH(a)", "cosh(1rad*(a))"),
            ("EXP(a)", "exp(a)"),
            ("LOG(n)", "log(n)"),
            ("LOG10(n)", "log10(n)"),
            ("MOD(n,d)", "mod(n,d)"),
            ("POWER(n,p)", "pow(n,p)"),
            ("SIN(a)", "sin(1rad*(a))"),
            ("SINH(a)", "sinh(1rad*(a))"),
            ("SQRT(a)", "sqrt(a)"),
            ("TAN(a)", "tan(1rad*(a))"),
            ("TANH(a)", "tanh(1rad*(a))"),
            ("AVERAGE(a,b,c)", "average(a,b,c)"),
            ("COUNT(a,b,c)", "count(a,b,c)"),
            ("MAX(a,b,c)", "max(a,b,c)"),
            ("MIN(a,b,c)", "min(a,b,c)"),
            ("STDEVA(a,b,c)", "stddev(a,b,c)"),
            ("SUM(a,b,c)", "sum(a,b,c)"),
            ("PI", "pi"),
            ("_xlfn.CEILING.MATH(a)", "ceil(a)"),
            ("_xlfn.FLOOR.MATH(a)", "floor(a)"),
        ]

        # When
        result = []
        for formula, _ in formulas_and_expressions:
            translator = FormulaTranslator()
            result.append(translator.translateForm(formula))

        # Then
        expected = [f"={expression}" for _, expression in formulas_and_expressions]
        self.assertListEqual(expected, result)

    def test_translate_multi_character_branching_operators(self):
        # With
        formulas_and_expressions = [
            ("1<>2", "1!=2"),
            ("a>=b", "a>=b"),
            ("a<=b", "a<=b"),
        ]

        # When
        result = []
        for formula, _ in formulas_and_expressions:
            translator = FormulaTranslator()
            result.append(translator.translateForm(formula))

        # Then
        expected = [f"={expression}" for _, expression in formulas_and_expressions]
        self.assertListEqual(expected, result)

    def test_translate_nested_expression(self):
        # With
        formulas_and_expressions = [
            (
                "IF(a<b+c,0.1+SIN(0.5),0.3+MAX(COS(0.2),SIN(0.1)))",
                "(a<b+c?0.1+sin(1rad*(0.5)):0.3+max(cos(1rad*(0.2)),sin(1rad*(0.1))))",
            ),
        ]

        # When
        result = []
        for formula, _ in formulas_and_expressions:
            translator = FormulaTranslator()
            result.append(translator.translateForm(formula))

        # Then
        expected = [f"={expression}" for _, expression in formulas_and_expressions]
        self.assertListEqual(expected, result)


class TestSharedFormulas(unittest.TestCase):
    def setUp(self):
        self.doc = FreeCAD.newDocument()
        self.tempDir = tempfile.TemporaryDirectory()
        FreeCAD.Console.PrintLog("  Using temp path: " + self.tempDir.name + "\n")

    def tearDown(self):
        FreeCAD.closeDocument(self.doc.Name)
        self.tempDir.cleanup()

    def test_shift_formula(self):
        # With
        formulas_and_offsets = [
            ("A1*B1+$B$1", 1, 0, "A2*B2+$B$1"),
            ("A1+1", 0, 1, "B1+1"),
            ("SUM(A1:A3)", 0, 1, "SUM(B1:B3)"),
            ("A$1+$A1", 2, 2, "C$1+$A3"),
            ('LOG10(A1)&"A1"', 1, 0, 'LOG10(A2)&"A1"'),
        ]

        # When
        result = [
            shiftFormula(formula, rowOffset, colOffset)
            for formula, rowOffset, colOffset, _ in formulas_and_offsets
        ]

        # Then
        expected = [expected for _, _, _, expected in formulas_and_offsets]
        self.assertListEqual(expected, result)

    def test_import_shared_formulas(self):
        """Issue #20299: a formula dragged over other cells in Excel is stored
        once, and the other cells only refer to it, so they must be imported
        with their references moved like Excel does."""
        main = "http://schemas.openxmlformats.org/spreadsheetml/2006/main"
        rels = "http://schemas.openxmlformats.org/officeDocument/2006/relationships"
        workbook = (
            f'<workbook xmlns="{main}" xmlns:r="{rels}"><sheets>'
            '<sheet name="Data" sheetId="1" r:id="rId1"/></sheets></workbook>'
        )
        workbookRels = (
            '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'
            f'<Relationship Id="rId1" Type="{rels}/worksheet" '
            'Target="worksheets/sheet1.xml"/>'
            "</Relationships>"
        )
        worksheet = (
            f'<worksheet xmlns="{main}"><sheetData>'
            '<row r="1"><c r="A1"><v>1</v></c><c r="B1"><v>10</v></c>'
            '<c r="C1"><f t="shared" ref="C1:C3" si="0">A1*B1+$B$1</f><v>20</v></c>'
            '<c r="D1"><f t="shared" ref="D1:E1" si="1">A1+1</f><v>2</v></c>'
            '<c r="E1"><f t="shared" si="1"/><v>11</v></c></row>'
            '<row r="2"><c r="A2"><v>2</v></c><c r="B2"><v>20</v></c>'
            '<c r="C2"><f t="shared" si="0"/><v>50</v></c></row>'
            '<row r="3"><c r="A3"><v>3</v></c><c r="B3"><v>30</v></c>'
            '<c r="C3"><f t="shared" si="0"/><v>100</v></c></row>'
            "</sheetData></worksheet>"
        )
        filename = os.path.join(self.tempDir.name, "SpreadsheetSharedFormulas.xlsx")
        with zipfile.ZipFile(filename, "w") as archive:
            archive.writestr("xl/workbook.xml", workbook)
            archive.writestr("xl/_rels/workbook.xml.rels", workbookRels)
            archive.writestr("xl/worksheets/sheet1.xml", worksheet)

        # When
        insert(filename, self.doc.Name)
        sheet = self.doc.getObject("Data")

        # Then
        self.assertEqual(sheet.getContents("C1"), "=A1 * B1 + $B$1")
        self.assertEqual(sheet.getContents("C2"), "=A2 * B2 + $B$1")
        self.assertEqual(sheet.getContents("C3"), "=A3 * B3 + $B$1")
        self.assertEqual(sheet.getContents("E1"), "=B1 + 1")
        self.assertEqual(sheet.C2, 50)
        self.assertEqual(sheet.C3, 100)
        self.assertEqual(sheet.E1, 11)
