#!/usr/bin/env python3
"""Write the progress table of README.md from build/GCNE7D/report.json.

    python3 tools/update_readme.py          # update README.md in place
    python3 tools/update_readme.py --check  # fail if it is out of date

Run `ninja` first. The numbers are the same ones `ninja progress` prints
(tools/project.py calculate_progress): matched code and functions from the
report, plus the functions of the equivalent units that only score partially.
"""

import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build/GCNE7D/report.json"
README = ROOT / "README.md"
CONFIGURE = ROOT / "configure.py"


def equivalent_units():
    """Unit paths marked Equivalent(...) in configure.py, without .cpp."""
    return {name.removesuffix(".cpp") for name in re.findall(
        r'Equivalent\(\s*"([^"]+)"', CONFIGURE.read_text())}


def measures(report):
    """(matched code, matched functions, functional code, functional
    functions, total code, total functions, complete units, total units)."""
    m = report["measures"]
    matched = int(m["matched_code"])
    functions = int(m["matched_functions"])
    code = matched
    equivalents = equivalent_units()
    for unit in report.get("units", []):
        if unit["name"].split("/", 1)[-1] not in equivalents:
            continue
        for function in unit.get("functions", []):
            if 0 < function.get("fuzzy_match_percent", 0) < 100:
                code += int(function["size"])
                functions += 1
    return (matched, int(m["matched_functions"]), code, functions,
            int(m["total_code"]), int(m["total_functions"]),
            int(m["complete_units"]), int(m["total_units"]))


def percent(part, total):
    return 100 * part / total if total else 0


def table(report):
    """{README row label: new value cell}."""
    matched, matched_functions, code, functions, total_code, total_functions, \
        complete, units = measures(report)
    return {
        "Code decompiled":
            f"**{percent(matched, total_code):.2f} %** "
            f"({matched:,} / {total_code:,} bytes)",
        "Functions matched": f"{matched_functions:,} / {total_functions:,}",
        "Matched or equivalent (`docs/EQUIVALENT.md`)":
            f"{percent(code, total_code):.2f} % ({functions:,} functions)",
        "Source units complete": f"{complete:,} / {units:,}",
    }


def update(text, values):
    lines = text.splitlines()
    for index, line in enumerate(lines):
        for label, value in values.items():
            if line.startswith(f"| {label} |"):
                lines[index] = f"| {label} | {value} |"
    return "\n".join(lines) + ("\n" if text.endswith("\n") else "")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--check", action="store_true",
                    help="exit 1 instead of writing when README.md is out of date")
    args = ap.parse_args()

    if not REPORT.is_file():
        sys.exit(f"{REPORT.relative_to(ROOT)} does not exist: run ninja first")
    old = README.read_text()
    new = update(old, table(json.loads(REPORT.read_text())))
    if new == old:
        print("README.md is up to date")
    elif args.check:
        sys.exit("README.md is out of date: run python3 tools/update_readme.py")
    else:
        README.write_text(new)
        print("README.md updated from build/GCNE7D/report.json")


if __name__ == "__main__":
    main()
