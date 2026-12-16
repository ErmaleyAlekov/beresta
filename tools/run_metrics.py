"""Полный прогон для документации / Full run for documentation."""

import argparse
import os
from pathlib import Path
import subprocess

from test_results import ROOT, read_results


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
    command = [xsts / "bin" / ("xsts_runner" + suffix), "xmlschema2006-11-06", "--limitations",
               "known_limitations.txt", "--report", folder / "xsts_report.md"]
    status = subprocess.run(command, cwd=xsts).returncode
    if status not in (0, 1):
        raise SystemExit(f"Ошибка прогонщика / XSTS runner error: {status}")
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
