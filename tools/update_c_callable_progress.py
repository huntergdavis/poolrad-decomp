#!/usr/bin/env python3
"""Apply an independently reviewed callable credit to the Desk manifest."""

import argparse
import json
from pathlib import Path

MANIFEST = Path(__file__).resolve().parents[1] / "docs/re/progress.json"


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        if key in result:
            raise ValueError(f"duplicate JSON key: {key}")
        result[key] = value
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--expected", type=int, required=True,
                        help="merged count from the PR's main base")
    parser.add_argument("--credit", type=int, required=True,
                        help="number of bounded callables approved for this PR")
    args = parser.parse_args()

    try:
        progress = json.loads(MANIFEST.read_text(encoding="utf-8"),
                              object_pairs_hook=unique_object)
    except (OSError, ValueError) as exc:
        parser.error(f"cannot read callable progress: {exc}")
    if not isinstance(progress, dict) or set(progress) != {
        "merged_c_callables", "locked_denominator"
    }:
        parser.error("invalid callable progress fields")
    current = progress["merged_c_callables"]
    denominator = progress["locked_denominator"]
    if (type(current) is not int or type(denominator) is not int
            or denominator != 813 or not 0 <= current <= denominator):
        parser.error("invalid callable progress manifest")
    if current != args.expected:
        parser.error(f"expected {args.expected} merged callables, found {current}")
    if not 1 <= args.credit <= denominator - current:
        parser.error("credit must be positive and fit within the locked denominator")

    progress["merged_c_callables"] = current + args.credit
    MANIFEST.write_text(json.dumps(progress, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
