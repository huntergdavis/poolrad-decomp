import ctypes as C
import gc
import os
import struct
from pathlib import Path
import sys
from types import SimpleNamespace
from unittest.mock import patch

if not __debug__:
    raise SystemExit("assertions required")
root = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(root / "tools/overlay"))
out = Path(sys.argv[1]).resolve()
media = Path(os.environ.get("POOLRAD_DOS_DIR", root / "resources/DOS/POOLRAD"))
if media.parts[-3:] != ("resources", "DOS", "POOLRAD"):
    raise ValueError("expected resources/DOS/POOLRAD")

import ovl_0025_19db_cpu_audit as audit
import res0899_quit_0000_cpu_audit as image

portable = audit.U
typed = C.CDLL(str(out / "step.so"))
ref = audit.library(out)
host = portable.library(out)
typed.typed_step_cpu.argtypes = ref.pr_u25_move_19db_cpu.argtypes
typed.pr_ega_reset.argtypes = ref.pr_ega_reset.argtypes
typed.shim_u25_entry19.argtypes = host.shim_u25_entry19.argtypes
with patch.object(portable, "ROOT", media.parents[2]), patch.object(image, "ROOT", media.parents[2]):
    base, body, _ = audit.source()


def check_host(io, gate, pages, residue):
    expected = (C.c_uint8 * 5)(*io)
    status = host.shim_u25_entry19(expected, gate, pages, residue)
    got = typed.shim_u25_entry19(io, gate, pages, residue)
    assert status == got and bytes(expected) == bytes(io)
    return got


bridge = SimpleNamespace(pr_ega_reset=typed.pr_ega_reset, pr_u25_move_19db_cpu=typed.typed_step_cpu)
run_c = audit.run_c


def both(lib, state):
    expected = run_c(ref, state)
    got = run_c(lib, state)
    assert got[:4] == expected[:4] and bytes(got[4]) == bytes(expected[4]) and got[5] == expected[5], state[2]["name"]
    return got


run_host = portable.run
replayed = 0


def full_host_case(initial):
    # The portable audit checks DS and observes residue inside 047B.
    # Replay its exact entry state through the full CPU comparator too.
    global replayed
    if replayed % 10 == 0:
        gc.collect()
    ram = bytearray(initial)
    sp = portable.SP - 4
    struct.pack_into("<HH", ram, portable.phys(portable.SS, sp), *reversed(portable.RET))
    cpu = audit.Cpu(cs=audit.W, ip=audit.ENTRY, ds=portable.DS, es=portable.DS,
                    ss=portable.SS, sp=sp, bp=0x7777, flags=2)
    state = ram, cpu, dict(name=f"portable-{replayed}", budget=audit.BUDGET)
    stop, memory, *_ = audit.compare(state, body, bridge)
    result, residue = run_host(initial)
    assert stop == "RETURNED" and result == memory
    replayed += 1
    return result, residue


with patch.object(audit, "run_c", both):
    print("19DB CPU", audit.differential(base, body, bridge), flush=True)
    before = dict(audit.SPLIT_BY_RULE)
    with patch.object(audit, "RET", portable.RET), patch.object(portable, "run", full_host_case):
        stats = portable.differential(base, SimpleNamespace(shim_u25_entry19=check_host))
    assert stats["cases"] == replayed
    splits = {k: v - before[k] for k, v in audit.SPLIT_BY_RULE.items()}
    print("19DB portable original + CPU replay", stats, "declared splits", splits)
