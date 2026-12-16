"""Проверки обновления документации / Documentation update checks."""

from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from test_results import ROOT, categories, check_failures, unit_count
from update_metrics import TARGETS, render
from run_metrics import schema_aliases


class AliasTests(unittest.TestCase):
    def test_alias_cleanup(self):
        with tempfile.TemporaryDirectory() as temp:
            directory = Path(temp)
            originals = [directory / f"schZ012_{letter}.xsd" for letter in "abc"]
            for path in originals:
                path.touch()
            with self.assertRaises(RuntimeError):
                with schema_aliases(directory):
                    names = ("schZ012_A.xsd", "Schz012_b.xsd", "Schz012_C.xsd")
                    for name, original in zip(names, originals):
                        self.assertTrue((directory / name).samefile(original))
                    raise RuntimeError("runner")
            self.assertEqual(set(directory.iterdir()), set(originals))

    def test_existing_file(self):
        with tempfile.TemporaryDirectory() as temp:
            directory = Path(temp)
            (directory / "schZ012_a.xsd").touch()
            (directory / "schZ012_b.xsd").touch()
            alias = directory / "Schz012_b.xsd"
            if alias.exists():
                self.skipTest("Case-insensitive filesystem")
            alias.write_bytes(b"keep")
            with self.assertRaises(FileExistsError), schema_aliases(directory):
                self.fail("Existing file accepted")
            self.assertEqual(alias.read_bytes(), b"keep")
            self.assertFalse((directory / "schZ012_A.xsd").is_symlink())


class MetricsTests(unittest.TestCase):
    def setUp(self):
        self.report = (ROOT / "tests/xsts/xsts_report.md").read_text(encoding="utf-8")
        self.total, self.rows = categories(self.report, True)

    def test_unit_summary(self):
        line = "Итого: 123 тестов, пройдено 123, упало 0"
        self.assertEqual(unit_count(line), 123)
        for invalid in ("", line + "\n" + line, line.replace("упало 0", "упало 1")):
            with self.assertRaises(ValueError):
                unit_count(invalid)

    def test_failure_identity(self):
        report = "## Расхождения\n- `a/b/c` (schemaTest invalid; x.xsd)"
        rows = {"schemaTest invalid": (3, 1, 0, 0)}
        baseline = "a/b/c\tschemaTest\tinvalid\tvalid\tx.xsd\t-\tmessage\tdescription"
        check_failures(report, rows, baseline)
        for bad in (report.replace("a/b/c", "a/b/d"), report.replace("invalid", "valid"),
                    report.split("- ")[0], report + "\n- `a/b/c` (schemaTest invalid; x.xsd)"):
            with self.assertRaises(ValueError):
                check_failures(bad, rows, baseline)

    def test_incomplete_suite(self):
        with self.assertRaises(ValueError):
            categories(self.report.replace("% |", "0% |", 1), True)
        with self.assertRaises(ValueError):
            categories(self.report.replace("| schemaTest valid |", "| missing |", 1), True)
        with self.assertRaises(ValueError):
            check_failures("## Расхождения\n", {"instanceTest invalid": (1, 1, 0, 0)}, "")

    def test_render(self):
        results = (321, (2001, 0, 584), (900, 10, 40, 50), self.rows)
        for name in TARGETS:
            original = (ROOT / name).read_text(encoding="utf-8")
            updated = render(name, original, results)
            self.assertEqual(updated, render(name, updated, results))
            self.assertIn("98.9%" if ".en." in name else "98,9 %", updated)
            self.assertIn("90.0%" if ".en." in name else "90,0 %", updated)
            if name.startswith("README"):
                self.assertIn("321", updated)
            with self.assertRaises(ValueError):
                render(name, original.replace("<!-- metrics:", "<!-- missing:", 1), results)
