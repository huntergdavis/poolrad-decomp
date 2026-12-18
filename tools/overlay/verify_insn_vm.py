#!/usr/bin/env python3
"""Per-instruction state-injection differential for lift_unit_vm.py bodies (Unicorn 8086 vs pr_vm C).

verify_unicorn_vm.py runs a lifted function from its entry to its return and needs inputs that
reach every instruction and both outcomes of every conditional branch. This checker asks a
different question that needs no input search. For EVERY decoded instruction start of a row it
injects CPU states at that instruction, executes exactly one original instruction in Unicorn and
exactly one step of the committed lifted body in pr_vm, and compares:

  - all 13 16-bit registers, including the next CS:IP;
  - FLAGS under the row's flags_mask (one documented exception, see LIMITS);
  - every byte of the 1 MiB RAM image;
  - the ordered port events of IN and OUT, and the EGA model state they leave behind.

Conditional branches get DIRECTED states (all 32 CF/PF/ZF/SF/OF combinations; CX in 0/1/2 with
ZF both ways for LOOP*/JCXZ), so both outcomes of every branch are exercised by construction.

The committed body is compiled UNMODIFIED through tools/overlay/vm_insn_probe.h (read that
header for the two properties it adds). A row is PASS only if every start agrees on every state,
both outcomes of every conditional branch were observed, and no instruction was left unprobed.

LIMITS (stated, fail-closed where possible):
  - INT, INS/OUTS, HLT and IRET are not probed. A row containing one is INCOMPLETE, never PASS.
  - IN reads 0 on both sides (the harness convention of verify_unicorn_vm.py); no device input is modelled.
  - DS/ES/SS keep the trial world's fixed segments, so no step can reach the EGA aperture; the
    VRAM path of pr_bus is not exercised here.
  - OF is architecturally undefined after a shift/rotate whose count is above 1. It is masked for
    exactly those cases; the number of masked cases is reported.
  - When the original raises a divide error, only "the C side also reports a divide error" is
    checked, not the fault state.
  - A far CALL that lands on an overlay-manager EA stub is followed through that one JMP FAR,
    because the lifted call resolves through the stub in the same step.
  - A callee is compared at its entry only (target CS:IP and pushed return address). Its body is
    checked as its own row.
  - A state whose memory operand would span the 64 KiB offset boundary is redrawn, not compared:
    the 8086 (and pr_vm) wraps inside the segment there, while Unicorn reads on past it. An
    instruction whose operand always spans the boundary is reported as unprobed.
  - Injected states are random plus edge values. They are not a proof over all states.
"""

import argparse
import ctypes as ct
import hashlib
import json
import multiprocessing as mp
import os
from pathlib import Path
import random
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import lift_unit_vm as luv  # noqa: E402
import verify_unicorn_vm as vuv  # noqa: E402
import vm_build_cache as vbc  # noqa: E402
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UcError, UC_HOOK_INSN, UC_HOOK_INTR  # noqa: E402
import unicorn.x86_const as UX  # noqa: E402
from capstone import x86_const as CX  # noqa: E402

PROBE_HEADER = ROOT / "tools" / "overlay" / "vm_insn_probe.h"
RAM_SIZE = vuv.RAM_SIZE
CF, PF, AF, ZF, SF, DF, OF = 0x0001, 0x0004, 0x0010, 0x0040, 0x0080, 0x0400, 0x0800
ARITH_FLAGS = CF | PF | AF | ZF | SF | DF | OF
BASE_FLAGS = 0x0202  # IF=1 and the always-one bit; TF stays clear
EDGE_WORDS = (0x0000, 0x0001, 0x0002, 0x007F, 0x0080, 0x00FF, 0x0100, 0x7FFF, 0x8000, 0xFFFE, 0xFFFF)
STRING_STEMS = ("movs", "stos", "lods", "cmps", "scas")
SHIFT_MNEMONICS = ("shl", "sal", "shr", "sar", "rol", "ror", "rcl", "rcr")
LOOP_MNEMONICS = ("jcxz", "loop", "loope", "loopz", "loopne", "loopnz")
CALL_MNEMONICS = ("call", "lcall")
UNPROBED_MNEMONICS = ("int", "int3", "into", "insb", "insw", "outsb", "outsw", "hlt", "iret")
IO_EVENT_CAPACITY = 8
PR_VM_OK, PR_VM_ERR_BUDGET, PR_VM_ERR_UNMAPPED_CALL, PR_VM_ERR_DIV_ZERO = 0, 2, 3, 6
DEFAULT_SEED = 0x494E534E  # "INSN"
WRAP_REDRAW_LIMIT = 16
FAR_POINTER_MNEMONICS = ("les", "lds", "lcall", "ljmp")


def base_mnemonic(ins) -> str:
    """Capstone mnemonic without a REP/REPE/REPNE/LOCK prefix word."""
    parts = ins.mnemonic.split()
    return parts[-1] if parts else ins.mnemonic


def is_generated_body(text: str) -> bool:
    """A lift_unit_vm.py body file: every tick sits at the top of a `switch (pc)` dispatch loop."""
    ticks = text.count("pr_vm_tick(vm, 1u)")
    return ticks > 0 and ticks == text.count("switch (pc)")


def write_probe_wrappers(c_sources, target_sources, wrap_dir: Path):
    """Return the source list with each target body replaced by a wrapper that includes it unmodified."""
    out, wrapped, refused = [], [], []
    targets = {str(_resolve(s)) for s in target_sources}
    for idx, src in enumerate(c_sources):
        path = _resolve(src)
        if str(path) not in targets:
            out.append(src)
            continue
        if not is_generated_body(path.read_text()):
            refused.append(str(src))
            out.append(src)
            continue
        wrapper = wrap_dir / f"probe_{idx:04d}_{path.stem}.c"
        wrapper.write_text(
            '#include "poolrad/vm.h"\n'
            f'#include "{PROBE_HEADER.as_posix()}"\n'
            f'#include "{path.as_posix()}"\n'
        )
        out.append(str(wrapper))
        wrapped.append(str(src))
    return out, wrapped, refused


def _resolve(src) -> Path:
    p = Path(src)
    return p.resolve() if p.is_absolute() else (ROOT / p).resolve()


def shift_count(ins, cx: int):
    """Masked count of a shift/rotate, or None when the count operand is not CL or an immediate."""
    ops = ins.op_str.replace(" ", "").split(",")
    if len(ops) < 2:
        return 1
    if ops[-1] == "cl":
        return cx & 0x1F
    try:
        return int(ops[-1], 0) & 0x1F
    except ValueError:
        return None


def operand_crosses_wrap(ins, cpu) -> bool:
    """True when a memory operand of `ins` would span the 64 KiB offset boundary in state `cpu`.

    There the 8086, and pr_vm, wrap to offset 0 of the same segment; Unicorn keeps reading linearly.
    The two then disagree for a reason that is not a lifting error, so such a state is not usable.
    """
    mn = base_mnemonic(ins)

    def reg(reg_id):
        name = luv.R16.get(reg_id)
        return getattr(cpu, name) if name else 0

    for op in ins.operands:
        if op.type != CX.X86_OP_MEM:
            continue
        offset = (reg(op.mem.base) + reg(op.mem.index) + op.mem.disp) & 0xFFFF
        size = 4 if mn in FAR_POINTER_MNEMONICS else op.size
        if offset + size > 0x10000:
            return True
    if mn[:4] in STRING_STEMS:
        width = 2 if mn.endswith("w") else 1
        count = max(1, cpu.cx) if ins.mnemonic.startswith("rep") else 1
        for pointer in (cpu.si, cpu.di):
            if cpu.flags & DF:
                if pointer - width * (count - 1) < 0 or pointer + width > 0x10000:
                    return True
            elif pointer + width * count > 0x10000:
                return True
    if mn == "leave" and cpu.bp + 2 > 0x10000:
        return True
    return False


def directed_states(ins, is_branch: bool):
    """Deterministic overrides that drive both outcomes of a conditional branch."""
    if not is_branch:
        return []
    if base_mnemonic(ins) in LOOP_MNEMONICS:
        return [{"cx": cx, "flags": BASE_FLAGS | (ZF if zf else 0)} for cx in (0, 1, 2) for zf in (0, 1)]
    out = []
    for bits in range(32):
        flags = BASE_FLAGS
        for bit, flag in enumerate((CF, PF, ZF, SF, OF)):
            if bits & (1 << bit):
                flags |= flag
        out.append({"flags": flags})
    return out


class OriginalStepper:
    """One mapped 16-bit Unicorn instance that executes a single original instruction per case."""

    def __init__(self):
        self.uc = Uc(UC_ARCH_X86, UC_MODE_16)
        self.uc.mem_map(0, RAM_SIZE + 0x10000)
        self.interrupts = []
        self.dev_events = []  # [(kind, port, value, size)] in execution order
        self.uc.hook_add(UC_HOOK_INTR, self._on_interrupt)
        self.uc.hook_add(UC_HOOK_INSN, self._on_out, None, 1, 0, UX.UC_X86_INS_OUT)
        self.uc.hook_add(UC_HOOK_INSN, self._on_in, None, 1, 0, UX.UC_X86_INS_IN)

    def _on_interrupt(self, uc, intno, _data):
        self.interrupts.append(intno)
        uc.emu_stop()

    def _on_out(self, _uc, port, size, value, _data):
        masked = (value & 0xFF) if size == 1 else (value & 0xFFFF)
        self.dev_events.append((vuv.PR_VM_DEV_PORT_OUT, port & 0xFFFF, masked, size))

    def _on_in(self, _uc, port, size, _data):
        self.dev_events.append((vuv.PR_VM_DEV_PORT_IN, port & 0xFFFF, 0, size))
        return 0

    def step(self, cpu, ram_img: bytes, ins, is_string: bool, is_call: bool):
        """Returns (regs, flags, ram, fault, stub_followed, dev_events)."""
        uc = self.uc
        uc.mem_write(0, ram_img)
        uc.mem_write(RAM_SIZE, ram_img[:0x10000])
        for name, ucreg in vuv.UC_REGS:
            uc.reg_write(ucreg, getattr(cpu, name))
        uc.reg_write(UX.UC_X86_REG_EFLAGS, cpu.flags)
        start = (cpu.cs << 4) + ins.address
        self.interrupts.clear()
        self.dev_events.clear()
        fault = None
        stub_followed = False
        try:
            if is_string:
                # A REP string instruction is one instruction but many Unicorn steps: run to its end.
                uc.emu_start(start, start + ins.size, count=4096)
            else:
                uc.emu_start(start, 0xFFFFFFFF, count=1)
            if is_call and not self.interrupts:
                lin = (((uc.reg_read(UX.UC_X86_REG_CS) & 0xFFFF) << 4) + (uc.reg_read(UX.UC_X86_REG_IP) & 0xFFFF))
                if ram_img[lin & (RAM_SIZE - 1)] == 0xEA:
                    uc.emu_start(lin, 0xFFFFFFFF, count=1)
                    stub_followed = True
        except UcError as exc:
            fault = f"UcError({exc})"
        if self.interrupts:
            fault = f"INT {self.interrupts[0]:#04x}"
        regs = {name: uc.reg_read(ucreg) & 0xFFFF for name, ucreg in vuv.UC_REGS}
        flags = uc.reg_read(UX.UC_X86_REG_EFLAGS) & 0xFFFF
        ram = bytes(uc.mem_read(0, RAM_SIZE))
        if fault is None and base_mnemonic(ins) in ("div", "idiv") and regs["ip"] == ins.address:
            fault = "divide error (IP not advanced)"
        return regs, flags, ram, fault, stub_followed, list(self.dev_events)


def probe_function(fn_row, *, lib, stepper, loader, all_rows_by_addr, states, seed, world_fn=None):
    """Probe every decoded instruction start of one row. Returns a JSON-able summary dict."""
    if states < 1:
        raise ValueError("states must be at least 1")
    world_fn = world_fn or vuv.make_trial_world
    fid = fn_row["id"]
    cseg = int(fn_row["canonical_seg"], 16)
    off = int(fn_row["offset"], 16)
    flags_mask = int(fn_row.get("flags_mask", hex(vuv.RAW_FLAGS_MASK)), 16)
    span = loader.raw_function_bytes(fn_row)
    tail_stops = {0x00DF, 0x00E2} if fn_row.get("canonical_seg") == "0x0AF8" else None
    insns = luv.decode_cfg(span, off, external_tail_targets=tail_stops)
    if len(insns) != int(fn_row["instruction_count"]):
        raise AssertionError(f"{fid}: decoded instruction count {len(insns)} != manifest {fn_row['instruction_count']}")
    branch_map = vuv._extract_branch_map(insns)

    rng = random.Random(seed ^ int(hashlib.sha256(fid.encode()).hexdigest()[:8], 16))
    cpu0, ram0, ega0, bindings, _stop = world_fn(rng, loader, fn_row, 0, all_rows_by_addr, lib)
    ram_img = bytes(ram0)
    io_events = (vuv.PrIoEvent * IO_EVENT_CAPACITY)()
    io_trace = vuv.PrIoTrace()
    io_trace.events = io_events
    io_trace.capacity = IO_EVENT_CAPACITY
    bind_arr = (vuv.PrBinding * len(bindings))(*[vuv.PrBinding(a, b) for a, b in bindings])
    load_base = getattr(loader, "load_base", vuv.LOAD_BASE_PARAS)

    summary = {
        "id": fid, "instructions": len(insns), "starts_agree": 0, "starts_disagree": 0, "starts_unprobed": 0,
        "branch_outcomes_expected": 2 * len(branch_map), "branch_outcomes_seen": 0, "cases": 0,
        "cases_both_divide_fault": 0, "cases_of_masked": 0, "cases_stub_followed": 0, "states_redrawn_wrap": 0,
        "unprobed": [], "disagreements": [], "missing_branch_outcomes": [],
    }
    seen_outcomes = set()
    for ins in insns:
        mn = base_mnemonic(ins)
        if mn in UNPROBED_MNEMONICS:
            summary["starts_unprobed"] += 1
            summary["unprobed"].append(f"0x{ins.address:04X} {ins.mnemonic}")
            continue
        is_string = mn[:4] in STRING_STEMS
        is_call = mn in CALL_MNEMONICS
        is_rep = ins.mnemonic.startswith("rep")
        is_branch = ins.address in branch_map
        plans = directed_states(ins, is_branch) + [None] * states
        first_disagreement = None
        always_wraps = False
        executed_cases = 0
        for plan in plans:
            for _attempt in range(WRAP_REDRAW_LIMIT + 1):
                cpu = vuv.PrCpu()
                ct.memmove(ct.byref(cpu), ct.byref(cpu0), ct.sizeof(vuv.PrCpu))
                for reg in ("ax", "bx", "cx", "dx", "si", "di", "bp"):
                    setattr(cpu, reg, rng.choice(EDGE_WORDS) if rng.random() < 0.35 else rng.randrange(0x10000))
                if is_string or mn in LOOP_MNEMONICS:
                    cpu.cx = rng.choice((0, 1, 2, 3, 5))
                if mn in SHIFT_MNEMONICS and rng.random() < 0.7:
                    cpu.cx = (cpu.cx & 0xFF00) | rng.choice((0, 1, 2, 7, 8, 15, 16))
                cpu.sp = 0x7000 + 2 * rng.randrange(0x400)
                cpu.flags = BASE_FLAGS | (rng.randrange(0x10000) & ARITH_FLAGS)
                if plan:
                    for key, value in plan.items():
                        setattr(cpu, key, value)
                cpu.ip = ins.address
                if not operand_crosses_wrap(ins, cpu):
                    break
                summary["states_redrawn_wrap"] += 1
            else:
                always_wraps = True
                break

            u, u_flags, u_ram, u_fault, stub_followed, u_dev = stepper.step(cpu, ram_img, ins, is_string, is_call)
            executed_cases += 1
            summary["cases"] += 1
            summary["cases_stub_followed"] += int(stub_followed)
            iterations = ((cpu.cx - u["cx"]) & 0xFFFF) if is_rep else 1
            budget = 2 if is_call else (1 + iterations if is_string else 1)

            cpu_c = vuv.PrCpu()
            ct.memmove(ct.byref(cpu_c), ct.byref(cpu), ct.sizeof(vuv.PrCpu))
            ram_c = (ct.c_uint8 * RAM_SIZE).from_buffer_copy(ram_img)
            ega_c = vuv.PrEga()
            ct.memmove(ct.byref(ega_c), ct.byref(ega0), ct.sizeof(vuv.PrEga))
            callee_seg, callee_off = ct.c_uint16(0), ct.c_uint16(0)
            io_trace.count = io_trace.overflow = io_trace.in_count = io_trace.in_cursor = 0
            rc = lib.pr_vm_harness_exec(
                ct.c_uint16(cseg), ct.c_uint16(off), ct.c_uint16(load_base),
                bind_arr if bindings else None, ct.c_size_t(len(bindings)),
                ct.byref(cpu_c), ram_c, ct.byref(ega_c), ct.byref(io_trace), None,
                ct.c_uint64(budget), vuv.FALLBACK_FN(0), None, vuv.INT_SERVICE_FN(0), None,
                ct.byref(callee_seg), ct.byref(callee_off),
            )

            why = None
            case_mask = flags_mask
            if mn in SHIFT_MNEMONICS:
                count = shift_count(ins, cpu.cx)
                if count is None or count > 1:
                    case_mask &= ~OF & 0xFFFF
                    summary["cases_of_masked"] += 1
            if u_fault is not None:
                # Only DIV/IDIV may fault, and then the C side must report a divide error too.
                if mn in ("div", "idiv") and rc == PR_VM_ERR_DIV_ZERO:
                    summary["cases_both_divide_fault"] += 1
                else:
                    why = f"original faulted ({u_fault}) but C returned status {rc}"
            elif rc == PR_VM_ERR_DIV_ZERO:
                why = "C reported a divide error but the original did not fault"
            elif rc == PR_VM_ERR_UNMAPPED_CALL and not is_call:
                why = "C reported an unmapped call on a non-call instruction"
            elif rc not in (PR_VM_OK, PR_VM_ERR_BUDGET, PR_VM_ERR_UNMAPPED_CALL):
                why = f"C returned status {rc}"
            else:
                for name, _ in vuv.UC_REGS:
                    if getattr(cpu_c, name) != u[name]:
                        why = f"{name} C=0x{getattr(cpu_c, name):04X} original=0x{u[name]:04X}"
                        break
                if why is None and (cpu_c.flags & case_mask) != (u_flags & case_mask):
                    why = (f"FLAGS C=0x{cpu_c.flags:04X} original=0x{u_flags:04X} "
                           f"(differing bits 0x{(cpu_c.flags ^ u_flags) & case_mask:04X})")
                if why is None and bytes(ram_c) != u_ram:
                    idx = next(i for i in range(RAM_SIZE) if ram_c[i] != u_ram[i])
                    why = f"RAM differs first at 0x{idx:05X}: C=0x{ram_c[idx]:02X} original=0x{u_ram[idx]:02X}"
                if why is None:
                    c_dev = [(int(io_events[i].kind), int(io_events[i].addr), int(io_events[i].value), int(io_events[i].size))
                             for i in range(io_trace.count)]
                    if io_trace.overflow or c_dev != u_dev:
                        why = f"port events C={c_dev} original={u_dev}"
                if why is None:
                    # No step reaches the aperture, so the EGA model may change only through the original's port writes.
                    ega_ref = vuv.PrEga()
                    ct.memmove(ct.byref(ega_ref), ct.byref(ega0), ct.sizeof(vuv.PrEga))
                    for kind, port, value, size in u_dev:
                        if kind == vuv.PR_VM_DEV_PORT_OUT:
                            lib.pr_ega_out(ct.byref(ega_ref), ct.c_uint16(port), ct.c_uint16(value), ct.c_uint(size))
                    if bytes(ega_c) != bytes(ega_ref):
                        why = "EGA model state differs after the step"
            if why is not None:
                if first_disagreement is None:
                    first_disagreement = (
                        f"0x{ins.address:04X} {ins.mnemonic} {ins.op_str}".rstrip() + f": {why} "
                        f"[in ax={cpu.ax:04X} bx={cpu.bx:04X} cx={cpu.cx:04X} dx={cpu.dx:04X} "
                        f"si={cpu.si:04X} di={cpu.di:04X} bp={cpu.bp:04X} sp={cpu.sp:04X} flags={cpu.flags:04X}]"
                    )
            elif is_branch and u_fault is None:
                target, fall = branch_map[ins.address]
                if u["ip"] == target:
                    seen_outcomes.add((ins.address, True))
                if u["ip"] == fall:
                    seen_outcomes.add((ins.address, False))
        if always_wraps and first_disagreement is None:
            summary["starts_unprobed"] += 1
            summary["unprobed"].append(f"0x{ins.address:04X} {ins.mnemonic} (operand always spans the 64 KiB wrap)")
        elif first_disagreement is None and executed_cases == 0:
            summary["starts_unprobed"] += 1
            summary["unprobed"].append(f"0x{ins.address:04X} {ins.mnemonic} (no execution plan)")
        elif first_disagreement is None:
            summary["starts_agree"] += 1
        else:
            summary["starts_disagree"] += 1
            summary["disagreements"].append(first_disagreement)

    expected = {(pc, taken) for pc in branch_map for taken in (True, False)}
    summary["branch_outcomes_seen"] = len(seen_outcomes & expected)
    summary["missing_branch_outcomes"] = [
        f"0x{pc:04X}:{'taken' if taken else 'not-taken'}" for pc, taken in sorted(expected - seen_outcomes)
    ]
    if summary["starts_disagree"]:
        summary["status"] = "FAIL"
    elif summary["starts_unprobed"] or summary["missing_branch_outcomes"]:
        summary["status"] = "INCOMPLETE"
    else:
        summary["status"] = "PASS"
    return summary


def row_line(s: dict) -> str:
    return (
        f"INSN_ROW {s['id']} {s['status']} starts={s['starts_agree']}/{s['instructions']} "
        f"branch_outcomes={s['branch_outcomes_seen']}/{s['branch_outcomes_expected']} "
        f"unprobed={s['starts_unprobed']} cases={s['cases']}"
    )


_POOL_CTX = None
_POOL_STEPPER = None


def _pool_run(index):
    global _POOL_STEPPER
    ctx = _POOL_CTX
    if _POOL_STEPPER is None:
        _POOL_STEPPER = OriginalStepper()
    try:
        return index, probe_function(ctx["rows"][index], lib=ctx["lib"], stepper=_POOL_STEPPER, loader=ctx["loader"],
                                     all_rows_by_addr=ctx["all_rows_by_addr"], states=ctx["states"], seed=ctx["seed"],
                                     world_fn=ctx["world_fn"]), None
    except Exception as exc:  # noqa: BLE001 - UcError is not picklable; carry text across the pool
        return index, None, f"{type(exc).__name__}: {exc}"


def verify_manifest(manifest_paths, *, target_ids=None, states=6, seed=DEFAULT_SEED, workers=1, extra_sources=(),
                    obj_cache_dir=None, compile_jobs=None, loader=None, world_fn=None, out=sys.stdout):
    """Probe the target rows of the given manifests. Returns the full result dict; prints one line per row."""
    global _POOL_CTX
    if states < 1:
        raise ValueError("states must be at least 1")
    t0 = time.monotonic()
    manifests = [json.loads(Path(p).read_text()) for p in manifest_paths]
    c_sources, include_dirs = vuv._collect_manifest_sources(manifests, extra_sources)
    reg_syms = [m["register_symbol"] for m in manifests]
    # Default targets: every row of the LAST manifest (the batch); earlier manifests are its runtime.
    all_rows_by_addr, rows, row_manifest = {}, [], {}
    for m in manifests:
        for fn_row in m["functions"]:
            all_rows_by_addr[(int(fn_row["canonical_seg"], 16), int(fn_row["offset"], 16))] = fn_row
            selected = (m is manifests[-1]) if target_ids is None else (fn_row["id"] in target_ids)
            if selected:
                rows.append(fn_row)
                row_manifest[fn_row["id"]] = m
    if target_ids:
        missing = set(target_ids) - {r["id"] for r in all_rows_by_addr.values()}
        if missing:
            raise ValueError(f"target IDs absent from manifests: {sorted(missing)}")
    if not rows:
        raise ValueError("no target rows selected; refusing an empty PASS")

    target_sources = []
    for fn_row in rows:
        src = fn_row.get("c_source") or row_manifest[fn_row["id"]].get("c_source")
        if src not in target_sources:
            target_sources.append(src)

    with tempfile.TemporaryDirectory(prefix="insn-probe-", dir=os.environ.get("POOLRAD_INSN_PROBE_TMP")) as tmp:
        tmp_path = Path(tmp)
        probe_sources, wrapped, refused = write_probe_wrappers(c_sources, target_sources, tmp_path)
        if refused:
            raise ValueError("target source is not a lift_unit_vm.py dispatch body; refusing to probe: "
                             + ", ".join(refused))
        so_path = tmp_path / "libinsn_probe.so"
        vbc.build_shared_object(list(vuv.CORE_SOURCES) + probe_sources, so_path, root=ROOT,
                                include_dirs=include_dirs, cache_dir=obj_cache_dir, workers=compile_jobs)
        lib = vuv._bind_shared_library(so_path, reg_syms)
    build_s = time.monotonic() - t0

    loader = loader or vuv.MediaImageLoader()
    use_workers = max(1, min(int(workers or 1), os.cpu_count() or 1, 8, len(rows)))
    results = [None] * len(rows)
    errors = {}
    if use_workers == 1:
        stepper = OriginalStepper()
        for idx, fn_row in enumerate(rows):
            results[idx] = probe_function(fn_row, lib=lib, stepper=stepper, loader=loader,
                                          all_rows_by_addr=all_rows_by_addr, states=states, seed=seed, world_fn=world_fn)
    else:
        _POOL_CTX = {"rows": rows, "lib": lib, "loader": loader, "all_rows_by_addr": all_rows_by_addr,
                     "states": states, "seed": seed, "world_fn": world_fn}
        try:
            with mp.get_context("fork").Pool(use_workers) as pool:
                for idx, summary, err in pool.imap_unordered(_pool_run, range(len(rows))):
                    if err is not None:
                        errors[rows[idx]["id"]] = err
                    results[idx] = summary
        finally:
            _POOL_CTX = None
    if errors:
        raise RuntimeError("probe worker error(s): " + "; ".join(f"{k}: {v}" for k, v in sorted(errors.items())))

    totals = {"rows": len(results), "PASS": 0, "FAIL": 0, "INCOMPLETE": 0, "instructions": 0, "cases": 0,
              "starts_agree": 0, "starts_disagree": 0, "starts_unprobed": 0, "cases_of_masked": 0,
              "cases_both_divide_fault": 0, "states_redrawn_wrap": 0, "branch_outcomes_seen": 0,
              "branch_outcomes_expected": 0}
    for s in results:
        totals[s["status"]] += 1
        for key in ("instructions", "cases", "starts_agree", "starts_disagree", "starts_unprobed", "cases_of_masked",
                    "cases_both_divide_fault", "states_redrawn_wrap", "branch_outcomes_seen", "branch_outcomes_expected"):
            totals[key] += s[key]
        print(row_line(s), file=out)
        for text in s["disagreements"][:4]:
            print(f"  DISAGREE {s['id']} {text}", file=out)
        for text in s["unprobed"][:4]:
            print(f"  UNPROBED {s['id']} {text}", file=out)
        for text in s["missing_branch_outcomes"][:4]:
            print(f"  MISSING_OUTCOME {s['id']} {text}", file=out)
    return {"schema_version": 1, "seed": seed, "states": states, "workers": use_workers, "wrapped_sources": wrapped,
            "totals": totals, "rows": results, "build_seconds": round(build_s, 3),
            "total_seconds": round(time.monotonic() - t0, 3)}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--manifest", action="append", required=True, help="Manifest JSON file(s); list the RTL manifest first")
    parser.add_argument("--target-id", action="append", default=None,
                        help="Probe only these row IDs (default: every row of the last manifest)")
    parser.add_argument("--extra-source", action="append", default=[], help="Additional C source path(s)")
    parser.add_argument("--states", type=int, default=6, help="Random states per instruction, on top of the directed branch states")
    parser.add_argument("--seed", type=lambda x: int(x, 0), default=DEFAULT_SEED)
    parser.add_argument("--workers", type=int, default=1, help="Parallel probe processes (results do not depend on this)")
    parser.add_argument("--obj-cache", type=Path, default=None)
    parser.add_argument("--compile-jobs", type=int, default=None)
    parser.add_argument("--report-json", type=Path, default=None, help="Write the full per-row result, including timing")
    parser.add_argument("--allow-incomplete", action="store_true", help="Exit 0 when rows are INCOMPLETE (never when FAIL)")
    args = parser.parse_args(argv)
    if args.states < 1:
        parser.error("--states must be at least 1")

    res = verify_manifest(
        args.manifest, target_ids=set(args.target_id) if args.target_id else None, states=args.states, seed=args.seed,
        workers=args.workers, extra_sources=args.extra_source, obj_cache_dir=args.obj_cache, compile_jobs=args.compile_jobs,
    )
    if args.report_json is not None:
        args.report_json.write_text(json.dumps(res, indent=1, sort_keys=True) + "\n")
    t = res["totals"]
    verdict = "INSN_PROBE_OK" if t["FAIL"] == 0 and t["INCOMPLETE"] == 0 else "INSN_PROBE_NOT_OK"
    print(f"{verdict}: {t['PASS']} PASS, {t['FAIL']} FAIL, {t['INCOMPLETE']} INCOMPLETE of {t['rows']} rows; "
          f"{t['starts_agree']}/{t['instructions']} instruction starts agree; "
          f"{t['branch_outcomes_seen']}/{t['branch_outcomes_expected']} branch outcomes; {t['cases']} cases")
    if t["FAIL"]:
        return 1
    if t["INCOMPLETE"] and not args.allow_incomplete:
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
