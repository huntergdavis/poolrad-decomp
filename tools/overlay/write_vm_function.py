#!/usr/bin/env python3
"""Prepare a per-function C lift and run its original-byte differential."""
import argparse
import itertools
import re
import subprocess
import sys

import check_checker_builds as registry
import checker_execution
import lift_unit_vm as lifter


def reserve_outputs(root, stem):
    """Reserve one unused set of source, header, manifest and checker names."""
    for index in itertools.count(1):
        name = stem if index == 1 else f"{stem}_{index}"
        paths = (
            root / "src/recovered" / f"{name}_cpu.c",
            root / "include/poolrad/recovered" / f"{name}_cpu.h",
            root / "docs/re" / f"vm_{name}_manifest.json",
            root / "tools/overlay" / f"{name}_cpu_audit.py",
        )
        reserved = []
        try:
            for path in paths:
                path.touch(exist_ok=False)
                reserved.append(path)
        except FileExistsError:
            for path in reserved:
                path.unlink()
            continue
        except OSError:
            for path in reserved:
                path.unlink()
            raise
        return name, paths


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("row", help="Canonical RES_ssss_oooo or OVL_ssss_oooo ID")
    parser.add_argument("--with-row", action="append", default=[],
                        help="Lift a game callee in the same C translation unit")
    parser.add_argument("--output-name", help="Name a fresh scaffold and its C registration symbol")
    args = parser.parse_args()
    if args.output_name and not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", args.output_name):
        parser.error("--output-name is used as a C identifier")
    root = lifter.ROOT
    row = args.row.upper()
    registered = registry.discover(root)
    if row in registered and not args.output_name:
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

    name, paths = reserve_outputs(root, args.output_name or row.lower())
    source, header, manifest, checker = paths
    try:
        lifter.lift_batch(ids, name, source, header, manifest, catalog=catalog)
        lifter.emit_row_checker(checker, [row], source, manifest, name)
    except Exception:
        for path in paths:
            path.unlink(missing_ok=True)
        raise
    print(f"Generated {source.relative_to(root)} and {checker.relative_to(root)}", flush=True)
    subprocess.run([sys.executable, str(checker)], cwd=root, check=True)


if __name__ == "__main__":
    main()
