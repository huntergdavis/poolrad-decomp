#!/usr/bin/env python3
"""CFG-guided multi-function 8086 -> pr_vm C11 lifter and opt-in Writer unit emitter.

Decodes reachable basic blocks from each function's entry point (cleanly
skipping inline Turbo Pascal CS string/constant pools after RETF), emits
canonical bus-aware pr_vm C functions with zero duplicate CPU structs and zero
inline flag bit-twiddling, propagates forwarded far-pointer stack slots across
callees, and outputs a JSON manifest (plus optional ready-to-run row checker)
for table-driven Unicorn differential verification.
"""

import argparse
import csv
import hashlib
import json
from pathlib import Path
import re
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from capstone import x86_const as X

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import overlay_inventory as oi  # noqa: E402
import resident_loader_map as rlm  # noqa: E402

R16 = {
    X.X86_REG_AX: "ax", X.X86_REG_BX: "bx", X.X86_REG_CX: "cx", X.X86_REG_DX: "dx",
    X.X86_REG_SI: "si", X.X86_REG_DI: "di", X.X86_REG_BP: "bp", X.X86_REG_SP: "sp",
}
R8 = {
    X.X86_REG_AL: "al", X.X86_REG_AH: "ah",
    X.X86_REG_BL: "bl", X.X86_REG_BH: "bh",
    X.X86_REG_CL: "cl", X.X86_REG_CH: "ch",
    X.X86_REG_DL: "dl", X.X86_REG_DH: "dh",
}
SEG = {
    X.X86_REG_ES: "es", X.X86_REG_CS: "cs",
    X.X86_REG_SS: "ss", X.X86_REG_DS: "ds",
}

JCC_MAP = {
    "je": "pr_cc_e", "jz": "pr_cc_e",
    "jne": "pr_cc_ne", "jnz": "pr_cc_ne",
    "jb": "pr_cc_b", "jnae": "pr_cc_b", "jc": "pr_cc_b",
    "jae": "pr_cc_ae", "jnb": "pr_cc_ae", "jnc": "pr_cc_ae",
    "jbe": "pr_cc_be", "jna": "pr_cc_be",
    "ja": "pr_cc_a", "jnbe": "pr_cc_a",
    "js": "pr_cc_s", "jns": "pr_cc_ns",
    "jo": "pr_cc_o", "jno": "pr_cc_no",
    "jp": "pr_cc_p", "jpe": "pr_cc_p",
    "jnp": "pr_cc_np", "jpo": "pr_cc_np",
    "jl": "pr_cc_l", "jnge": "pr_cc_l",
    "jge": "pr_cc_ge", "jnl": "pr_cc_ge",
    "jle": "pr_cc_le", "jng": "pr_cc_le",
    "jg": "pr_cc_g", "jnle": "pr_cc_g",
}


def load_binary_catalog(root=ROOT):
    start_path = root / "resources" / "DOS" / "POOLRAD" / "START.EXE"
    ovr_path = root / "resources" / "DOS" / "POOLRAD" / "GAME.OVR"
    start_bytes = start_path.read_bytes()
    ovr_bytes = ovr_path.read_bytes()
    start_sha = hashlib.sha256(start_bytes).hexdigest()
    ovr_sha = hashlib.sha256(ovr_bytes).hexdigest()
    if start_sha != rlm.START_SHA256 or ovr_sha != rlm.OVR_SHA256:
        raise ValueError("Media SHA-256 mismatch against pinned DOS v1.3 hashes")
    resident_image = bytes(rlm.unpack(start_bytes)[0])

    stub_map = {}
    for u in oi.find_units(start_bytes[rlm.HEADER_BYTES:], ovr_bytes):
        sseg = u["memory_segment"]
        tseg = u["stub_para"]
        for idx, raw_entry in enumerate(u["entries"]):
            stub_map[(sseg, 0x20 + 5 * idx)] = (tseg, raw_entry)

    ovl_rows = {}
    with (root / "docs" / "re" / "overlay_function_ledger.csv").open() as f:
        for r in csv.DictReader(f):
            uid = int(r["unit"], 16)
            off = int(r["offset"], 16)
            oid = f"OVL_{uid:04X}_{off:04X}"
            fo = int(r["ovr_offset"], 16) if r["ovr_offset"].startswith("0x") else int(r["ovr_offset"])
            bnd = int(r["bound"])
            ovl_rows[oid] = {
                "id": oid,
                "domain": "overlay",
                "seg": uid,
                "offset": off,
                "file_offset": fo,
                "bound_bytes": bnd,
                "span": ovr_bytes[fo:fo + bnd],
            }

    res_rows = {}
    res_csv = root / "docs" / "re" / "resident_callable_ledger.csv"
    if res_csv.exists():
        raw_res = list(csv.DictReader(res_csv.open()))
        img_offs = sorted({int(r["image_offset"], 16) for r in raw_res})
        for r in raw_res:
            rid = r["id"]
            m = re.match(r"^RES_([0-9A-F]{4})_([0-9A-F]{4})$", rid)
            if not m:
                continue
            seg = int(m.group(1), 16)
            off = int(m.group(2), 16)
            im_off = int(r["image_offset"], 16)
            idx = img_offs.index(im_off)
            next_off = img_offs[idx + 1] if idx + 1 < len(img_offs) else len(resident_image)
            bnd = max(1, next_off - im_off)
            res_rows[rid] = {
                "id": rid,
                "domain": "resident",
                "seg": seg,
                "offset": off,
                "file_offset": im_off,
                "bound_bytes": bnd,
                "span": resident_image[im_off:im_off + bnd],
            }

    return {
        "start_sha256": start_sha,
        "ovr_sha256": ovr_sha,
        "resident_image": resident_image,
        "ovr_bytes": ovr_bytes,
        "stub_map": stub_map,
        "functions": {**ovl_rows, **res_rows},
    }


def decode_cfg(span: bytes, entry_offset: int):
    """Recursive worklist CFG decoder from entry_offset within [entry_offset, entry_offset+len(span))."""
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    md.detail = True
    limit = entry_offset + len(span)
    work = [entry_offset]
    decoded = {}
    covered = {}

    while work:
        pc = work.pop()
        while entry_offset <= pc < limit and pc not in decoded:
            if pc in covered:
                raise ValueError(f"Overlapping instruction decode at 0x{pc:04X}")
            ins_list = list(md.disasm(span[pc - entry_offset:], pc, count=1))
            if not ins_list:
                raise ValueError(f"Failed to decode instruction at 0x{pc:04X}")
            ins = ins_list[0]
            if ins.address + ins.size > limit:
                raise ValueError(f"Instruction at 0x{pc:04X} crosses bound 0x{limit:04X}")
            for b in range(ins.address, ins.address + ins.size):
                if b in covered:
                    raise ValueError(f"Overlapping instruction body at 0x{b:04X}")
                covered[b] = ins.address
            decoded[pc] = ins

            mn = ins.mnemonic
            nxt = ins.address + ins.size
            if mn in ("retf", "ret", "iret"):
                break
            if mn == "jmp":
                op = ins.operands[0]
                if op.type != X.X86_OP_IMM:
                    raise ValueError(f"Indirect jmp at 0x{pc:04X}: {mn} {ins.op_str}")
                tgt = op.imm & 0xFFFF
                if not (entry_offset <= tgt < limit):
                    raise ValueError(f"Out-of-span jmp target 0x{tgt:04X} at 0x{pc:04X}")
                pc = tgt
                continue
            if mn in JCC_MAP or mn in ("jcxz", "loop", "loope", "loopz", "loopne", "loopnz"):
                tgt = ins.operands[0].imm & 0xFFFF
                if not (entry_offset <= tgt < limit):
                    raise ValueError(f"Out-of-span branch target 0x{tgt:04X} at 0x{pc:04X}")
                if tgt not in decoded:
                    work.append(tgt)
                pc = nxt
                continue
            pc = nxt

    ordered = [decoded[k] for k in sorted(decoded)]
    if not ordered:
        raise ValueError("Empty CFG")
    return ordered


def _detect_forwarded_bp_pushes(insns, has_bp_frame, has_near_ret):
    """Detect caller [BP+disp] or DS:[disp] words pushed immediately before a CALL/LCALL site.

    Returns a list of (target_seg_or_None, target_off, is_far_call, pushed_items)
    where pushed_items[0] is the LAST word pushed (closest to callee return addr).
    Each item is ('sp', sp_off), ('ds', ds_off), ('cs', 0), or None.
    """
    arg_floor = 4 if has_near_ret else 6
    sp_delta = 2
    sites = []
    recent_pushes = []
    for ins in insns:
        mn = ins.mnemonic
        ops = ins.operands
        if mn == "push":
            item = None
            if len(ops) == 1 and ops[0].type == X.X86_OP_REG and ops[0].reg == X.X86_REG_CS:
                item = ("cs", 0)
            elif len(ops) == 1 and ops[0].type == X.X86_OP_MEM:
                m = ops[0].mem
                if has_bp_frame and m.base == X.X86_REG_BP and m.index == X.X86_REG_INVALID and m.disp >= arg_floor:
                    item = ("sp", m.disp - sp_delta)
                elif m.base == X.X86_REG_INVALID and m.index == X.X86_REG_INVALID and m.segment in (X.X86_REG_INVALID, X.X86_REG_DS):
                    item = ("ds", m.disp & 0xFFFF)
            recent_pushes.append(item)
        elif mn == "pop":
            if recent_pushes:
                recent_pushes.pop()
        elif mn in ("call", "lcall"):
            is_far = (mn == "lcall")
            tseg, toff = None, None
            if not is_far and len(ops) == 1 and ops[0].type == X.X86_OP_IMM:
                toff = ops[0].imm & 0xFFFF
                if recent_pushes and recent_pushes[-1] == ("cs", 0):
                    is_far = True
                    recent_pushes = recent_pushes[:-1]
            elif is_far and len(ops) == 2 and ops[0].type == X.X86_OP_IMM and ops[1].type == X.X86_OP_IMM:
                tseg = ops[0].imm & 0xFFFF
                toff = ops[1].imm & 0xFFFF
            if toff is not None and recent_pushes:
                sites.append((tseg, toff, is_far, list(reversed(recent_pushes))))
            recent_pushes = []
        elif mn.startswith("j") or mn.startswith("loop") or mn in ("ret", "retf"):
            recent_pushes = []
    return sites


class CFunctionEmitter:
    def __init__(self, fn_meta: dict, instructions: list):
        self.meta = fn_meta
        self.insns = instructions
        self.entry = fn_meta["offset"]
        self.seg = fn_meta["seg"]
        self.fid = fn_meta["id"]
        self.c_name = f"pr_vm_body_{self.fid.lower()}"
        self.run_name = f"pr_vm_run_{self.fid.lower()}"
        self.calls = []
        self.retf_pops = set()

    def mem_addr(self, op):
        m = op.mem
        if m.segment != X.X86_REG_INVALID:
            seg_expr = f"vm->cpu.{SEG[m.segment]}"
        elif m.base == X.X86_REG_BP:
            seg_expr = "vm->cpu.ss"
        else:
            seg_expr = "vm->cpu.ds"
        parts = []
        if m.base != X.X86_REG_INVALID:
            parts.append(f"vm->cpu.{R16[m.base]}")
        if m.index != X.X86_REG_INVALID:
            parts.append(f"vm->cpu.{R16[m.index]}")
        if m.disp or not parts:
            parts.append(f"0x{m.disp & 0xFFFF:04X}u")
        off_expr = f"(uint16_t)({' + '.join(parts)})"
        return seg_expr, off_expr

    def read_op(self, op, size=None):
        sz = size or op.size
        if op.type == X.X86_OP_REG:
            if op.reg in R16:
                return f"vm->cpu.{R16[op.reg]}"
            if op.reg in R8:
                return f"pr_cpu_{R8[op.reg]}(&vm->cpu)"
            if op.reg in SEG:
                return f"vm->cpu.{SEG[op.reg]}"
            raise ValueError(f"Unsupported read reg {op.reg}")
        if op.type == X.X86_OP_IMM:
            mask = 0xFF if sz == 1 else 0xFFFF
            width = 2 if sz == 1 else 4
            return f"0x{op.imm & mask:0{width}X}u"
        if op.type == X.X86_OP_MEM:
            s, o = self.mem_addr(op)
            return f"pr_vm_rd8(vm, {s}, {o})" if sz == 1 else f"pr_vm_rd16(vm, {s}, {o})"
        raise ValueError(f"Unsupported operand type {op.type}")

    def write_op(self, op, expr, addr_cache=None):
        if op.type == X.X86_OP_REG:
            if op.reg in R16:
                return f"vm->cpu.{R16[op.reg]} = (uint16_t)({expr});"
            if op.reg in R8:
                return f"pr_cpu_set_{R8[op.reg]}(&vm->cpu, (uint8_t)({expr}));"
            if op.reg in SEG:
                return f"vm->cpu.{SEG[op.reg]} = (uint16_t)({expr});"
            raise ValueError(f"Unsupported write reg {op.reg}")
        if op.type == X.X86_OP_MEM:
            s, o = addr_cache if addr_cache else self.mem_addr(op)
            fn = "pr_vm_wr8" if op.size == 1 else "pr_vm_wr16"
            cast = "uint8_t" if op.size == 1 else "uint16_t"
            return f"{fn}(vm, {s}, {o}, ({cast})({expr}));"
        raise ValueError(f"Unsupported write operand {op.type}")

    def emit_rmw_binary(self, ins, helper8, helper16, discard=False):
        op0, op1 = ins.operands[0], ins.operands[1]
        fn = helper8 if op0.size == 1 else helper16
        rhs = self.read_op(op1, op0.size)
        if op0.type == X.X86_OP_MEM:
            s, o = self.mem_addr(op0)
            rd_fn = "pr_vm_rd8" if op0.size == 1 else "pr_vm_rd16"
            lines = [f"{{ uint16_t _s = {s}, _o = {o};"]
            if discard:
                lines.append(f"  {fn}(vm, {rd_fn}(vm, _s, _o), {rhs}); }}")
            else:
                lines.append("  " + self.write_op(op0, f"{fn}(vm, {rd_fn}(vm, _s, _o), {rhs})", ("_s", "_o")) + " }")
            return lines
        lhs = self.read_op(op0)
        if discard:
            return [f"{fn}(vm, {lhs}, {rhs});"]
        return [self.write_op(op0, f"{fn}(vm, {lhs}, {rhs})")]

    def seg_override_code(self, ins):
        for p in ins.prefix:
            if p == 0x26:
                return 0
            if p == 0x2E:
                return 1
            if p == 0x36:
                return 2
            if p == 0x3E:
                return 3
        return -1

    def emit_insn(self, ins):
        pc = ins.address
        nxt = (pc + ins.size) & 0xFFFF
        raw_mn = ins.mnemonic
        parts = raw_mn.split()
        rep_prefix = parts[0] if len(parts) > 1 and parts[0] in ("rep", "repe", "repz", "repne", "repnz") else None
        mn = parts[-1]
        ops = ins.operands
        b0 = ins.bytes[0]

        lines = [f"vm->cpu.ip = 0x{pc:04X}u;"]

        if b0 == 0x98 or mn == "cbw":
            lines.extend(["pr_vm_cbw(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines
        if b0 == 0x99 or mn == "cwd":
            lines.extend(["pr_vm_cwd(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn == "nop":
            lines.append(f"pc = 0x{nxt:04X}u; break;")
            return lines
        if mn == "cld":
            lines.extend(["pr_vm_cld(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines
        if mn == "std":
            lines.extend(["pr_vm_std(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines
        if mn == "clc":
            lines.extend(["pr_vm_clc(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines
        if mn == "stc":
            lines.extend(["pr_vm_stc(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines
        if mn == "cmc":
            lines.extend(["pr_vm_cmc(vm);", f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn == "mov":
            val = self.read_op(ops[1], ops[0].size)
            lines.extend([self.write_op(ops[0], val), f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn == "lea":
            _, o = self.mem_addr(ops[1])
            lines.extend([self.write_op(ops[0], o), f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn in ("les", "lds"):
            s, o = self.mem_addr(ops[1])
            fn = "pr_vm_les" if mn == "les" else "pr_vm_lds"
            lines.extend([self.write_op(ops[0], f"{fn}(vm, {s}, {o})"), f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn == "push":
            if ops[0].type == X.X86_OP_IMM:
                imm16 = ops[0].imm & 0xFFFF
                lines.append(f"pr_vm_push16(vm, 0x{imm16:04X}u);")
            else:
                lines.append(f"pr_vm_push16(vm, {self.read_op(ops[0], 2)});")
            lines.append(f"pc = 0x{nxt:04X}u; break;")
            return lines

        if mn == "pop":
            lines.extend(["{ uint16_t _v = pr_vm_pop16(vm); " + self.write_op(ops[0], "_v") + " }",
                          f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn == "xchg":
            t = "uint8_t" if ops[0].size == 1 else "uint16_t"
            lines.append(f"{{ {t} _a = {self.read_op(ops[0])}, _b = {self.read_op(ops[1])};")
            lines.append(f"  {self.write_op(ops[0], '_b')} {self.write_op(ops[1], '_a')} }}")
            lines.append(f"pc = 0x{nxt:04X}u; break;")
            return lines

        for op_mn, (h8, h16, disc) in {
            "add": ("pr_vm_add8", "pr_vm_add16", False),
            "adc": ("pr_vm_adc8", "pr_vm_adc16", False),
            "sub": ("pr_vm_sub8", "pr_vm_sub16", False),
            "sbb": ("pr_vm_sbb8", "pr_vm_sbb16", False),
            "cmp": ("pr_vm_cmp8", "pr_vm_cmp16", True),
            "and": ("pr_vm_and8", "pr_vm_and16", False),
            "or":  ("pr_vm_or8",  "pr_vm_or16",  False),
            "xor": ("pr_vm_xor8", "pr_vm_xor16", False),
            "test":("pr_vm_test8","pr_vm_test16",True),
        }.items():
            if mn == op_mn:
                lines.extend(self.emit_rmw_binary(ins, h8, h16, discard=disc))
                lines.append(f"pc = 0x{nxt:04X}u; break;")
                return lines

        for op_mn, (h8, h16) in {
            "inc": ("pr_vm_inc8", "pr_vm_inc16"),
            "dec": ("pr_vm_dec8", "pr_vm_dec16"),
            "neg": ("pr_vm_neg8", "pr_vm_neg16"),
        }.items():
            if mn == op_mn:
                op0 = ops[0]
                fn = h8 if op0.size == 1 else h16
                if op0.type == X.X86_OP_MEM:
                    s, o = self.mem_addr(op0)
                    rd = "pr_vm_rd8" if op0.size == 1 else "pr_vm_rd16"
                    lines.append(f"{{ uint16_t _s = {s}, _o = {o}; {self.write_op(op0, f'{fn}(vm, {rd}(vm, _s, _o))', ('_s', '_o'))} }}")
                else:
                    lines.append(self.write_op(op0, f"{fn}(vm, {self.read_op(op0)})"))
                lines.append(f"pc = 0x{nxt:04X}u; break;")
                return lines

        if mn == "not":
            op0 = ops[0]
            if op0.type == X.X86_OP_MEM:
                s, o = self.mem_addr(op0)
                rd = "pr_vm_rd8" if op0.size == 1 else "pr_vm_rd16"
                lines.append(f"{{ uint16_t _s = {s}, _o = {o}; {self.write_op(op0, f'~{rd}(vm, _s, _o)', ('_s', '_o'))} }}")
            else:
                lines.append(self.write_op(op0, f"~{self.read_op(op0)}"))
            lines.append(f"pc = 0x{nxt:04X}u; break;")
            return lines

        shift_map = {
            "shl": ("pr_vm_shl8", "pr_vm_shl16"),
            "sal": ("pr_vm_shl8", "pr_vm_shl16"),
            "shr": ("pr_vm_shr8", "pr_vm_shr16"),
            "sar": ("pr_vm_sar8", "pr_vm_sar16"),
            "rol": ("pr_vm_rol8", "pr_vm_rol16"),
            "ror": ("pr_vm_ror8", "pr_vm_ror16"),
            "rcl": ("pr_vm_rcl8", "pr_vm_rcl16"),
            "rcr": ("pr_vm_rcr8", "pr_vm_rcr16"),
        }
        if mn in shift_map:
            op0 = ops[0]
            cnt = self.read_op(ops[1], 1) if len(ops) > 1 else "1u"
            fn = shift_map[mn][0] if op0.size == 1 else shift_map[mn][1]
            if op0.type == X.X86_OP_MEM:
                s, o = self.mem_addr(op0)
                rd = "pr_vm_rd8" if op0.size == 1 else "pr_vm_rd16"
                lines.append(f"{{ uint16_t _s = {s}, _o = {o}; {self.write_op(op0, f'{fn}(vm, {rd}(vm, _s, _o), {cnt})', ('_s', '_o'))} }}")
            else:
                lines.append(self.write_op(op0, f"{fn}(vm, {self.read_op(op0)}, {cnt})"))
            lines.append(f"pc = 0x{nxt:04X}u; break;")
            return lines

        if mn == "mul":
            fn = "pr_vm_mul8" if ops[0].size == 1 else "pr_vm_mul16"
            lines.extend([f"{fn}(vm, {self.read_op(ops[0])});", f"pc = 0x{nxt:04X}u; break;"])
            return lines

        if mn == "imul":
            if len(ops) == 1:
                fn = "pr_vm_imul8" if ops[0].size == 1 else "pr_vm_imul16"
                lines.append(f"{fn}(vm, {self.read_op(ops[0])});")
            elif len(ops) == 2:
                lines.append(self.write_op(ops[0], f"pr_vm_imul16_3(vm, {self.read_op(ops[0], 2)}, (int16_t){self.read_op(ops[1], 2)})"))
            elif len(ops) == 3:
                lines.append(self.write_op(ops[0], f"pr_vm_imul16_3(vm, {self.read_op(ops[1], 2)}, (int16_t){self.read_op(ops[2], 2)})"))
            else:
                raise ValueError(f"Unsupported imul form at 0x{pc:04X}")
            lines.append(f"pc = 0x{nxt:04X}u; break;")
            return lines

        if mn in ("div", "idiv"):
            fn = f"pr_vm_{mn}{'8' if ops[0].size == 1 else '16'}"
            lines.extend([
                f"st = {fn}(vm, {self.read_op(ops[0])});",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines

        if mn in ("movsb", "movsw"):
            sz = 1 if mn == "movsb" else 2
            rep = 1 if rep_prefix else 0
            lines.extend([
                f"st = pr_vm_movs(vm, {sz}u, {self.seg_override_code(ins)}, {rep});",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines
        if mn in ("stosb", "stosw"):
            sz = 1 if mn == "stosb" else 2
            rep = 1 if rep_prefix else 0
            lines.extend([
                f"st = pr_vm_stos(vm, {sz}u, {rep});",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines
        if mn in ("lodsb", "lodsw"):
            sz = 1 if mn == "lodsb" else 2
            rep = 1 if rep_prefix else 0
            lines.extend([
                f"st = pr_vm_lods(vm, {sz}u, {self.seg_override_code(ins)}, {rep});",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines
        if mn in ("cmpsb", "cmpsw"):
            sz = 1 if mn == "cmpsb" else 2
            rm = 1 if rep_prefix in ("repe", "repz", "rep") else (2 if rep_prefix in ("repne", "repnz") else 0)
            lines.extend([
                f"st = pr_vm_cmps(vm, {sz}u, {self.seg_override_code(ins)}, {rm});",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines
        if mn in ("scasb", "scasw"):
            sz = 1 if mn == "scasb" else 2
            rm = 1 if rep_prefix in ("repe", "repz", "rep") else (2 if rep_prefix in ("repne", "repnz") else 0)
            lines.extend([
                f"st = pr_vm_scas(vm, {sz}u, {rm});",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines

        if mn == "out":
            port = self.read_op(ops[0], 2) if ops[0].size == 2 else self.read_op(ops[0], 1)
            val = self.read_op(ops[1])
            lines.extend([
                f"st = pr_vm_out(vm, {port}, {val}, {ops[1].size}u);",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines
        if mn == "in":
            port = self.read_op(ops[1], 2) if ops[1].size == 2 else self.read_op(ops[1], 1)
            lines.extend([
                "{ uint16_t _iv = 0u;",
                f"  st = pr_vm_in(vm, {port}, {ops[0].size}u, &_iv);",
                "  if (st != PR_VM_OK) return st;",
                f"  {self.write_op(ops[0], '_iv')} }}",
                f"pc = 0x{nxt:04X}u; break;",
            ])
            return lines

        if mn == "jmp":
            tgt = ops[0].imm & 0xFFFF
            lines.append(f"pc = 0x{tgt:04X}u; break;")
            return lines

        if mn in JCC_MAP:
            tgt = ops[0].imm & 0xFFFF
            cc = JCC_MAP[mn]
            lines.append(f"pc = {cc}(&vm->cpu) ? 0x{tgt:04X}u : 0x{nxt:04X}u; break;")
            return lines

        if mn == "jcxz":
            tgt = ops[0].imm & 0xFFFF
            lines.append(f"pc = (vm->cpu.cx == 0u) ? 0x{tgt:04X}u : 0x{nxt:04X}u; break;")
            return lines

        if mn in ("loop", "loope", "loopz", "loopne", "loopnz"):
            tgt = ops[0].imm & 0xFFFF
            lines.append("vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);")
            if mn == "loop":
                cond = "vm->cpu.cx != 0u"
            elif mn in ("loope", "loopz"):
                cond = "vm->cpu.cx != 0u && pr_cc_e(&vm->cpu)"
            else:
                cond = "vm->cpu.cx != 0u && pr_cc_ne(&vm->cpu)"
            lines.append(f"pc = ({cond}) ? 0x{tgt:04X}u : 0x{nxt:04X}u; break;")
            return lines

        if mn == "call":
            if ops[0].type == X.X86_OP_IMM:
                tgt = ops[0].imm & 0xFFFF
                self.calls.append({"kind": "near", "site": f"0x{pc:04X}", "target_seg": f"0x{self.seg:04X}", "target_off": f"0x{tgt:04X}"})
                lines.extend([
                    f"st = pr_vm_call_near(vm, 0x{nxt:04X}u, 0x{tgt:04X}u);",
                    "if (st != PR_VM_OK) return st;",
                    "pc = vm->cpu.ip; break;",
                ])
            else:
                tgt_expr = self.read_op(ops[0], 2)
                self.calls.append({"kind": "near_indirect", "site": f"0x{pc:04X}"})
                lines.extend([
                    f"st = pr_vm_call_near(vm, 0x{nxt:04X}u, {tgt_expr});",
                    "if (st != PR_VM_OK) return st;",
                    "pc = vm->cpu.ip; break;",
                ])
            return lines

        if mn == "lcall":
            if len(ops) == 2 and ops[0].type == X.X86_OP_IMM and ops[1].type == X.X86_OP_IMM:
                tseg = ops[0].imm & 0xFFFF
                toff = ops[1].imm & 0xFFFF
                self.calls.append({"kind": "far", "site": f"0x{pc:04X}", "target_seg": f"0x{tseg:04X}", "target_off": f"0x{toff:04X}"})
                lines.extend([
                    f"st = pr_vm_call_far(vm, 0x{nxt:04X}u, 0x{tseg:04X}u, 0x{toff:04X}u);",
                    "if (st != PR_VM_OK) return st;",
                    "pc = vm->cpu.ip; break;",
                ])
            elif len(ops) == 1 and ops[0].type == X.X86_OP_MEM:
                s, o = self.mem_addr(ops[0])
                self.calls.append({"kind": "far_indirect", "site": f"0x{pc:04X}"})
                lines.extend([
                    f"{{ uint16_t _ms = {s}, _mo = {o};",
                    "  uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);",
                    "  uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));",
                    f"  st = pr_vm_call_far_ptr(vm, 0x{nxt:04X}u, _tcs, _toff);",
                    "  if (st != PR_VM_OK) return st; }",
                    "pc = vm->cpu.ip; break;",
                ])
            else:
                raise ValueError(f"Unsupported lcall operand shape at 0x{pc:04X}: {ins.op_str}")
            return lines

        if mn == "retf":
            pop_b = (ops[0].imm & 0xFFFF) if ops else 0
            self.retf_pops.add(pop_b)
            lines.extend([f"pr_vm_retf(vm, 0x{pop_b:04X}u);", "return PR_VM_OK;"])
            return lines

        if mn == "ret":
            pop_b = (ops[0].imm & 0xFFFF) if ops else 0
            lines.extend([f"pr_vm_retn(vm, 0x{pop_b:04X}u);", "return PR_VM_OK;"])
            return lines

        raise ValueError(f"Unsupported instruction in {self.fid} at 0x{pc:04X}: {raw_mn} {ins.op_str} ({bytes(ins.bytes).hex()})")

    def emit_function(self, emit_bus_wrapper=False):
        max_end = max(i.address + i.size for i in self.insns)
        code_len = max_end - self.entry
        code_sha = hashlib.sha256(self.meta["span"][:code_len]).hexdigest()
        bound_sha = hashlib.sha256(self.meta["span"]).hexdigest()
        has_near_ret = any(i.mnemonic == "ret" for i in self.insns)
        has_bp_frame = (
            len(self.insns) >= 2
            and self.insns[0].mnemonic == "push"
            and self.insns[0].op_str == "bp"
        )
        far_ptr_sp_offsets = set()
        global_far_ptr_ds_offsets = set()
        has_undef_flags_op = False
        for ins in self.insns:
            if ins.mnemonic in ("mul", "imul", "div", "idiv", "shl", "sal", "shr", "sar"):
                has_undef_flags_op = True
            if ins.mnemonic in ("les", "lds") and len(ins.operands) == 2 and ins.operands[1].type == X.X86_OP_MEM:
                m = ins.operands[1].mem
                if has_bp_frame and m.base == X.X86_REG_BP and m.index == X.X86_REG_INVALID and m.disp >= (4 if has_near_ret else 6):
                    far_ptr_sp_offsets.add(m.disp - 2)
                elif not has_bp_frame and m.base == X.X86_REG_BX and m.index == X.X86_REG_INVALID and m.disp >= (2 if has_near_ret else 4):
                    far_ptr_sp_offsets.add(m.disp)
                elif m.base == X.X86_REG_INVALID and m.index == X.X86_REG_INVALID and m.segment in (X.X86_REG_INVALID, X.X86_REG_DS):
                    global_far_ptr_ds_offsets.add(m.disp & 0xFFFF)

        forwarded_sites = _detect_forwarded_bp_pushes(self.insns, has_bp_frame, has_near_ret)

        out = [
            f"/* {self.fid}: canonical_seg=0x{self.seg:04X} entry=0x{self.entry:04X} "
            f"reachable_end=0x{max_end:04X} ({code_len} code B, {self.meta['bound_bytes']} bound B) */",
            f"pr_vm_status {self.c_name}(pr_vm *vm)",
            "{",
            "    uint16_t pc;",
            "    pr_vm_status st;",
            "    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;",
            f"    pc = 0x{self.entry:04X}u;",
            "    for (;;) {",
            "        st = pr_vm_tick(vm, 1u);",
            "        if (st != PR_VM_OK) return st;",
            "        switch (pc) {",
        ]
        for ins in self.insns:
            out.append(f"        case 0x{ins.address:04X}u:")
            for ln in self.emit_insn(ins):
                out.append(f"            {ln}")
        out.extend([
            "        default:",
            "            vm->fault_cs = vm->cpu.cs;",
            "            vm->fault_ip = pc;",
            "            return PR_VM_ERR_CODE_GUARD;",
            "        }",
            "    }",
            "}",
            "",
        ])

        if emit_bus_wrapper:
            out.extend([
                f"pr_vm_status {self.run_name}(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)",
                "{",
                "    pr_vm vm;",
                "    pr_vm_status st;",
                "    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;",
                "    pr_vm_init(&vm, bus, step_budget);",
                "    vm.cpu = *cpu_inout;",
                "    vm.load_base = load_base;",
                f"    const pr_vm_seg_binding binding = {{ cpu_inout->cs, 0x{self.seg:04X}u }};",
                "    vm.seg_bindings = &binding;",
                "    vm.seg_binding_count = 1u;",
                f"    st = {self.c_name}(&vm);",
                "    *cpu_inout = vm.cpu;",
                "    return st;",
                "}",
                "",
            ])

        manifest_row = {
            "id": self.fid,
            "c_symbol": self.c_name,
            "domain": self.meta["domain"],
            "canonical_seg": f"0x{self.seg:04X}",
            "offset": f"0x{self.entry:04X}",
            "code_bytes": code_len,
            "bound_bytes": self.meta["bound_bytes"],
            "instruction_count": len(self.insns),
            "code_sha256": code_sha,
            "bound_sha256": bound_sha,
            "ret_kind": "near" if has_near_ret else "far",
            "retf_pop": sorted(self.retf_pops)[0] if len(self.retf_pops) == 1 else 0,
            "far_ptr_sp_offsets": sorted(far_ptr_sp_offsets),
            "global_far_ptr_ds_offsets": sorted(global_far_ptr_ds_offsets),
            "calls": self.calls,
            "_forwarded_sites": forwarded_sites,
            "_has_undef_flags_op": has_undef_flags_op,
        }
        if emit_bus_wrapper:
            manifest_row["run_symbol"] = self.run_name
        return "\n".join(out), manifest_row


def _propagate_far_ptr_slots(manifest_rows, stub_map, root=ROOT):
    """Fixed-point propagation of callee far_ptr_sp_offsets and undefined-flag ops back to callers."""
    known = {}
    undef_ops = {}
    rtl_manifest = root / "docs" / "re" / "vm_borland_rtl_manifest.json"
    if rtl_manifest.exists():
        rdoc = json.loads(rtl_manifest.read_text())
        for fn in rdoc.get("functions", []):
            key = (int(fn["canonical_seg"], 16), int(fn["offset"], 16))
            known[key] = set(fn.get("far_ptr_sp_offsets", []))
            undef_ops[key] = ("flags_mask" in fn)
    for m in manifest_rows:
        key = (int(m["canonical_seg"], 16), int(m["offset"], 16))
        known[key] = set(m["far_ptr_sp_offsets"])
        undef_ops[key] = bool(m.get("_has_undef_flags_op"))

    ds_globals = {
        (int(m["canonical_seg"], 16), int(m["offset"], 16)): set(m.get("global_far_ptr_ds_offsets", []))
        for m in manifest_rows
    }

    changed = True
    while changed:
        changed = False
        for m in manifest_rows:
            cseg = int(m["canonical_seg"], 16)
            mkey = (cseg, int(m["offset"], 16))
            cur = known[mkey]
            cur_ds = ds_globals[mkey]
            for c in m.get("calls", []):
                if "target_seg" in c and "target_off" in c:
                    ts, to = int(c["target_seg"], 16), int(c["target_off"], 16)
                    tk = stub_map.get((ts, to), (ts, to))
                    if undef_ops.get(tk) and not undef_ops[mkey]:
                        undef_ops[mkey] = True
                        changed = True
            for tseg_raw, toff, is_far, pushed in m.get("_forwarded_sites", []):
                tseg = cseg if tseg_raw is None else tseg_raw
                tkey = stub_map.get((tseg, toff), (tseg, toff))
                callee_fps = known.get(tkey, set())
                ret_words = 2 if is_far else 1
                for fp_off in callee_fps:
                    word_idx = (fp_off // 2) - ret_words
                    if 0 <= word_idx and word_idx + 1 < len(pushed):
                        lo_it = pushed[word_idx]
                        hi_it = pushed[word_idx + 1]
                        if lo_it and hi_it and lo_it[0] == "sp" and hi_it[0] == "sp" and hi_it[1] == lo_it[1] + 2:
                            if lo_it[1] not in cur:
                                cur.add(lo_it[1])
                                changed = True
                        elif lo_it and hi_it and lo_it[0] == "ds" and hi_it[0] == "ds" and hi_it[1] == lo_it[1] + 2:
                            if lo_it[1] not in cur_ds:
                                cur_ds.add(lo_it[1])
                                changed = True
    for m in manifest_rows:
        key = (int(m["canonical_seg"], 16), int(m["offset"], 16))
        m["far_ptr_sp_offsets"] = sorted(known[key])
        m["global_far_ptr_ds_offsets"] = sorted(ds_globals[key])
        m.pop("_forwarded_sites", None)
        m.pop("_has_undef_flags_op", None)


def emit_row_checker(checker_path: Path, ids, out_c: Path, out_manifest: Path, batch_name: str, needs_rtl: bool = True):
    rel_c = out_c.relative_to(ROOT).as_posix()
    rel_m = out_manifest.relative_to(ROOT).as_posix()
    rows_tuple = ", ".join(f'"{i}"' for i in ids) + ("," if len(ids) == 1 else "")
    sources = [
        '    "src/vm/pr_vm.c",',
        '    "src/vm/pr_vm_harness.c",',
    ]
    if needs_rtl:
        sources.append('    "src/vm/pr_borland_rtl.c",')
    sources.extend([
        '    "src/recovered/memory_bus.c",',
        '    "src/recovered/ega_hw.c",',
        f'    "{rel_c}",',
    ])
    manifests = []
    if needs_rtl:
        manifests.append('            ROOT / "docs/re/vm_borland_rtl_manifest.json",')
    manifests.append(f'            ROOT / "{rel_m}",')

    code = "\n".join([
        "#!/usr/bin/env python3",
        f'"""Unicorn 8086 through-return differential checker for {", ".join(ids)}."""',
        "",
        "import argparse",
        "import ctypes as ct",
        "from pathlib import Path",
        "import subprocess",
        "import sys",
        "import tempfile",
        "",
        "# NOT_A_ROW_CHECKER: standalone Writer development fixture; no strict row is registered.",
        f"FIXTURE_ROWS = ({rows_tuple})",
        "ROOT = Path(__file__).resolve().parents[2]",
        "SOURCES = (",
        *sources,
        ")",
        "",
        "",
        "def compile_and_bind():",
        "    with tempfile.TemporaryDirectory() as tmp:",
        "        so_path = Path(tmp) / \"libchecker_vm.so\"",
        "        subprocess.run(",
        "            [",
        '                "gcc", "-std=c11", "-O2", "-fPIC", "-shared",',
        '                "-Wall", "-Wextra", "-Werror",',
        '                "-I", str(ROOT / "include"),',
        "                *[str(ROOT / s) for s in SOURCES],",
        '                "-o", str(so_path),',
        "            ],",
        "            check=True,",
        "        )",
        "        lib = ct.CDLL(str(so_path))",
        *(['        getattr(lib, "pr_borland_rtl_register_all")'] if needs_rtl else []),
        f'        getattr(lib, "pr_vm_register_{batch_name}")',
        '        getattr(lib, "pr_vm_harness_exec")',
        "",
        "",
        "def main():",
        "    parser = argparse.ArgumentParser(description=__doc__)",
        '    parser.add_argument("--compile-only", action="store_true")',
        '    parser.add_argument("--unicorn", action="store_true", help="Accepted for house profile compatibility")',
        '    parser.add_argument("--trials", type=int, default=16)',
        '    parser.add_argument("--require-full-coverage", action="store_true")',
        "    args = parser.parse_args()",
        "",
        "    compile_and_bind()",
        "    if args.compile_only:",
        '        print("CHECKER_BUILD_OK")',
        "        return 0",
        "",
        '    sys.path.insert(0, str(ROOT / "tools" / "overlay"))',
        "    import verify_unicorn_vm as vuv  # noqa: E402",
        "",
        "    res = vuv.verify_manifest(",
        "        [",
        *manifests,
        "        ],",
        "        target_ids=set(FIXTURE_ROWS),",
        "        trials=args.trials,",
        "        enforce_coverage=args.require_full_coverage,",
        "    )",
        '    print(f"UNICORN_VM_FIXTURES_AGREE: {res[\'functions_verified\']} functions, {res[\'total_trials\']} cases")',
        "    return 0",
        "",
        "",
        'if __name__ == "__main__":',
        "    raise SystemExit(main())",
        "",
    ])
    checker_path.parent.mkdir(parents=True, exist_ok=True)
    checker_path.write_text(code)


def lift_batch(ids, batch_name, out_c: Path, out_h: Path, out_manifest: Path,
               catalog=None, emit_bus_wrapper=True, checker_out: Path = None):
    cat = catalog or load_binary_catalog()
    inc_root = ROOT / "include"
    inc_rel = out_h.relative_to(inc_root).as_posix() if out_h.is_relative_to(inc_root) else str(out_h)
    c_chunks = [
        f'#include "{inc_rel}"',
        '#include "poolrad/borland_rtl.h"',
        "",
    ]
    h_guard = re.sub(r"[^A-Z0-9_]", "_", (out_h.relative_to(inc_root).as_posix() if out_h.is_relative_to(inc_root) else out_h.name).upper())
    h_chunks = [
        f"#ifndef {h_guard}",
        f"#define {h_guard}",
        "",
        '#include "poolrad/recovered/memory_bus.h"',
        '#include "poolrad/vm.h"',
        "",
        "#ifdef __cplusplus",
        'extern "C" {',
        "#endif",
        "",
        f"void pr_vm_register_{batch_name}(void);",
        "",
    ]
    manifest_rows = []

    for fid in ids:
        if fid not in cat["functions"]:
            raise KeyError(f"Function {fid} not found in overlay/resident ledgers")
        fmeta = cat["functions"][fid]
        insns = decode_cfg(fmeta["span"], fmeta["offset"])
        emitter = CFunctionEmitter(fmeta, insns)
        c_src, mrow = emitter.emit_function(emit_bus_wrapper=emit_bus_wrapper)
        c_chunks.append(c_src)
        h_chunks.append(f"pr_vm_status {mrow['c_symbol']}(pr_vm *vm);")
        if emit_bus_wrapper:
            h_chunks.append(
                f"pr_vm_status {mrow['run_symbol']}(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);"
            )
        manifest_rows.append(mrow)

    _propagate_far_ptr_slots(manifest_rows, cat.get("stub_map", {}))

    c_chunks.append(f"void pr_vm_register_{batch_name}(void)")
    c_chunks.append("{")
    c_chunks.append("    static const pr_vm_entry entries[] = {")
    for m in manifest_rows:
        c_chunks.append(
            f'        {{ "{m["id"]}", {m["canonical_seg"]}u, {m["offset"]}u, '
            f'{m["bound_bytes"]}u, {m["retf_pop"]}u, {m["c_symbol"]} }},'
        )
    c_chunks.append("    };")
    c_chunks.append("    size_t i;")
    c_chunks.append("    pr_borland_rtl_register_all();")
    c_chunks.append("    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {")
    c_chunks.append("        pr_vm_register(&entries[i]);")
    c_chunks.append("    }")
    c_chunks.append("}")
    c_chunks.append("")

    h_chunks.extend([
        "",
        "#ifdef __cplusplus",
        "}",
        "#endif",
        "",
        f"#endif /* {h_guard} */",
        "",
    ])

    out_c.parent.mkdir(parents=True, exist_ok=True)
    out_h.parent.mkdir(parents=True, exist_ok=True)
    out_manifest.parent.mkdir(parents=True, exist_ok=True)
    out_c.write_text("\n".join(c_chunks))
    out_h.write_text("\n".join(h_chunks))

    manifest_doc = {
        "schema_version": 1,
        "batch_name": batch_name,
        "c_source": out_c.relative_to(ROOT).as_posix() if out_c.is_relative_to(ROOT) else str(out_c),
        "c_header": out_h.relative_to(ROOT).as_posix() if out_h.is_relative_to(ROOT) else str(out_h),
        "register_symbol": f"pr_vm_register_{batch_name}",
        "inputs": {
            "start_exe_sha256": cat["start_sha256"],
            "game_ovr_sha256": cat["ovr_sha256"],
        },
        "count": len(manifest_rows),
        "functions": manifest_rows,
    }
    out_manifest.write_text(json.dumps(manifest_doc, indent=2, sort_keys=True) + "\n")
    if checker_out is not None:
        emit_row_checker(checker_out.resolve(), ids, out_c.resolve(), out_manifest.resolve(), batch_name)
    return manifest_doc


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ids", required=True, help="Comma-separated OVL_xxxx_yyyy / RES_xxxx_yyyy IDs")
    parser.add_argument("--batch-name", required=True, help="C identifier suffix for batch registration")
    parser.add_argument("--out-c", type=Path, required=True)
    parser.add_argument("--out-h", type=Path, required=True)
    parser.add_argument("--out-manifest", type=Path, required=True)
    parser.add_argument("--emit-checker", type=Path, default=None, help="Optional output path for CHECKER_ROWS audit script")
    parser.add_argument("--no-bus-wrapper", action="store_true", help="Omit public pr_bus entry wrapper")
    args = parser.parse_args()
    ids = [x.strip() for x in args.ids.split(",") if x.strip()]
    doc = lift_batch(
        ids=ids,
        batch_name=args.batch_name,
        out_c=args.out_c.resolve(),
        out_h=args.out_h.resolve(),
        out_manifest=args.out_manifest.resolve(),
        emit_bus_wrapper=not args.no_bus_wrapper,
        checker_out=args.emit_checker,
    )
    print(f"Lifted {doc['count']} functions -> {doc['c_source']} ({sum(r['code_bytes'] for r in doc['functions'])} code B)")


if __name__ == "__main__":
    main()
