#!/usr/bin/env python3
"""Fail-closed acceptance of a fresh serial 30-row typed matrix."""
import argparse
from datetime import datetime
from hashlib import sha256
import json
from pathlib import Path
import re


def need(ok, message):
    if not ok:
        raise ValueError(message)


def sha(blob):
    return sha256(blob).hexdigest()


def load_time(path):
    value = path.read_text().strip()
    need(re.fullmatch(r"\d{4}-\d\d-\d\dT\d\d:\d\d:\d\dZ", value), "invalid wall clock")
    return datetime.fromisoformat(value.replace("Z", "+00:00"))


def sorted_set(values, name):
    need(isinstance(values, list), name + " not a list")
    need(all(type(x) is int and 0 <= x <= 65535 for x in values), name + " address invalid")
    need(values == sorted(set(values)), name + " not an exact sorted set")
    return set(values)


def target_set(values):
    need(isinstance(values, list) and all(isinstance(x, list) and len(x) == 2 and
         all(type(n) is int and 0 <= n <= 65535 for n in x) for x in values), "invalid helper set")
    targets = list(map(tuple, values))
    need(targets == sorted(set(targets)), "duplicate or unsorted helper target")
    return set(targets)


def read_record(folder):
    need((folder / "exit").read_bytes() == b"0\n", folder.name + " worker not successful")
    need((folder / "stderr").read_bytes() == b"", folder.name + " worker stderr not empty")
    result = (folder / "result.jsonl").read_bytes()
    need(result == (folder / "stdout").read_bytes(), folder.name + " worker stdout disagrees")
    need(result.count(b"\n") == 1 and result.endswith(b"\n"), folder.name + " incomplete worker receipt")
    timing = (folder / "time").read_text()
    m = re.fullmatch(r"wall_seconds=(\d+\.\d+) peak_rss_kib=(\d+) exit=0\n", timing)
    need(m is not None and float(m[1]) > 0 and 0 < int(m[2]) <= 1900 * 1024,
         folder.name + " invalid worker timing or peak RSS")
    return json.loads(result), float(m[1]), int(m[2])


def verify_inputs(work, out):
    seal = (out / "inputs.before").read_bytes()
    need(seal == (out / "inputs.after").read_bytes(), "input seal changed during run")
    expected = {"matrix.sh", "replay-lock.json"} | {
        str(f.relative_to(work)) for folder in ("candidate", "reference")
        for f in (work / folder).rglob("*") if f.is_file()
    }
    names = set()
    for line in seal.decode().splitlines():
        m = re.fullmatch(r"([0-9a-f]{64})  (.+)", line)
        need(m is not None and m[2] in expected and m[2] not in names, "unsafe or unknown input in seal")
        f = work / m[2]
        need(not f.is_symlink() and sha(f.read_bytes()) == m[1], "stale input: " + m[2])
        names.add(m[2])
    need(names == expected, "input seal is incomplete")
    return sha(seal)


def check_guard(out, ids):
    lines = (out / "matrix.log").read_text().splitlines()
    labels = ["start", *ids, "done"]
    need(len(lines) == len(labels), "guard receipt missing or duplicated")
    peaks = []
    for label, line in zip(labels, lines, strict=True):
        date, verb, cap, swap, load, peak = line.split()
        need(verb == label and date.endswith("Z"), "guard row order or time mismatch")
        need(cap == "cap=1992294400" and swap == "swap=0", "host memory guard differs")
        need(re.fullmatch(r"load=\d+\.\d+", load) and float(load[5:]) < 14, "load beyond admission")
        need(re.fullmatch(r"peak=\d+", peak) and 0 < int(peak[5:]) <= 1992294400, "invalid cgroup peak")
        peaks.append(int(peak[5:]))
    need(peaks == sorted(peaks), "cgroup peak moved backward")
    return peaks[-1]


def check_row(r, pin, *, nonce, attempt, input_seal, lock_hash, binary, base):
    ident = pin["id"]
    expected = dict(id=ident, attempt=attempt, nonce=nonce, input_seal=input_seal,
                    lock_sha256=lock_hash, fixture=pin["fixture_sha256"],
                    typed_sha256=binary, base=base, issues=[])
    need(all(r.get(k) == v for k, v in expected.items()), ident + " stale or failed worker record")
    n, stops = pin["cases"], pin["stops"]
    counts = dict(cases=n, stops=stops, masked_bytes=0, refused=0,
                  typed_retained=n, typed_original=n, retained_original=n,
                  original_returns=n-stops, typed_returns=n-stops, retained_returns=n-stops,
                  original_stops=stops, typed_stops=stops, retained_stops=stops)
    need(all(type(r.get(k)) is int and r[k] == v for k, v in counts.items()), ident + " case/exit/mask accounting")
    for k in ("pending_words", "helper_boundaries", "projection_boundaries"):
        need(type(r.get(k)) is int and r[k] >= 0, ident + " invalid projection count")
    need(r["projection_boundaries"] == r["helper_boundaries"] + n, ident + " incomplete projection boundaries")
    decoded = sorted_set(r["decoded"], "decoded")
    never = sorted_set(r["never"], "never")
    stopped = sorted_set(r["stopped"], "stopped")
    returning = sorted_set(r["returning"], "returning")
    need(never <= decoded and returning == decoded - never and
         stopped <= decoded - never and bool(stopped) == bool(stops), ident + " returning/stopped address set mismatch")
    expected_helpers = target_set(r["expected_helpers"])
    need(target_set(r["seen_helpers"]) == expected_helpers and
         bool(expected_helpers) == bool(r["helper_boundaries"]), ident + " helper target set mismatch")


def verify(work, out, expected_lock):
    need((out / "matrix.exit").read_bytes() == b"0\n", "matrix not successful")
    start, end = [load_time(out / f"{k}.utc") for k in ("start", "end")]
    need(end > start, "nonpositive attempt duration")
    lock_blob = (work / "replay-lock.json").read_bytes()
    need(sha(lock_blob) == expected_lock, "unexpected locked matrix")
    lock = json.loads(lock_blob)
    pins = lock["rows"]
    ids = [p["id"] for p in pins]
    need(len(ids) == len(set(ids)) == 30 and
         sha(("\n".join(ids) + "\n").encode("ascii")) == lock["ids_sha256"], "locked ID set/order changed")
    need(sum(p["batch"] == "B1" for p in pins) == sum(p["batch"] == "B2" for p in pins) == 15,
         "locked batch mix changed")
    need({sub.name for sub in out.iterdir() if sub.is_dir()} == set(ids), "matrix row directories not exact")
    input_seal = verify_inputs(work, out)
    nonce = (out / "nonce").read_text().strip()
    need(re.fullmatch(r"[0-9a-f]{32}", nonce), "invalid attempt nonce")
    binary = sha((out / "typed.so").read_bytes())
    rows, seconds, rss = [], [], []
    for pin in pins:
        r, s, m = read_record(out / pin["id"])
        check_row(r, pin, nonce=nonce, attempt=out.name, input_seal=input_seal, binary=binary,
                  lock_hash=expected_lock, base=lock["base"])
        rows.append(r)
        seconds.append(s)
        rss.append(m)
    return {k: sum(r[k] for r in rows) for k in (
            "cases", "stops", "typed_retained", "typed_original", "retained_original",
            "helper_boundaries", "pending_words", "projection_boundaries", "masked_bytes", "refused")
            } | dict(rows=len(rows), cgroup_peak_bytes=check_guard(out, ids),
                     worker_peak_rss_kib=max(rss), worker_wall_seconds=round(sum(seconds), 2),
                     matrix_wall_seconds=(end-start).total_seconds(),
                     returning_starts=sum(len(r["returning"]) for r in rows),
                     stopped_starts=sum(len(r["stopped"]) for r in rows),
                     replay_lock_sha256=expected_lock, input_seal=input_seal, typed_sha256=binary)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--work", type=Path, required=True)
    p.add_argument("--attempt", type=Path, required=True)
    p.add_argument("--lock-sha256", required=True)
    a = p.parse_args()
    print(json.dumps(verify(a.work, a.attempt, a.lock_sha256), sort_keys=True))


if __name__ == "__main__":
    main()
