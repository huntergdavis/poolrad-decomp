#!/usr/bin/env python3
"""Prepare a per-function C lift and run its original-byte differential."""
import argparse
import subprocess
import sys

import check_checker_builds as registry
import checker_execution
import lift_unit_vm as lifter


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("row", help="Canonical RES_ssss_oooo or OVL_ssss_oooo ID")
    parser.add_argument("--with-row", action="append", default=[],
                        help="Lift a game callee in the same C translation unit")
    args = parser.parse_args()
    root = lifter.ROOT
    row = args.row.upper()
    registered = registry.discover(root)
    if row in registered:
        profiles = checker_execution.load_profiles(root)
        for checker in registered[row]:
            options = profiles.get(str(checker), {}).get("args", [])
            subprocess.run([sys.executable, str(root / checker), *options], cwd=root, check=True)
        return

    ids = list(dict.fromkeys([row] + [item.upper() for item in args.with_row]))
    catalog = lifter.load_binary_catalog()
    for fid in ids:
        if fid not in catalog["functions"]:
            parser.error(f"unknown ledger ID {fid}")

    name = row.lower()
    source = root / "src/recovered" / f"{name}_cpu.c"
    header = root / "include/poolrad/recovered" / f"{name}_cpu.h"
    manifest = root / "docs/re" / f"vm_{name}_manifest.json"
    checker = root / "tools/overlay" / f"{name}_cpu_audit.py"
    existing = [p for p in (source, header, manifest, checker) if p.exists()]
    if existing:
        parser.error(f"existing output at {existing[0]}; use lift_unit_vm.py to choose output paths")
    lifter.lift_batch(ids, name, source, header, manifest, catalog=catalog)
    lifter.emit_row_checker(checker, [row], source, manifest, name)
    subprocess.run([sys.executable, str(checker)], cwd=root, check=True)


if __name__ == "__main__":
    main()
