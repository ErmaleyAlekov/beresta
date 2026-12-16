"""Проверка результатов прогонщиков / Validate test runner results."""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASELINE = ROOT / "tests/xsts_failing/failing_cases.tsv"


def unit_count(log):
    matches = re.findall(r"^Итого: (\d+) тестов, пройдено (\d+), упало (\d+)$", log, re.M)
    if len(matches) != 1:
        raise ValueError("Нет единственного итога / Expected one unit test summary")
    total, passed, failed = map(int, matches[0])
    if not total or passed != total or failed:
        raise ValueError("Модульные тесты не пройдены / Unit tests failed")
    return passed


def categories(report, xsts):
    section = report.split("## По категориям\n", 1)[1].split("\n## ", 1)[0]
    names = ({"schemaTest valid", "schemaTest invalid", "instanceTest valid", "instanceTest invalid"}
             if xsts else {"valid", "invalid", "error", "not-wf"})
    rows = {}
    for line in section.splitlines():
        if not line.startswith("| ") or line.startswith("| Группа "):
            continue
        name, *values, rate = [cell.strip() for cell in line.strip("|").split("|")]
        if name in rows or len(values) != (4 if xsts else 3):
            raise ValueError(line)
        rows[name] = tuple(map(int, values))
        if min(rows[name]) < 0 or not sum(rows[name][:2]):
            raise ValueError(line)
        if rate != f"{100 * rows[name][0] / sum(rows[name][:2]):.1f}%":
            raise ValueError(f"Неверный процент / Incorrect percentage: {line}")
    total = rows.pop("**Итого**")
    if set(rows) != names or total != tuple(map(sum, zip(*rows.values()))):
        raise ValueError("Ошибка суммирования / Inconsistent category totals")
    if sum(total) != (39420 if xsts else 2585) or (not xsts and total != (2001, 0, 584)):
        raise ValueError(f"Неожиданный состав набора / Unexpected suite coverage: {total}")
    return total, rows


def check_failures(report, rows, baseline):
    lines = [s.split("\t") for s in baseline.splitlines() if s and not s.startswith("#")]
    if any(len(fields) != 8 for fields in lines):
        raise ValueError("Ошибка TSV / Invalid failure list")
    expected = [tuple(fields[:3]) for fields in lines]
    section = report.split("## Расхождения\n", 1)[1].split("\n## ", 1)[0]
    actual = re.findall(r"^- `([^`]+)` \((\w+) (\w+);", section, re.M)
    for cases in (actual, expected):
        if len({case[0] for case in cases}) != len(cases):
            raise ValueError("Повтор ID / Duplicate XSTS ID")
    if set(actual) != set(expected):
        added = sorted(set(actual) - set(expected))
        removed = sorted(set(expected) - set(actual))
        raise ValueError(f"XSTS новые / added: {added}\nXSTS исчезли / removed: {removed}")
    for name, (_, failed, _, _) in rows.items():
        if sum(f"{kind} {state}" == name for _, kind, state in actual) != failed:
            raise ValueError(f"Число расхождений / Failure count: {name}")


def read_results(folder):
    units = unit_count((folder / "unit.log").read_text(encoding="utf-8-sig"))
    cts, _ = categories((folder / "conformance_report.md").read_text(encoding="utf-8"), False)
    report = (folder / "xsts_report.md").read_text(encoding="utf-8")
    total, rows = categories(report, True)
    check_failures(report, rows, BASELINE.read_text(encoding="utf-8-sig"))
    return units, cts, total, rows
