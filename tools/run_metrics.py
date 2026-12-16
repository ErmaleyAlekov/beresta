"""Полный прогон для документации / Full run for documentation."""

import argparse
from contextlib import ExitStack, contextmanager
import os
from pathlib import Path
import subprocess

from test_results import ROOT, read_results


@contextmanager
def schema_aliases(directory):
    """Временные имена из schZ012 / Temporary spellings used by schZ012."""
    with ExitStack() as cleanup:
        for letter, name in zip("abc", ("schZ012_A.xsd", "Schz012_b.xsd", "Schz012_C.xsd")):
            original = directory / f"schZ012_{letter}.xsd"
            alias = directory / name
            if not original.is_file():
                raise FileNotFoundError(original)
            if alias.exists():
                if not alias.samefile(original):
                    raise FileExistsError(alias)
                continue
            alias.symlink_to(original.name)
            cleanup.callback(alias.unlink)
            print(f"XSTS: {alias.name} -> {original.name}", flush=True)
        yield


def run_xsts(xsts, suffix, report):
    suite = "xmlschema2006-11-06"
    command = [xsts / "bin" / ("xsts_runner" + suffix), suite, "--limitations",
               "known_limitations.txt", "--report", report]
    with schema_aliases(xsts / suite / "msData/schema"):
        status = subprocess.run(command, cwd=xsts).returncode
    if status not in (0, 1):
        raise SystemExit(f"Ошибка прогонщика / XSTS runner error: {status}")
    note = (
        "Прогон tools/run_metrics.py учитывает требование schZ012 о совпадении имён без учёта регистра. "
        "Если имена различаются по регистру, как в CI на Linux, скрипт создаёт недостающие "
        "временные ссылки `schZ012_A.xsd`, `Schz012_b.xsd`, `Schz012_C.xsd` "
        "на `schZ012_a.xsd`, `schZ012_b.xsd`, `schZ012_c.xsd` соответственно. "
        "На Windows с обычными настройками эти имена совпадают без ссылок. "
        "[Исходный прогон Linux на 8eb8c7d](https://github.com/ErmaleyAlekov/beresta/actions/runs/49800700249) "
        "дал 27 расхождений, включая три ошибки загрузки schZ012.\n\n"
    )
    title, body = report.read_text(encoding="utf-8").split("\n\n", 1)
    report.write_text(title + "\n\n" + note + body, encoding="utf-8", newline="\n")
    return status


def run_metrics(folder, jobs):
    folder.mkdir(parents=True, exist_ok=False)
    make = ["make", f"-j{jobs}"]
    with (folder / "unit.log").open("wb") as log:
        subprocess.run([*make, "test"], cwd=ROOT, stdout=log, check=True)
    cts = ROOT / "tests/conformance"
    subprocess.run(make, cwd=cts, check=True)
    suffix = ".exe" if os.name == "nt" else ""
    subprocess.run([cts / "bin" / ("conformance_runner" + suffix), "xmlconf", "--report",
                    folder / "conformance_report.md"], cwd=cts, check=True)
    xsts = ROOT / "tests/xsts"
    subprocess.run(make, cwd=xsts, check=True)
    status = run_xsts(xsts, suffix, folder / "xsts_report.md")
    units, cts_result, total, _ = read_results(folder)
    if status != int(total[1] != 0):
        raise SystemExit("Код возврата противоречит отчёту / Inconsistent XSTS exit status")
    print(f"Unit: {units}, XML CTS: {cts_result}, XSTS: {total}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("folder", type=Path)
    parser.add_argument("-j", type=int, choices=range(1, 7), default=1)
    args = parser.parse_args()
    run_metrics(args.folder.resolve(), args.j)
