"""Обновление показателей тестов / Refresh documented test results."""

import argparse
import re
from pathlib import Path

from test_results import ROOT, read_results

TARGETS = {
    "README.md": ("units", "cts", "xsts"),
    "README.en.md": ("units", "cts", "xsts"),
    "docs/comparison.md": ("xsts",),
    "docs/comparison.en.md": ("xsts",),
    "site/index.html": ("cts", "cts-table", "xsts"),
    "tests/xsts/README.md": ("categories",),
}


def percent(passed, count, english=False):
    value = f"{100 * passed / count:.1f}"
    return value + "%" if english else value.replace(".", ",") + " %"


def table(rows, total):
    lines = ["| Категория | Прошло | Провал | Ограничение | Пропуск | Доля совпадений среди применимых |",
             "|---|---:|---:|---:|---:|---:|"]
    for name, values in [*sorted(rows.items(), reverse=True), ("**Итого**", total)]:
        cells = [f"{n:,}".replace(",", " ") for n in values]
        cells.append(percent(values[0], sum(values[:2])))
        if values == total:
            cells = [f"**{cell}**" for cell in cells]
        lines.append("| " + " | ".join([name, *cells]) + " |")
    p, f, l, s = [f"{n:,}".replace(",", " ") for n in total]
    lines.extend(["", f"- **{percent(total[0], sum(total[:2]))} применимых** = {p} / ({p} + {f}).",
                  f"- **{percent(total[0], sum(total))} всего набора** = {p} / ({p} + {f} + {l} + {s})."])
    return "\n\n" + "\n".join(lines) + "\n\n"


def snippets(results, english, html):
    units, (passed, _, skipped), total, rows = results
    rate = percent(total[0], sum(total[:2]), english)
    overall = percent(total[0], sum(total), english)
    separator = "," if english else " "
    p, f, l, s, applicable, count = [f"{n:,}".replace(",", separator)
                                     for n in (*total, sum(total[:2]), sum(total))]
    if english:
        summary = (f"**{rate} of applicable cases** ({p} of {applicable}) and "
                   f"**{overall} of all cases** ({p} of {count}). "
                   f"Mismatches — {f}, known limitations — {l}, skips — {s}.")
    else:
        summary = (f"**{rate} применимых** ({p} из {applicable}) и "
                   f"**{overall} всего набора** ({p} из {count}). "
                   f"Расхождения — {f}, известные ограничения — {l}, пропуски — {s}.")
    cts = f"{passed} of {passed + skipped}" if english else f"{passed} из {passed + skipped}"
    grouped = f"{passed:,}".replace(",", " ")
    detail = f"{grouped} из {grouped} применимых, пропущено {skipped}"
    return {"units": str(units), "cts": detail if html else cts, "cts-table": detail,
            "xsts": summary.replace("**", "") if html else summary, "categories": table(rows, total)}


def render(path, content, results):
    values = snippets(results, path.endswith(".en.md"), path.endswith(".html"))
    for name in TARGETS[path]:
        start, end = f"<!-- metrics:{name} -->", "<!-- /metrics -->"
        pattern = re.escape(start) + r"(?:(?!<!--).)*?" + re.escape(end)
        content, count = re.subn(pattern, start + values[name] + end, content, flags=re.S)
        if count != 1:
            raise ValueError(f"{path}: {name} — ожидался один блок / expected one block")
    return content


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    results = read_results(args.folder)
    print(f"Unit: {results[0]}, XML CTS: {results[1]}, XSTS: {results[2]}")
    files = {ROOT / name: render(name, (ROOT / name).read_text(encoding="utf-8"), results)
             for name in TARGETS}
    for suite in ("conformance", "xsts"):
        name = f"{suite}_report.md"
        files[ROOT / "tests" / suite / name] = (args.folder / name).read_text(encoding="utf-8")
    changed = [path for path, data in files.items() if data != path.read_text(encoding="utf-8")]
    for path in changed:
        print(path.relative_to(ROOT))
        if not args.check:
            path.write_text(files[path], encoding="utf-8", newline="\n")
    return int(args.check and bool(changed))


if __name__ == "__main__":
    raise SystemExit(main())
