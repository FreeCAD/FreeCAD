# SPDX-License-Identifier: LGPL-2.1-or-later

import ast
import inspect
import re
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path

BINDINGS_DIR = Path(__file__).resolve().parents[1]
SRC_DIR = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(BINDINGS_DIR))

from generate import generate, source_dependency_map
from model.generateModel_Python import parse, parse_python_code
from model.typedModel import ParameterType

C_STRING_LITERAL = re.compile(r'"(?:\\.|[^"\\])*"')
PYMETHOD_ENTRY = re.compile(r'\{\s*"([A-Za-z_][A-Za-z0-9_]*)"\s*,')
EXTENSION_METHOD = re.compile(
    r'add_(?:varargs|keyword|noargs)_method\s*\(\s*"([A-Za-z_][A-Za-z0-9_]*)"'
)


def _decode_c_string_literals(literals: list[str]) -> str:
    return "".join(ast.literal_eval(literal) for literal in literals)


def _generated_pymethoddef_docstrings(source: str) -> list[tuple[str, str]]:
    docs = []
    lines = source.splitlines()
    index = 0
    while index < len(lines):
        entry_match = PYMETHOD_ENTRY.search(lines[index])
        if not entry_match:
            index += 1
            continue

        name = entry_match.group(1)
        entry_lines = [lines[index]]
        index += 1
        while index < len(lines):
            entry_lines.append(lines[index])
            if re.search(r"\}\s*,", lines[index]):
                break
            index += 1

        literals = C_STRING_LITERAL.findall("\n".join(entry_lines))
        if len(literals) >= 2:
            docs.append((name, _decode_c_string_literals(literals[1:])))
        index += 1

    return docs


def _generated_extension_module_docstrings(source: str) -> list[tuple[str, str]]:
    docs = []
    matches = list(EXTENSION_METHOD.finditer(source))
    for index, match in enumerate(matches):
        name = match.group(1)
        end = matches[index + 1].start() if index + 1 < len(matches) else len(source)
        block = source[match.start() : end]
        call_end = block.find(");")
        if call_end != -1:
            block = block[: call_end + 2]

        literals = C_STRING_LITERAL.findall(block)
        if len(literals) >= 2:
            docs.append((name, _decode_c_string_literals(literals[1:])))

    return docs


def _generated_docstrings(path: Path) -> list[tuple[str, str]]:
    source = path.read_text(encoding="utf-8")
    return [
        *_generated_pymethoddef_docstrings(source),
        *_generated_extension_module_docstrings(source),
    ]


def _invalid_text_signatures(path: Path) -> list[str]:
    failures = []
    for name, docstring in _generated_docstrings(path):
        if "--\n" not in docstring:
            continue

        text_signature = docstring.split("--\n", 1)[0].rstrip()
        for signature in text_signature.splitlines():
            if not signature.strip():
                continue
            try:
                # This private helper is CPython's actual __text_signature__ parser.
                inspect._signature_fromstr(
                    inspect.Signature, object(), signature, skip_bound_arg=False
                )
            except ValueError as exc:
                failures.append(f"{path.name}:{name}: {signature!r}: {exc}")

    return failures


class GenerateModelPythonTests(unittest.TestCase):
    def test_property_accessors_are_exported_as_attributes(self):
        source = textwrap.dedent('''
            from typing import Sequence

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export
            class Example(PyObjectBase):
                @property
                def values(self) -> tuple[float, ...]:
                    """Return the values."""
                    ...

                @values.setter
                def values(self, value: Sequence[float]) -> None: ...

                def update(self, value: float) -> None: ...
            ''')

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse_python_code(str(path))

        export = model.PythonExport[0]
        self.assertEqual(
            [(attribute.Name, attribute.Parameter.Type.value) for attribute in export.Attribute],
            [("values", "Sequence")],
        )
        self.assertFalse(export.Attribute[0].ReadOnly)
        self.assertEqual([method.Name for method in export.Methode], ["update"])
        self.assertEqual(export.Attribute[0].Documentation.UserDocu, "Return the values.")

    def test_property_setter_requires_a_getter(self):
        source = textwrap.dedent("""
            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export
            class Example(PyObjectBase):
                @values.setter
                def values(self, value: int) -> None: ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "has a setter but no getter"):
                parse_python_code(str(path))

    def test_generated_headers_keep_property_accessor_declarations(self):
        expected = {
            "Matrix": ("Py::Sequence getA() const;", "void setA(Py::Sequence arg);"),
            "Placement": ("Py::Object getBase() const;", "void setBase(Py::Object arg);"),
            "Rotation": ("Py::Object getAxis() const;", "void setAxis(Py::Object arg);"),
        }

        for name, declarations in expected.items():
            with self.subTest(name=name), tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
                generate(str(SRC_DIR / "Base" / f"{name}.pyi"), temp_dir)
                header = (Path(temp_dir) / f"{name}Py.h").read_text(encoding="utf-8")
                for declaration in declarations:
                    self.assertIn(declaration, header)

                method_name = name if name != "Matrix" else "A"
                self.assertNotRegex(header, rf"PyObject\*\s+{method_name}\(")
                if name == "Rotation":
                    self.assertNotRegex(header, r"PyObject\*\s+__mul__\(")

    def test_hash_export_flag_generates_tp_hash_slot(self):
        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            generate(str(SRC_DIR / "Mod/Part/App/TopoShapeVertex.pyi"), temp_dir)
            header = (Path(temp_dir) / "TopoShapeVertexPy.h").read_text(encoding="utf-8")
            source = (Path(temp_dir) / "TopoShapeVertexPy.cpp").read_text(encoding="utf-8")

        self.assertIn("static Py_hash_t hash(PyObject *self);", header)
        self.assertIn(".tp_hash = Part::TopoShapeVertexPy::hash,", source)

    def test_classes_without_hash_flag_leave_tp_hash_unset(self):
        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            generate(str(SRC_DIR / "Base" / "Vector.pyi"), temp_dir)
            header = (Path(temp_dir) / "VectorPy.h").read_text(encoding="utf-8")
            source = (Path(temp_dir) / "VectorPy.cpp").read_text(encoding="utf-8")

        self.assertNotIn("Py_hash_t hash(", header)
        self.assertNotIn(".tp_hash", source)

    def test_feature_area_binding_keeps_cpp_work_plane_accessors(self):
        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            generate(str(SRC_DIR / "Mod/CAM/App/FeatureArea.pyi"), temp_dir)
            header = (Path(temp_dir) / "FeatureAreaPy.h").read_text(encoding="utf-8")

        self.assertIn("Py::Object getWorkPlane() const;", header)
        self.assertIn("void setWorkPlane(Py::Object arg);", header)

    def test_type_checking_attributes_do_not_generate_binding_accessors(self):
        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            generate(str(SRC_DIR / "App" / "GeoFeature.pyi"), temp_dir)
            header = (Path(temp_dir) / "GeoFeaturePy.h").read_text(encoding="utf-8")

        self.assertNotIn("Py::Object getPlacement() const;", header)
        self.assertNotIn("void setPlacement(Py::Object arg);", header)

    def test_overload_only_methods_keep_the_binding_implementation(self):
        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            generate(str(SRC_DIR / "Mod/Sketcher/App/SketchObject.pyi"), temp_dir)
            header = (Path(temp_dir) / "SketchObjectPy.h").read_text(encoding="utf-8")

        self.assertIn("PyObject*  setVirtualSpace(PyObject *args);", header)

    def test_overload_only_constructor_docs_are_merged_into_class_doc(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from typing import overload

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                \"\"\"Example class doc.\"\"\"

                @overload
                def __init__(self) -> None: ...

                @overload
                def __init__(self, value: int) -> None:
                    \"\"\"
                    Create example objects.
                    \"\"\"
                    ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse_python_code(str(path))

        export = model.PythonExport[0]
        self.assertTrue(export.Constructor)
        self.assertEqual([method.Name for method in export.Methode], [])
        self.assertIn("Example class doc.", export.Documentation.UserDocu)
        self.assertIn("Example()", export.Documentation.UserDocu)
        self.assertIn("Example(value)", export.Documentation.UserDocu)
        self.assertIn("Example(value: int) -> None", export.Documentation.UserDocu)
        self.assertIn("Create example objects.", export.Documentation.UserDocu)

    def test_existing_class_constructor_docs_are_not_duplicated(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from typing import overload

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                \"\"\"
                Example class doc.

                The following constructors are supported:

                Example()
                Empty constructor.

                Example(value)
                Value constructor.
                \"\"\"

                @overload
                def __init__(self) -> None: ...

                @overload
                def __init__(self, value: int) -> None: ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse_python_code(str(path))

        export = model.PythonExport[0]
        self.assertTrue(export.Constructor)
        user_doc = export.Documentation.UserDocu
        self.assertIn("The following constructors are supported:", user_doc)
        self.assertEqual(user_doc.count("Example()"), 1)
        self.assertEqual(user_doc.count("Example(value)"), 1)
        self.assertNotIn("--\n", user_doc)

    def test_plain_constructor_is_not_exported_as_method(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                def __init__(self) -> None: ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse_python_code(str(path))

        export = model.PythonExport[0]
        self.assertTrue(export.Constructor)
        self.assertEqual([method.Name for method in export.Methode], [])

    def test_constructor_is_not_inferred_without_init(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse_python_code(str(path))

        export = model.PythonExport[0]
        self.assertFalse(export.Constructor)

    def test_constructor_export_keyword_is_rejected(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export(Constructor=True)
            class Example(PyObjectBase):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")

            with self.assertRaisesRegex(ValueError, "define __init__"):
                parse_python_code(str(path))

    def test_father_include_is_inferred_from_same_directory_parent_pyi(self):
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export(Name="NativeParentPy")
            class Parent(PyObjectBase):
                ...
            """)
        child_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Parent import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            (app_dir / "Parent.pyi").write_text(parent_source, encoding="utf-8")
            child_path = app_dir / "Child.pyi"
            child_path.write_text(child_source, encoding="utf-8")

            model = parse_python_code(str(child_path))
            self.assertEqual(
                model.SourceDependencies,
                [(app_dir / "Parent.pyi").resolve().as_posix()],
            )

        export = model.PythonExport[0]
        self.assertEqual(export.Father, "NativeParentPy")
        self.assertEqual(export.FatherNamespace, Path(temp_dir).name)
        self.assertEqual(
            export.FatherInclude,
            f"Mod/{Path(temp_dir).name}/App/NativeParentPy.h",
        )

    def test_father_namespace_is_inferred_from_parent_pyi(self):
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export(Namespace="NativeParentNamespace")
            class Parent(PyObjectBase):
                ...
            """)
        child_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Parent import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            parent_path = app_dir / "Parent.pyi"
            parent_path.write_text(parent_source, encoding="utf-8")
            child_path = app_dir / "Child.pyi"
            child_path.write_text(child_source, encoding="utf-8")

            model = parse_python_code(str(child_path))
            self.assertEqual(
                model.SourceDependencies,
                [parent_path.resolve().as_posix()],
            )

        export = model.PythonExport[0]
        self.assertEqual(export.FatherNamespace, "NativeParentNamespace")

    def test_parent_inference_ignores_typing_stubs_in_tools(self):
        parent_source = textwrap.dedent("""
            from Base.PyObjectBase import PyObjectBase


            class Parent(PyObjectBase):
                ...
            """)
        child_source = textwrap.dedent("""
            from Base.Metadata import export
            from Elsewhere import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory() as temp_dir:
            source_root = Path(temp_dir) / "src"
            parent_path = source_root / "Mod" / "Other" / "App" / "Parent.pyi"
            stub_path = source_root / "Tools" / "typing" / "generated" / "stubs" / "Other.pyi"
            child_path = source_root / "Mod" / "Example" / "App" / "Child.pyi"
            for path, source in (
                (parent_path, parent_source),
                (stub_path, parent_source),
                (child_path, child_source),
            ):
                path.parent.mkdir(parents=True)
                path.write_text(source, encoding="utf-8")

            export = parse_python_code(str(child_path)).PythonExport[0]

        self.assertEqual(export.FatherNamespace, "Other")
        self.assertEqual(export.FatherInclude, "Mod/Other/App/ParentPy.h")

    def test_father_include_is_inferred_from_runtime_style_parent_import(self):
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.PyObjectBase import PyObjectBase


            class Parent(PyObjectBase):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            module_name = Path(temp_dir).name
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            (app_dir / "Parent.pyi").write_text(parent_source, encoding="utf-8")
            child_path = app_dir / "Child.pyi"
            child_path.write_text(
                textwrap.dedent(f"""
                    from __future__ import annotations

                    from Base.Metadata import export
                    from {module_name}.Parent import Parent


                    @export()
                    class Child(Parent):
                        ...
                    """),
                encoding="utf-8",
            )

            model = parse_python_code(str(child_path))
            self.assertEqual(
                model.SourceDependencies,
                [(app_dir / "Parent.pyi").resolve().as_posix()],
            )

        export = model.PythonExport[0]
        self.assertEqual(export.Father, "ParentPy")
        self.assertEqual(export.FatherInclude, f"Mod/{module_name}/App/ParentPy.h")

    def test_generation_writes_depfile_for_inferred_parent_pyi(self):
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.PyObjectBase import PyObjectBase


            class Parent(PyObjectBase):
                ...
            """)
        child_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Parent import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            parent_path = app_dir / "Parent.pyi"
            child_path = app_dir / "Child.pyi"
            output_dir = Path(temp_dir) / "generated"
            depfile = output_dir / "ChildPy.d"
            parent_path.write_text(parent_source, encoding="utf-8")
            child_path.write_text(child_source, encoding="utf-8")

            generate(str(child_path), str(output_dir), str(depfile))
            depfile_text = re.sub(r"\\(.)", r"\1", depfile.read_text(encoding="utf-8"))

        self.assertIn((output_dir / "ChildPy.h").resolve().as_posix(), depfile_text)
        self.assertIn((output_dir / "ChildPy.cpp").resolve().as_posix(), depfile_text)
        self.assertIn(child_path.resolve().as_posix(), depfile_text)
        self.assertIn(parent_path.resolve().as_posix(), depfile_text)

    def test_source_dependency_map_groups_dependencies_by_input(self):
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.PyObjectBase import PyObjectBase


            class Parent(PyObjectBase):
                ...
            """)
        child_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Parent import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            parent_path = app_dir / "Parent.pyi"
            first_child_path = app_dir / "FirstChild.pyi"
            second_child_path = app_dir / "SecondChild.pyi"
            parent_path.write_text(parent_source, encoding="utf-8")
            first_child_path.write_text(
                child_source.replace("Child", "FirstChild"), encoding="utf-8"
            )
            second_child_path.write_text(
                child_source.replace("Child", "SecondChild"), encoding="utf-8"
            )

            dependency_map = source_dependency_map([first_child_path, second_child_path])

        self.assertEqual(
            dependency_map,
            [
                {
                    "source": first_child_path.resolve().as_posix(),
                    "dependencies": [parent_path.resolve().as_posix()],
                },
                {
                    "source": second_child_path.resolve().as_posix(),
                    "dependencies": [parent_path.resolve().as_posix()],
                },
            ],
        )

    def test_annotated_vector_attributes_add_geometry_header_include(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from typing import Annotated

            from Base import Vector
            from Base.Metadata import cxx_type, export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                Position: Annotated[Vector, cxx_type("Vector")]
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            example_path = app_dir / "Example.pyi"
            output_dir = Path(temp_dir) / "generated"
            example_path.write_text(source, encoding="utf-8")

            model = parse_python_code(str(example_path))
            export = model.PythonExport[0]
            generate(str(example_path), str(output_dir))
            header_text = (output_dir / "ExamplePy.h").read_text(encoding="utf-8")

        self.assertEqual(export.FatherInclude, "Base/PyObjectBase.h")
        self.assertEqual(export.HeaderIncludes, ["Base/GeometryPyCXX.h"])
        self.assertIn("#include <Base/PyObjectBase.h>", header_text)
        self.assertIn("#include <Base/GeometryPyCXX.h>", header_text)
        self.assertIn("ExamplePy : public Base::PyObjectBase", header_text)

    def test_vector_attributes_remain_object_attributes_without_cxx_type(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            import Base
            from Base.Vector import Vector
            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                Position: Vector
                Direction: Base.Vector
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            example_path = app_dir / "Example.pyi"
            example_path.write_text(source, encoding="utf-8")
            export = parse_python_code(str(example_path)).PythonExport[0]

        self.assertEqual(export.HeaderIncludes, [])
        self.assertEqual(
            [attr.Parameter.Type for attr in export.Attribute],
            [ParameterType.OBJECT, ParameterType.OBJECT],
        )

    def test_include_is_inferred_from_pyi_path(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            module_name = Path(temp_dir).name
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            example_path = app_dir / "Example.pyi"
            output_dir = Path(temp_dir) / "generated"
            example_path.write_text(source, encoding="utf-8")

            model = parse_python_code(str(example_path))
            export = model.PythonExport[0]
            generate(str(example_path), str(output_dir))
            header_text = (output_dir / "ExamplePy.h").read_text(encoding="utf-8")

        self.assertEqual(export.Include, f"Mod/{module_name}/App/Example.h")
        self.assertIn(f"#include <Mod/{module_name}/App/Example.h>", header_text)

    def test_module_is_inferred_from_forward_slash_path(self):
        source = textwrap.dedent("""
            from Base.Metadata import export
            from PyObjectBase import PyObjectBase


            @export()
            class Example(PyObjectBase):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            module_name = Path(temp_dir).name
            example_path = Path(temp_dir) / "App" / "Example.pyi"
            example_path.parent.mkdir()
            example_path.write_text(source, encoding="utf-8")

            export = parse_python_code(example_path.as_posix()).PythonExport[0]

        self.assertEqual(export.ModuleName, module_name)
        self.assertEqual(export.Include, f"Mod/{module_name}/App/Example.h")

    def test_include_is_inherited_from_parent_pyi_when_child_header_is_missing(self):
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Parent(PyObjectBase):
                ...
            """)
        child_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Parent import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            module_name = Path(temp_dir).name
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            parent_path = app_dir / "Parent.pyi"
            parent_path.write_text(parent_source, encoding="utf-8")
            (app_dir / "Parent.h").write_text("", encoding="utf-8")
            child_path = app_dir / "Child.pyi"
            child_path.write_text(child_source, encoding="utf-8")

            model = parse_python_code(str(child_path))
            self.assertEqual(
                model.SourceDependencies,
                [parent_path.resolve().as_posix()],
            )

        export = model.PythonExport[0]
        self.assertEqual(export.Include, f"Mod/{module_name}/App/Parent.h")

    def test_include_inheritance_tracks_ancestor_pyi_dependencies(self):
        ancestor_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export()
            class Ancestor(PyObjectBase):
                ...
            """)
        parent_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Ancestor import Ancestor


            @export()
            class Parent(Ancestor):
                ...
            """)
        child_source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Parent import Parent


            @export()
            class Child(Parent):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            module_name = Path(temp_dir).name
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            ancestor_path = app_dir / "Ancestor.pyi"
            ancestor_path.write_text(ancestor_source, encoding="utf-8")
            (app_dir / "Ancestor.h").write_text("", encoding="utf-8")
            parent_path = app_dir / "Parent.pyi"
            parent_path.write_text(parent_source, encoding="utf-8")
            child_path = app_dir / "Child.pyi"
            child_path.write_text(child_source, encoding="utf-8")

            model = parse_python_code(str(child_path))
            self.assertEqual(
                model.SourceDependencies,
                [
                    parent_path.resolve().as_posix(),
                    ancestor_path.resolve().as_posix(),
                ],
            )

        export = model.PythonExport[0]
        self.assertEqual(export.Include, f"Mod/{module_name}/App/Ancestor.h")

    def test_twin_pointer_defaults_to_twin(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import export
            from Base.PyObjectBase import PyObjectBase


            @export(Twin="NativeTwin")
            class Example(PyObjectBase):
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse_python_code(str(path))

        export = model.PythonExport[0]
        self.assertEqual(export.Twin, "NativeTwin")
        self.assertEqual(export.TwinPointer, "NativeTwin")

    def test_module_stub_parses_to_python_module_export(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import bootstrap_export, module, no_args

            \"\"\"Example module doc.\"\"\"

            module(Name="Example", Namespace="TestBindings", Include="ExampleBinding.h")

            def ping(value: int, /, *, retry: bool = ...) -> object:
                \"\"\"
                Ping the module.
                \"\"\"
                ...

            @bootstrap_export
            @no_args
            def reset() -> None:
                \"\"\"
                Reset the module state.
                \"\"\"
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse(str(path))

        export = model.PythonModule[0]
        self.assertEqual(export.Name, "Example")
        self.assertEqual(export.Namespace, "TestBindings")
        self.assertEqual(export.Include, "ExampleBinding.h")
        self.assertEqual(export.ModuleName, Path(temp_dir).name)
        self.assertTrue(export.IsExplicitlyExported)
        self.assertEqual([method.Name for method in export.Method], ["ping", "reset"])
        self.assertTrue(export.Method[0].Keyword)
        self.assertTrue(export.Method[1].NoArgs)
        self.assertFalse(export.Method[0].Bootstrap)
        self.assertTrue(export.Method[1].Bootstrap)
        self.assertEqual([method.Name for method in export.BootstrapMethods], ["reset"])
        self.assertIn("Example module doc.", export.Documentation.UserDocu)
        self.assertIn("ping(value, /, *, retry=...)", export.Method[0].Documentation.UserDocu)
        self.assertIn("reset()", export.Method[1].Documentation.UserDocu)

    def test_module_stub_uses_filename_defaults_without_module_metadata(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            \"\"\"Example module doc.\"\"\"

            def ping() -> None:
                \"\"\"
                Ping the module.
                \"\"\"
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse(str(path))

        export = model.PythonModule[0]
        self.assertEqual(export.Name, "Example")
        self.assertEqual(export.Namespace, "Example")
        self.assertEqual(export.ModuleName, Path(temp_dir).name)
        self.assertFalse(export.IsExplicitlyExported)
        self.assertEqual([method.Name for method in export.Method], ["ping"])
        self.assertIn("Example module doc.", export.Documentation.UserDocu)

    def test_module_stub_allows_helper_classes_and_enums(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from enum import IntEnum
            from typing import Protocol

            class Mode(IntEnum):
                One = 1

            class Gate(Protocol):
                def allow(self, /) -> bool: ...

            def ping() -> None:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse(str(path))

        export = model.PythonModule[0]
        self.assertEqual([method.Name for method in export.Method], ["ping"])

    def test_module_stub_sanitizes_unsupported_text_signature_defaults(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from enum import Enum
            from Base.Metadata import module

            class Mode(str, Enum):
                Append = "append"

            module(Name="Example", Namespace="TestBindings", Include="ExampleBinding.h")

            def apply(mode: Mode = Mode.Append, value: object = object(), /) -> None:
                \"\"\"
                Apply one mode.
                \"\"\"
                ...
        """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            output_dir = Path(temp_dir) / "generated"
            output_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            generate(str(path), str(output_dir))

            module_cpp = (output_dir / "ExampleModulePy.cpp").read_text(encoding="utf-8")

        self.assertIn("apply(mode=..., value=..., /)", module_cpp)
        self.assertIn(
            "apply(mode: Mode=Mode.Append, value: object=object(), /) -> None", module_cpp
        )
        self.assertNotIn("apply(mode=Mode.Append", module_cpp)
        self.assertNotIn("apply(mode=..., value=object()", module_cpp)

    def test_source_module_stubs_generate_valid_text_signatures(self):
        module_paths = sorted(SRC_DIR.rglob("*.module.pyi"))
        self.assertGreater(len(module_paths), 0)

        failures = []
        with tempfile.TemporaryDirectory() as temp_dir:
            output_root = Path(temp_dir)
            for module_path in module_paths:
                relative_path = module_path.relative_to(SRC_DIR)
                output_dir = output_root / relative_path.parent / relative_path.name
                output_dir.mkdir(parents=True)

                generate(str(module_path), str(output_dir))

                generated_cpp_files = sorted(output_dir.glob("*ModulePy.cpp"))
                self.assertGreater(len(generated_cpp_files), 0, relative_path)
                for generated_cpp in generated_cpp_files:
                    failures.extend(
                        f"{relative_path}: {failure}"
                        for failure in _invalid_text_signatures(generated_cpp)
                    )

        self.assertEqual([], failures)

    def test_module_stub_rejects_bound_method_decorators(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            @staticmethod
            def ping() -> None:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            with self.assertRaisesRegex(
                ValueError,
                "Module-level function 'ping' cannot use bound-method decorators",
            ):
                parse(str(path))

    def test_module_stub_rejects_bootstrap_export_on_class_methods(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import bootstrap_export, export
            from Base.PyObjectBase import PyObjectBase


            @export
            class Example(PyObjectBase):
                @bootstrap_export
                def ping(self) -> None:
                    ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR) as temp_dir:
            path = Path(temp_dir) / "Example.pyi"
            path.write_text(source, encoding="utf-8")

            with self.assertRaisesRegex(
                ValueError, "Class method 'ping' cannot use bootstrap_export decorator"
            ):
                parse_python_code(str(path))

    def test_module_stub_supports_callback_backed_overloads(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from typing import overload

            from Base.Metadata import callback

            @callback("TestBindings::sListSchemas")
            @overload
            def listSchemas() -> tuple[str, ...]:
                \"\"\"Return all schemas.\"\"\"
                ...

            @overload
            def listSchemas(index: int, /) -> str:
                \"\"\"Return one schema.\"\"\"
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse(str(path))

        export = model.PythonModule[0]
        self.assertEqual([method.Name for method in export.Method], ["listSchemas"])
        self.assertEqual(export.Method[0].Callback, "TestBindings::sListSchemas")
        self.assertIn("listSchemas()", export.Method[0].Documentation.UserDocu)
        self.assertIn("listSchemas(index, /)", export.Method[0].Documentation.UserDocu)

    def test_module_stub_infers_callback_symbols_from_module_metadata(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import callback, module

            module(CallbackOwner="TestBindings", CallbackPrefix="s")

            def loadFile(path: str, /) -> None:
                ...

            @callback("TestBindings::sOpenDocument")
            def open(path: str, /) -> None:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")
            model = parse(str(path))

        export = model.PythonModule[0]
        self.assertEqual(export.Method[0].Callback, "TestBindings::sLoadFile")
        self.assertEqual(export.Method[1].Callback, "TestBindings::sOpenDocument")

    def test_module_stub_rejects_callback_prefix_without_owner(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import module

            module(CallbackPrefix="s")

            def ping() -> None:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            with self.assertRaisesRegex(ValueError, "CallbackPrefix requires CallbackOwner"):
                parse(str(path))

    def test_extension_module_stub_requires_module_class(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import module

            module(Runtime="ExtensionModule")

            def ping() -> None:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            with self.assertRaisesRegex(
                ValueError, "Runtime='ExtensionModule' requires ModuleClass"
            ):
                parse(str(path))

    def test_module_stub_generation_writes_generated_module_files(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import bootstrap_export, no_args

            \"\"\"Example module doc.\"\"\"

            def ping(value: int, /, *, retry: bool = ...) -> object:
                \"\"\"
                Ping the module.
                \"\"\"
                ...

            @bootstrap_export
            @no_args
            def reset() -> None:
                \"\"\"
                Reset the module state.
                \"\"\"
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            output_dir = Path(temp_dir) / "generated"
            output_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            generate(str(path), str(output_dir))

            header = (output_dir / "ExampleModulePy.h").read_text(encoding="utf-8")
            module_cpp = (output_dir / "ExampleModulePy.cpp").read_text(encoding="utf-8")
            module_imp_exists = (output_dir / "ExampleModulePyImp.cpp").exists()

        self.assertIn("#include <FCGlobal.h>", header)
        self.assertIn("class ExampleExport ExampleModulePy", header)
        self.assertIn("static const char* moduleDocumentation();", header)
        self.assertIn("static PyMethodDef BootstrapMethods[];", header)
        self.assertIn(
            "static PyObject* staticCallback_ping(PyObject* self, PyObject* args, PyObject* kwd);",
            header,
        )
        self.assertIn("static PyObject* ping(PyObject* args, PyObject* kwd);", header)
        self.assertIn("PyModule_AddFunctions(module, Methods)", module_cpp)
        self.assertIn('return "Example module doc.";', module_cpp)
        self.assertIn("return ExampleModulePy::ping(args, kwd);", module_cpp)
        self.assertIn("METH_VARARGS|METH_KEYWORDS", module_cpp)
        self.assertIn("METH_NOARGS", module_cpp)
        self.assertFalse(module_imp_exists)
        self.assertNotIn("PyExc_NotImplementedError", module_cpp)

        bootstrap_table = module_cpp.split(
            "PyMethodDef ExampleModulePy::BootstrapMethods[] = {", 1
        )[1]
        bootstrap_table = bootstrap_table.split("};", 1)[0]
        self.assertIn('{"reset"', bootstrap_table)
        self.assertNotIn('{"ping"', bootstrap_table)

    def test_module_stub_generation_uses_existing_callback_symbols(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from typing import overload

            from Base.Metadata import callback, module

            module(Include="ExampleBinding.h")

            @callback("TestBindings::sListSchemas")
            @overload
            def listSchemas() -> tuple[str, ...]:
                ...

            @overload
            def listSchemas(index: int, /) -> str:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            output_dir = Path(temp_dir) / "generated"
            output_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            generate(str(path), str(output_dir))

            header = (output_dir / "ExampleModulePy.h").read_text(encoding="utf-8")
            module_cpp = (output_dir / "ExampleModulePy.cpp").read_text(encoding="utf-8")
            module_imp_exists = (output_dir / "ExampleModulePyImp.cpp").exists()

        self.assertIn("TestBindings::sListSchemas", module_cpp)
        self.assertIn('#include "ExampleBinding.h"', module_cpp)
        self.assertNotIn("staticCallback_listSchemas", header)
        self.assertNotIn("staticCallback_listSchemas", module_cpp)
        self.assertFalse(module_imp_exists)

    def test_module_stub_generation_uses_inferred_callback_symbols(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import module

            module(Include="ExampleBinding.h", CallbackOwner="TestBindings", CallbackPrefix="s")

            def loadFile(path: str, /) -> None:
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            output_dir = Path(temp_dir) / "generated"
            output_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            generate(str(path), str(output_dir))

            header = (output_dir / "ExampleModulePy.h").read_text(encoding="utf-8")
            module_cpp = (output_dir / "ExampleModulePy.cpp").read_text(encoding="utf-8")
            module_imp_exists = (output_dir / "ExampleModulePyImp.cpp").exists()

        self.assertIn("TestBindings::sLoadFile", module_cpp)
        self.assertIn('#include "ExampleBinding.h"', module_cpp)
        self.assertNotIn("staticCallback_loadFile", header)
        self.assertNotIn("staticCallback_loadFile", module_cpp)
        self.assertFalse(module_imp_exists)

    def test_extension_module_stub_generation_writes_extension_helper_files(self):
        source = textwrap.dedent("""
            from __future__ import annotations

            from Base.Metadata import module

            \"\"\"Example helper module.\"\"\"

            module(
                Name="Example",
                Namespace="TestBindings",
                Include="ExampleBinding.h",
                Runtime="ExtensionModule",
                ModuleClass="ExampleBinding",
            )

            def ping(value: int, /) -> object:
                \"\"\"
                Ping the module.
                \"\"\"
                ...

            def reset() -> None:
                \"\"\"
                Reset the module state.
                \"\"\"
                ...
            """)

        with tempfile.TemporaryDirectory(dir=SRC_DIR / "Mod") as temp_dir:
            app_dir = Path(temp_dir) / "App"
            app_dir.mkdir()
            output_dir = Path(temp_dir) / "generated"
            output_dir.mkdir()
            path = app_dir / "Example.module.pyi"
            path.write_text(source, encoding="utf-8")

            generate(str(path), str(output_dir))

            header = (output_dir / "ExampleModulePy.h").read_text(encoding="utf-8")
            module_cpp = (output_dir / "ExampleModulePy.cpp").read_text(encoding="utf-8")
            module_imp_exists = (output_dir / "ExampleModulePyImp.cpp").exists()

        self.assertIn("static void initialize(ExampleBinding& module);", header)
        self.assertNotIn("PyMethodDef Methods[]", header)
        self.assertIn('#include "ExampleBinding.h"', module_cpp)
        self.assertIn("module.add_varargs_method(", module_cpp)
        self.assertIn("&ExampleBinding::ping", module_cpp)
        self.assertIn("&ExampleBinding::reset", module_cpp)
        self.assertIn("module.initialize(moduleDocumentation())", module_cpp)
        self.assertIn('return "Example helper module.";', module_cpp)
        self.assertFalse(module_imp_exists)


if __name__ == "__main__":
    unittest.main()
