#!/usr/bin/env python3
"""Private-input differential driver. Emits counts, hashes, and execution sites only."""
import argparse
import ctypes as C
import gc
from hashlib import sha256
import importlib
import json
from pathlib import Path
import subprocess
import sys
import time


def require(test, message):
    if not test:
        raise RuntimeError(message)


def git(repo, *args):
    return subprocess.check_output(["git", "-C", str(repo), "--no-optional-locks", *args])


def digest(data):
    return sha256(data).hexdigest()


def read_row(args, lock):
    rows = [x for x in lock["rows"] if x["id"] == args.row]
    require(len(rows) == 1, "missing or duplicate locked input")
    pin = rows[0]
    data = git(args.repo, "show", lock["base"] + ":" + pin["fixture"])
    require(digest(data) == pin["fixture_sha256"], "fixture hash changed")
    row = json.loads(data)
    require((row["id"], row["source"], row["symbol"]) ==
            (pin["id"], pin["path"], pin["symbol"]), "row binding changed")
    require(len(row["cases"]) == pin["cases"] and
            sum(x["stop"] is not None for x in row["cases"]) == pin["stops"],
            "case or stop seal changed")
    retained = (args.reference / pin["path"]).read_bytes()
    require(digest(retained) == pin["sha256"] and
            retained == git(args.repo, "show", lock["base"] + ":" + pin["path"]),
            "retained input changed")
    return row, pin


def calls_for(row):
    calls = {}
    for call in row["calls"]:
        require(not (set(call) & {"indirect", "near_true"}), "outside direct-call scope")
        key = call["seg"], call["off"]
        require(key not in calls and call["args"] >= 0 and call["args"] % 2 == 0,
                "invalid helper ABI declaration")
        calls[key] = call["args"]
    return calls


def retained_run(runner, row, case, image, model, calls):
    ram, regs, _ = runner.entry(row, image, case)
    memory = (C.c_uint8 * runner.RAM_SIZE).from_buffer(ram)
    state = runner.Cpu(**regs)
    events = []
    refused = []

    @runner.CALLBACK
    def callback(_user, seg, off, _mem, frame):
        try:
            key = seg, off
            require(key in calls, "retained called undeclared helper")
            now = {name: getattr(frame[0], name) for name in runner.REGS}
            events.append((seg, off, now, bytes(ram), "far", calls[key], 0))
            ordinal = len(events)
            if ordinal == case["stop"]:
                return 0
            require(ordinal <= 4096, "retained helper limit")
            now = dict(now)
            runner.stub(case, ordinal, ram, now, calls[key], "far")
            for name, value in now.items():
                setattr(frame[0], name, value)
            return 1
        except Exception as exc:
            refused.append(type(exc).__name__)
            return 0

    status = model(memory, len(ram), C.byref(state), callback, None)
    require(not refused, "retained callback refused")
    return status, events, {n: getattr(state, n) for n in runner.REGS}, bytes(ram)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--repo", type=Path, required=True)
    p.add_argument("--reference", type=Path, required=True)
    p.add_argument("--lock", type=Path, required=True)
    p.add_argument("--work", type=Path, required=True)
    p.add_argument("--row", required=True)
    p.add_argument("--attempt", required=True)
    p.add_argument("--nonce", required=True)
    p.add_argument("--input-seal", required=True)
    p.add_argument("--typed", type=Path, help="if absent, run independent references only")
    p.add_argument("--output", type=Path, required=True)
    args = p.parse_args()
    require(__debug__, "runner needs assertions enabled")
    start = time.monotonic()
    sys.path.insert(0, str(args.reference.resolve() / "tests/recovered"))
    runner = importlib.import_module("check_dos16_handlers")
    lock_blob = args.lock.read_bytes()
    lock = json.loads(lock_blob)
    require(git(args.repo, "rev-parse", lock["base"] + "^{tree}").decode().strip() == lock["tree"],
            "Git tree mismatch")
    row, pin = read_row(args, lock)
    image, stubs = runner.original(row)
    calls = calls_for(row)
    starts = set(runner.instruction_starts(row, image))
    listed = runner.dos16_unreachable.load_list(runner.CHECKER_ROWS)
    never = set(runner.never_run(row, listed.get(args.row)))
    model = runner.build([row], args.work)[args.row]
    typed = None
    if args.typed:
        from dos_bridge import Bridge, configure
        typed = C.CDLL(str(args.typed.resolve()))
        configure(typed, pin["entry"])

    checked = dict(retained_original=0, typed_retained=0, typed_original=0,
                   original_returns=0, retained_returns=0, typed_returns=0,
                   original_stops=0, retained_stops=0, typed_stops=0,
                   helper_boundaries=0, projection_boundaries=0,
                   pending_words=0, masked_bytes=0, refused=0)
    issues = []
    returned, stopped, seen_helpers = set(), set(), set()
    for number, case in enumerate(row["cases"]):
        # The Unicorn hook and retained ctypes callback both carry snapshots.
        gc.collect()
        ref = ori = None
        mode = 2 if case["stop"] is not None else 0
        try:
            seen = set()
            events, regs, memory = runner.run_original(row, image, stubs, case, seen)
            (stopped if mode == 2 else returned).update(seen)
            seen_helpers.update(e[:2] for e in events)
            checked["original_stops" if mode == 2 else "original_returns"] += 1
            checked["helper_boundaries"] += len(events)
            ori = mode, events, regs, memory
        except Exception as exc:
            issues.append([number, "original", type(exc).__name__])
        try:
            ref = retained_run(runner, row, case, image, model, calls)
            if ref[0] in (0, 2):
                checked["retained_stops" if ref[0] == 2 else "retained_returns"] += 1
            if ref == ori:
                checked["retained_original"] += 1
            elif ori is not None:
                issues.append([number, "retained/original", "full-state mismatch"])
        except Exception as exc:
            issues.append([number, "retained", type(exc).__name__])

        if typed is not None:
            try:
                bridge = Bridge(runner, row, image, case, calls)
                status = bridge.run(typed, pin["entry"])
                if status not in (0, 2):
                    checked["refused"] += 1
                    issues.append([number, "bridge", bridge.error or "unsupported"])
                    continue
                checked["typed_stops" if status == 2 else "typed_returns"] += 1
                checked["projection_boundaries"] += len(bridge.steps) + 1
                checked["pending_words"] += sum(len(x.pending) for x in bridge.steps)
                checked["masked_bytes"] += bridge.masked_bytes()
                for tag, other in (("typed_retained", ref), ("typed_original", ori)):
                    if other is not None:
                        mismatch = bridge.compare(status, other)
                        if mismatch:
                            issues.append([number, tag, mismatch])
                        else:
                            checked[tag] += 1
            except Exception as exc:
                issues.append([number, "bridge", type(exc).__name__])

    missing = starts - never - returned
    extra = returned - (starts - never)
    uncovered_stubs = set(calls) - seen_helpers
    if missing or extra or (stopped - starts) or (never - starts) or (stopped & never):
        issues.append([-1, "coverage", "returning or stopped address set mismatch"])
    if uncovered_stubs or (seen_helpers - set(calls)):
        issues.append([-1, "coverage", "helper target set mismatch"])
    if not checked["original_returns"]:
        issues.append([-1, "coverage", "no returning case"])

    result = dict(id=args.row, attempt=args.attempt, nonce=args.nonce, input_seal=args.input_seal,
                  base=lock["base"], fixture=pin["fixture_sha256"],
                  typed_sha256=digest(args.typed.read_bytes()) if typed is not None else None,
                  lock_sha256=digest(lock_blob), cases=len(row["cases"]), stops=pin["stops"],
                  decoded=sorted(starts), never=sorted(never), returning=sorted(returned),
                  stopped=sorted(stopped), seen_helpers=sorted(seen_helpers),
                  expected_helpers=sorted(calls), issues=issues,
                  seconds=round(time.monotonic() - start, 3), **checked)
    line = json.dumps(result, sort_keys=True, separators=(",", ":"))
    with args.output.open("x") as out:
        print(line, file=out, flush=True)
    print(line, flush=True)
    return int(bool(issues))


if __name__ == "__main__":
    raise SystemExit(main())
