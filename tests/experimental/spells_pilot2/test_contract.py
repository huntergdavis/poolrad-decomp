#!/usr/bin/env python3
"""Synthetic unit controls and fail-closed receipt probes; no game media needed."""
import argparse
from copy import deepcopy
import ctypes as C
import json
from pathlib import Path
import tempfile

from dos_bridge import Bridge, Cell, FIELD, Place, Ref, Refused, Request, encode
import gate
from services import use_carry


class Synthetic:
    INSTRUCTION_LIMIT = 20_000

    @staticmethod
    def linear(seg, off):
        return seg * 16 + (off & 0xffff)

    @staticmethod
    def entry(*_args):
        return bytearray(1 << 20), dict(ds=0x1000, ss=0x1000, cs=0xf000,
                                      sp=0x100, ax=0x1234, bp=0x5678), 0


def bridge():
    return Bridge(Synthetic, {"id": "OVL_0038_1399", "calls": []}, b"", {}, {})


def hook(b, field, ref, cell, write, index=0):
    return b._access(None, Place(Ref(ref), index, FIELD.index(field)), C.pointer(cell), write)


def checks():
    b = bridge()
    loc = (b.sp - 2) & 0xffff
    b.store(b.ss, loc, 4, encode(0x1250, 0x6352))
    b.pair_from(b.ss, loc, encode(0x1250, 0x1250))
    assert [b.fetch(b.ss, s, 2) for s in b.pending] == [0x1250, 0x1250], "offset sampled early"

    b = bridge()
    a = b.remember(encode(0x2000, 0x0010))
    alias = b.remember(encode(0x2001, 0))
    b.store(0x2001, 3, 2, 0x7621)
    saved, refreshed = Cell(), Cell()
    assert hook(b, "EFFECT_PAYLOAD", a, saved, False) and saved.byte == 0x21
    assert hook(b, "EFFECT_PAYLOAD", a, Cell(byte=0x58), True)
    assert hook(b, "EFFECT_PAYLOAD", alias, refreshed, False)
    assert (saved.byte, refreshed.byte, b.fetch(0x2001, 3, 2)) == (0x21, 0x58, 0x7658)
    before = bytes(b.ram)
    assert not hook(b, "EFFECT_PAYLOAD", a, Cell(byte=0xa1, word=1), True)
    assert b.error == "dirty data outside declared field width" and before == b.ram

    for field, ref, index, write in (("TREATMENT_FOUND", 0, 0, True),
                                      ("EFFECT_PAYLOAD", a, 1, True),
                                      ("EFFECT_PAYLOAD", a, 0, True)):
        b = bridge()  # a is deliberately unbound in the new bridge.
        before = bytes(b.ram)
        assert not hook(b, field, ref, Cell(byte=1), write, index)
        assert before == b.ram and b.error

    b = bridge()
    b.carry = Request(subject=Ref(a), key=8)
    try:
        use_carry(b, Request(subject=Ref(alias), key=8))
    except Refused as exc:
        assert "carried operands" in str(exc) and not b.steps
    else:
        raise AssertionError("wrong logical subject accepted")

    print("bridge negatives: ordered overlap, fresh alias gather, dirty byte, row/index/binding grants, wrong subject")


def reject(run, token):
    try:
        run()
    except (ValueError, FileNotFoundError) as exc:
        assert token in str(exc), (token, str(exc))
    else:
        raise AssertionError("negative accepted: " + token)


def receipt_controls(work, attempt, scratch):
    lock_raw = (work / "replay-lock.json").read_bytes()
    expected = gate.sha(lock_raw)
    good = gate.verify(work, attempt, expected)
    assert good["rows"] == 30 and good["masked_bytes"] == 0

    pin = json.loads(lock_raw)["rows"][0]
    folder = attempt / pin["id"]
    row, _, _ = gate.read_record(folder)
    kw = dict(nonce=row["nonce"], attempt=row["attempt"], input_seal=row["input_seal"],
              binary=row["typed_sha256"], lock_hash=expected, base=row["base"])
    gate.check_row(row, pin, **kw)
    for change, token in (
        ({"nonce": "0" * 32}, "stale"),
        ({"input_seal": "0" * 64}, "stale"),
        ({"masked_bytes": 1}, "mask"),
        ({"refused": 1}, "mask"),
        ({"typed_original": row["cases"] - 1}, "case"),
        ({"projection_boundaries": row["projection_boundaries"] - 1}, "incomplete projection"),
        ({"returning": sorted([0, *row["returning"][1:]])}, "address set mismatch"),
        ({"seen_helpers": [[0, 0], *row["seen_helpers"][1:]]}, "helper target set mismatch"),
    ):
        wrong = deepcopy(row)
        wrong.update(change)
        reject(lambda: gate.check_row(wrong, pin, **kw), token)

    with tempfile.TemporaryDirectory(prefix="pilot2-gate-", dir=scratch) as tmp:
        copy = Path(tmp) / pin["id"]
        copy.mkdir()
        blobs = {name: (folder / name).read_bytes() for name in
                 ("exit", "stderr", "time", "stdout", "result.jsonl")}
        for name, blob in blobs.items():
            (copy / name).write_bytes(blob)
        gate.read_record(copy)
        for name, replacement, token in (
            ("exit", b"1\n", "worker not successful"),
            ("stderr", b"worker refused\n", "worker stderr"),
            ("time", b"wall_seconds=0.00 peak_rss_kib=0 exit=0\n", "timing"),
            ("stdout", b"", "stdout disagrees"),
            ("result.jsonl", None, "result.jsonl"),
        ):
            p = copy / name
            if replacement is None:
                p.unlink()
            else:
                p.write_bytes(replacement)
            reject(lambda: gate.read_record(copy), token)
            p.write_bytes(blobs[name])

    reject(lambda: gate.verify(work, attempt, "0" * 64), "unexpected locked matrix")
    print("receipt negatives: stale run/input, masks/refusals, count, same-cardinality addresses/targets, worker exit/stderr/time/stdout/missing result, lock")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("tests require assertions")
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--work", type=Path)
    p.add_argument("--attempt", type=Path)
    p.add_argument("--scratch", type=Path)
    a = p.parse_args()
    checks()
    if a.attempt:
        if not (a.work and a.scratch):
            p.error("--attempt requires --work and --scratch")
        receipt_controls(a.work, a.attempt, a.scratch)
