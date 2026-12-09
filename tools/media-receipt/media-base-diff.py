#!/usr/bin/env python3
"""Compare media receipt bases; a path pass alone does not authorize reuse."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys

SCRIPT = Path(__file__).resolve()
POLICY = SCRIPT.with_name("media-inputs.txt")
ROOT = SCRIPT.parents[2]


def git(*args):
    return subprocess.run(
        ["git", "--no-replace-objects", *args], cwd=ROOT,
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=True,
    ).stdout


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def parse_policy(raw):
    inputs, non_inputs = [], set()
    seen = set()
    for line in raw.decode("ascii").splitlines():
        if not line or line.startswith("#"):
            continue
        kind, path = line.split(" ")
        if (not re.fullmatch(r"[a-zA-Z0-9_./-]+", path)
                or any(part in ("", ".", "..") for part in path.rstrip("/").split("/"))
                or path in seen):
            raise ValueError(f"invalid or duplicate policy path {path!r}")
        seen.add(path)
        if kind == "input":
            inputs.append(path)
        elif kind == "non-input" and not path.endswith("/"):
            non_inputs.add(path)
        else:
            raise ValueError(f"invalid policy rule {line!r}")
    if "tools/" not in inputs:
        raise ValueError("policy must cover the tools, including itself")
    return inputs, non_inputs


def regular_at(commit, path):
    # A safe documentation path may not be added/deleted, change mode, point
    # to a symlink/submodule or have children in either commit.
    raw = git("ls-tree", "--full-tree", "-z", commit, "--", path)
    return bool(re.fullmatch(rb"100644 blob [0-9a-f]{40}\t" + re.escape(path.encode("ascii")) + rb"\0", raw))


def assess(old, new, result):
    for commit in (old, new):
        if not re.fullmatch(r"[0-9a-f]{40}", commit) or git("cat-file", "-t", commit) != b"commit\n":
            raise ValueError("both endpoints must be full commit IDs")
    git("merge-base", "--is-ancestor", old, new)
    raw = git("diff", "--name-only", "--no-renames", "--no-ext-diff",
              "--no-textconv", "--no-relative", "--ignore-submodules=none",
              "-z", f"{old}..{new}", "--")
    if raw and not raw.endswith(b"\0"):
        raise ValueError("Git diff was not NUL-terminated")
    paths = raw[:-1].decode("utf-8", "surrogateescape").split("\0") if raw else []
    result.update(diff_paths=paths, nul_diff_sha256=sha256(raw))
    policy = POLICY.read_bytes()
    inputs, non_inputs = parse_policy(policy)
    result["input_hits"] = [
        path for path in paths if any(path == rule or
                                      (rule.endswith("/") and path.startswith(rule))
                                      for rule in inputs)
    ]
    result["unclassified_or_nonregular"] = [
        path for path in paths if path not in result["input_hits"]
        and not (path in non_inputs and regular_at(old, path) and regular_at(new, path))
    ]
    for file, contents in ((SCRIPT, SCRIPT.read_bytes()), (POLICY, policy)):
        tracked = file.relative_to(ROOT).as_posix()
        result[f"{file.stem}_sha256"] = sha256(contents)
        for commit in (old, new):
            if not regular_at(commit, tracked) or git("show", f"{commit}:{tracked}") != contents:
                raise ValueError(f"checked-in {tracked} at {commit} does not match local policy")
    return not (result["input_hits"] or result["unclassified_or_nonregular"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("receipt_base")
    parser.add_argument("new_base")
    args = parser.parse_args()
    report = {"receipt_base": args.receipt_base, "new_base": args.new_base,
              "base_path_decision": "RERUN"}
    try:
        if assess(args.receipt_base, args.new_base, report):
            report["base_path_decision"] = "REUSE"
    except Exception as exc:
        # An unanticipated comparison failure must not look like a path pass.
        report["error"] = f"{type(exc).__name__}: {exc}"
    print(json.dumps(report, sort_keys=True))
    return 0 if report["base_path_decision"] == "REUSE" else 1


if __name__ == "__main__":
    sys.exit(main())
