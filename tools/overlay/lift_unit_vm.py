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
    resident_fixups = set(rlm.relocations(start_bytes, bytearray(resident_image))[0])

    stub_map = {}
    unit_fixups = {}
    for u in oi.find_units(start_bytes[rlm.HEADER_BYTES:], ovr_bytes):
        sseg = u["memory_segment"]
        tseg = u["stub_para"]
        unit_fixups[tseg] = tuple(u["fixups"])
        code = ovr_bytes[u["ovr_offset"]:u["ovr_offset"] + u["code_size"]]
        for idx, raw_entry in enumerate(u["entries"]):
            stub_map[(sseg, 0x20 + 5 * idx)] = (tseg, oi.routine_start(code, raw_entry))

    ovl_rows = {}
    with (root / "docs" / "re" / "overlay_function_ledger.csv").open() as f:
        for r in csv.DictReader(f):
            uid = int(r["unit"], 16)
            off = int(r["offset"], 16)
            oid = f"OVL_{uid:04X}_{off:04X}"
            fo = int(r["ovr_offset"], 16) if r["ovr_offset"].startswith("0x") else int(r["ovr_offset"])
            bnd = int(r["bound"])
            # The overlay manager relocates a unit's own fixup sites when it loads the
            # unit, exactly as the EXE loader relocates the resident image. Record the
            # sites inside this span as span-relative byte offsets (#2263).
            ovl_rows[oid] = {
                "id": oid,
                "domain": "overlay",
                "seg": uid,
                "offset": off,
                "file_offset": fo,
                "bound_bytes": bnd,
                "span": ovr_bytes[fo:fo + bnd],
                "reloc_imm_offsets": sorted({fx - off for fx in unit_fixups.get(uid, ())
                                             if off <= fx < off + bnd}),
            }

    res_rows = {}
    res_csv = root / "docs" / "re" / "resident_callable_ledger.csv"
    if res_csv.exists():
        raw_res = list(csv.DictReader(res_csv.open()))
        img_offs = sorted({int(r["image_offset"], 16) for r in raw_res})
        res_segs = (0x0000, 0x00BA, 0x03DA, 0x03ED, 0x03F1, 0x042B, 0x0464, 0x0709, 0x0802, 0x0899, 0x08AE, 0x0A31)
        for r in raw_res:
            rid = r["id"]
            im_off = int(r["image_offset"], 16)
            m = re.match(r"^RES_([0-9A-F]{4})_([0-9A-F]{4})$", rid)
            if m:
                seg = int(m.group(1), 16)
                off = int(m.group(2), 16)
            elif rid.startswith(("RPRO_", "RNEAR_")) and im_off < 0xA320:
                seg = max(s for s in res_segs if s * 16 <= im_off)
                off = im_off - seg * 16
            else:
                continue
            idx = img_offs.index(im_off)
            next_off = img_offs[idx + 1] if idx + 1 < len(img_offs) else len(resident_image)
            bnd = max(1, next_off - im_off)
            # Relocation fixup sites (segment words) that fall inside this span, as
            # span-relative byte offsets. The emitter must render such immediates as
            # the runtime segment (canonical + load base), never the canonical literal.
            reloc_imm_offsets = sorted({fx - im_off for fx in resident_fixups
                                        if im_off <= fx < im_off + bnd})
            res_rows[rid] = {
                "id": rid,
                "domain": "resident",
                "seg": seg,
                "offset": off,
                "file_offset": im_off,
                "bound_bytes": bnd,
                "span": resident_image[im_off:im_off + bnd],
                "reloc_imm_offsets": reloc_imm_offsets,
            }

    return {
        "start_sha256": start_sha,
        "ovr_sha256": ovr_sha,
        "resident_image": resident_image,
        "ovr_bytes": ovr_bytes,
        "stub_map": stub_map,
        "functions": {**ovl_rows, **res_rows},
    }


def decode_cfg(span: bytes, entry_offset: int, external_tail_targets=None):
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
                    if external_tail_targets and tgt in external_tail_targets:
                        break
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
    def __init__(self, fn_meta: dict, instructions: list, external_tail_targets=None):
        self.meta = fn_meta
        self.insns = instructions
        self.external_tail_targets = set(external_tail_targets or ())
        self.entry = fn_meta["offset"]
        self.seg = fn_meta["seg"]
        self.fid = fn_meta["id"]
        self.c_name = f"pr_vm_body_{self.fid.lower()}"
        self.run_name = f"pr_vm_run_{self.fid.lower()}"
        self.calls = []
        self.ints = []
        self.retf_pops = set()
        self.reloc_imm_offsets = set(fn_meta.get("reloc_imm_offsets", ()))
        self._cur_ins = None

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
            # A 2-byte immediate that sits on a relocation fixup is a segment word:
            # the binary stores the link-time segment and the loader adds the load
            # base at run time. Emit exactly that sum, never the literal, so the C
            # body matches the relocated image Unicorn executes. It must not go
            # through pr_vm_runtime_cs: that resolves overlay-unit bindings first,
            # and a unit id can equal another unit's stub segment (0x0068 is both
            # unit 0x68 and the stub segment of unit 0x5E), which would return an
            # overlay arena where the original holds stub segment + load base (#2263).
            if (sz == 2 and self._cur_ins is not None
                    and (self._cur_ins.address - self.entry) + self._cur_ins.size - 2
                    in self.reloc_imm_offsets):
                return f"(uint16_t)(0x{op.imm & mask:0{width}X}u + vm->load_base)"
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
        self._cur_ins = ins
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
            if tgt in self.external_tail_targets:
                lines.extend([
                    f"vm->cpu.ip = 0x{tgt:04X}u;",
                    "vm->callee_seg = pr_vm_canonical_seg(vm, vm->cpu.cs);",
                    f"vm->callee_off = 0x{tgt:04X}u;",
                    "return PR_VM_ERR_UNMAPPED_CALL;",
                ])
                return lines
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

        if mn == "iret":
            # IRET inside a lifted body: the frame is the caller's, so pop IP, CS and FLAGS.
            lines.extend([
                "vm->cpu.ip = pr_vm_pop16(vm);",
                "vm->cpu.cs = pr_vm_pop16(vm);",
                "vm->cpu.flags = pr_vm_pop16(vm);",
                "return PR_VM_OK;",
            ])
            return lines

        if mn == "int":
            intno = ops[0].imm & 0xFF
            self.ints.append({"site": f"0x{pc:04X}", "intno": f"0x{intno:02X}"})
            lines.extend([
                f"vm->cpu.ip = 0x{nxt:04X}u;",
                f"st = pr_vm_int(vm, 0x{intno:02X}u);",
                "if (st != PR_VM_OK) return st;",
                f"pc = 0x{nxt:04X}u; break;",
            ])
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
            "ints": self.ints,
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


def _write_lf(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(text.replace("\r\n", "\n").encode("utf-8"))


def _rel_or_str(path: Path, base: Path = ROOT) -> str:
    try:
        return path.resolve().relative_to(base.resolve()).as_posix()
    except ValueError:
        return str(path.resolve())


def _load_strict_and_rtl_sets(root=ROOT):
    strict_ids = set()
    credit_csv = root / "docs" / "re" / "credit_evidence_kind.csv"
    if credit_csv.is_file():
        with credit_csv.open() as f:
            for r in csv.DictReader(f):
                strict_ids.add(r["id"])
    rtl_addrs = set()
    rtl_manifest = root / "docs" / "re" / "vm_borland_rtl_manifest.json"
    if rtl_manifest.is_file():
        rdoc = json.loads(rtl_manifest.read_text())
        for fn in rdoc.get("functions", []):
            rtl_addrs.add((int(fn["canonical_seg"], 16), int(fn["offset"], 16)))
    return strict_ids, rtl_addrs


def resolve_transitive_strict_deps(target_ids, catalog, root=ROOT):
    """Return (all_ordered_ids, strict_dep_ids, unresolved_targets) for target_ids.

    Walks transitive calls starting from target_ids. Any callee already in
    docs/re/credit_evidence_kind.csv (and present in catalog['functions']) is
    added to strict_dep_ids (zero-credit runtime dependency) so target_ids execute
    through real C callees on pr_vm with zero mocks.
    """
    strict_ids, rtl_addrs = _load_strict_and_rtl_sets(root)
    addr_to_id = {
        (meta["seg"], meta["offset"]): fid
        for fid, meta in catalog["functions"].items()
    }
    stub_map = catalog.get("stub_map", {})

    target_set = set(target_ids)
    strict_deps = []
    strict_dep_set = set()
    unresolved = []
    visited = set()
    queue = list(target_ids)

    while queue:
        fid = queue.pop(0)
        if fid in visited:
            continue
        visited.add(fid)
        if fid not in catalog["functions"]:
            unresolved.append((fid, "missing_from_catalog"))
            continue
        fmeta = catalog["functions"][fid]
        insns = decode_cfg(fmeta["span"], fmeta["offset"])
        em = CFunctionEmitter(fmeta, insns)
        em.emit_function(emit_bus_wrapper=False)
        for c in em.calls:
            if "target_seg" not in c or "target_off" not in c:
                unresolved.append((fid, f"{c.get('kind')}@{c.get('site')}"))
                continue
            ts = int(c["target_seg"], 16)
            to = int(c["target_off"], 16)
            resolved = stub_map.get((ts, to), (ts, to))
            if resolved in rtl_addrs:
                continue
            callee_id = addr_to_id.get(resolved)
            if callee_id is None:
                unresolved.append((fid, f"unmapped_0x{resolved[0]:04X}:0x{resolved[1]:04X}"))
                continue
            if callee_id in target_set:
                if callee_id not in visited:
                    queue.append(callee_id)
            elif callee_id in strict_ids:
                if callee_id not in strict_dep_set:
                    strict_dep_set.add(callee_id)
                    strict_deps.append(callee_id)
                    queue.append(callee_id)
            else:
                unresolved.append((fid, f"uncredited_callee:{callee_id}"))

    # Deps first (zero-credit), then requested target_ids in caller order.
    ordered = strict_deps + [fid for fid in target_ids if fid not in strict_dep_set]
    return ordered, strict_deps, unresolved


def emit_row_checker(checker_path: Path, ids, out_c: Path, out_manifest: Path, batch_name: str,
                     needs_rtl: bool = True, c_sources=None, register_rows: bool = False):
    rel_m = _rel_or_str(out_manifest)
    rows_tuple = ", ".join(f'"{i}"' for i in ids) + ("," if len(ids) == 1 else "")
    extra_c = [_rel_or_str(Path(p)) for p in (c_sources if c_sources else [out_c])]
    sources = [
        '    "src/vm/pr_vm.c",',
        '    "src/vm/pr_vm_harness.c",',
    ]
    if needs_rtl:
        sources.append('    "src/vm/pr_borland_rtl.c",')
    sources.extend([
        '    "src/recovered/memory_bus.c",',
        '    "src/recovered/ega_hw.c",',
        *[f'    "{rel}",' for rel in extra_c],
    ])
    manifests = []
    if needs_rtl:
        manifests.append('            ROOT / "docs/re/vm_borland_rtl_manifest.json",')
    manifests.append(f'            ROOT / "{rel_m}",')

    decl_header = (
        f"CHECKER_ROWS = ({rows_tuple})"
        if register_rows
        else "# NOT_A_ROW_CHECKER: standalone Writer development fixture; no strict row is registered.\n"
             f"FIXTURE_ROWS = ({rows_tuple})"
    )
    rows_var = "CHECKER_ROWS" if register_rows else "FIXTURE_ROWS"
    cov_default = "True" if register_rows else "False"

    code = "\n".join([
        "#!/usr/bin/env python3",
        f'"""Unicorn 8086 through-return differential checker for {", ".join(ids)}."""',
        "",
        "import argparse",
        "import ctypes as ct",
        "from pathlib import Path",
        "import sys",
        "import tempfile",
        "",
        decl_header,
        "ROOT = Path(__file__).resolve().parents[2]",
        "SOURCES = (",
        *sources,
        ")",
        "",
        "",
        "def compile_and_bind(obj_cache=None, workers=None):",
        '    sys.path.insert(0, str(ROOT / "tools" / "overlay"))',
        "    import vm_build_cache as vbc  # noqa: E402",
        "    with tempfile.TemporaryDirectory() as tmp:",
        '        so_path = Path(tmp) / "libchecker_vm.so"',
        "        vbc.build_shared_object(SOURCES, so_path, root=ROOT, cache_dir=obj_cache, workers=workers)",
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
        '    parser.add_argument("--workers", type=int, default=1)',
        '    parser.add_argument("--obj-cache", type=Path, default=None)',
        f'    parser.add_argument("--require-full-coverage", action="store_true", default={cov_default})',
        "    args = parser.parse_args()",
        "",
        "    if args.compile_only:",
        "        compile_and_bind(obj_cache=args.obj_cache, workers=args.workers)",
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
        f"        target_ids=set({rows_var}),",
        "        trials=args.trials,",
        "        enforce_coverage=args.require_full_coverage,",
        "        obj_cache_dir=args.obj_cache,",
        "        workers=args.workers,",
        "    )",
        '    print(f"UNICORN_VM_FIXTURES_AGREE: {res[\'functions_verified\']} functions, {res[\'total_trials\']} cases")',
        "    return 0",
        "",
        "",
        'if __name__ == "__main__":',
        "    raise SystemExit(main())",
        "",
    ])
    _write_lf(checker_path, code)


def _render_batch_outputs(ids, batch_name, out_c: Path, out_h: Path, catalog,
                          emit_bus_wrapper=True, split_dir: Path = None,
                          credited_ids=None, strict_dep_ids=None):
    inc_root = ROOT / "include"
    inc_rel = out_h.relative_to(inc_root).as_posix() if out_h.is_relative_to(inc_root) else str(out_h)
    h_guard = re.sub(
        r"[^A-Z0-9_]",
        "_",
        (out_h.relative_to(inc_root).as_posix() if out_h.is_relative_to(inc_root) else out_h.name).upper(),
    )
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

    reg_chunks = [
        f'#include "{inc_rel}"',
        '#include "poolrad/borland_rtl.h"',
        "",
    ]
    manifest_rows = []
    file_map = {}  # Path -> str content
    ordered_c_paths = []

    for fid in ids:
        if fid not in catalog["functions"]:
            raise KeyError(f"Function {fid} not found in overlay/resident ledgers")
        fmeta = catalog["functions"][fid]
        insns = decode_cfg(fmeta["span"], fmeta["offset"])
        emitter = CFunctionEmitter(fmeta, insns)
        c_src, mrow = emitter.emit_function(emit_bus_wrapper=emit_bus_wrapper)
        h_chunks.append(f"pr_vm_status {mrow['c_symbol']}(pr_vm *vm);")
        if emit_bus_wrapper:
            h_chunks.append(
                f"pr_vm_status {mrow['run_symbol']}(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);"
            )
        if split_dir is not None:
            fn_c_path = (split_dir / f"vm_{fid.lower()}_cpu.c").resolve()
            fn_text = "\n".join([
                f'#include "{inc_rel}"',
                "",
                c_src,
            ])
            file_map[fn_c_path] = fn_text
            ordered_c_paths.append(fn_c_path)
            mrow["c_source"] = _rel_or_str(fn_c_path)
        else:
            reg_chunks.append(c_src)
        manifest_rows.append(mrow)

    _propagate_far_ptr_slots(manifest_rows, catalog.get("stub_map", {}))

    reg_chunks.append(f"void pr_vm_register_{batch_name}(void)")
    reg_chunks.append("{")
    reg_chunks.append("    static const pr_vm_entry entries[] = {")
    for m in manifest_rows:
        reg_chunks.append(
            f'        {{ "{m["id"]}", {m["canonical_seg"]}u, {m["offset"]}u, '
            f'{m["bound_bytes"]}u, {m["retf_pop"]}u, {m["c_symbol"]} }},'
        )
    reg_chunks.append("    };")
    reg_chunks.append("    size_t i;")
    reg_chunks.append("    pr_borland_rtl_register_all();")
    reg_chunks.append("    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {")
    reg_chunks.append("        pr_vm_register(&entries[i]);")
    reg_chunks.append("    }")
    reg_chunks.append("}")
    reg_chunks.append("")

    h_chunks.extend([
        "",
        "#ifdef __cplusplus",
        "}",
        "#endif",
        "",
        f"#endif /* {h_guard} */",
        "",
    ])

    file_map[out_c.resolve()] = "\n".join(reg_chunks)
    ordered_c_paths.append(out_c.resolve())
    file_map[out_h.resolve()] = "\n".join(h_chunks)

    manifest_doc = {
        "schema_version": 1,
        "batch_name": batch_name,
        "c_source": _rel_or_str(out_c),
        "c_sources": [_rel_or_str(p) for p in ordered_c_paths],
        "c_header": _rel_or_str(out_h),
        "register_symbol": f"pr_vm_register_{batch_name}",
        "emit_bus_wrapper": bool(emit_bus_wrapper),
        "inputs": {
            "start_exe_sha256": catalog["start_sha256"],
            "game_ovr_sha256": catalog["ovr_sha256"],
        },
        "count": len(manifest_rows),
        "functions": manifest_rows,
    }
    if split_dir is not None:
        manifest_doc["split_dir"] = _rel_or_str(split_dir)
    if credited_ids is not None:
        manifest_doc["credited_ids"] = list(credited_ids)
    if strict_dep_ids is not None:
        manifest_doc["strict_dep_ids"] = list(strict_dep_ids)
    return file_map, ordered_c_paths, manifest_doc


def lift_batch(ids, batch_name, out_c: Path, out_h: Path, out_manifest: Path,
               catalog=None, emit_bus_wrapper=True, checker_out: Path = None,
               split_dir: Path = None, include_strict_deps: bool = False,
               fail_on_unresolved: bool = False, register_rows: bool = False):
    cat = catalog or load_binary_catalog()
    credited_ids = list(ids)
    strict_dep_ids = None
    if include_strict_deps:
        ids, strict_dep_ids, unresolved = resolve_transitive_strict_deps(credited_ids, cat)
        if unresolved and fail_on_unresolved:
            raise ValueError(f"Unresolved transitive callees: {unresolved[:10]}")

    file_map, ordered_c_paths, manifest_doc = _render_batch_outputs(
        ids=ids,
        batch_name=batch_name,
        out_c=out_c.resolve(),
        out_h=out_h.resolve(),
        catalog=cat,
        emit_bus_wrapper=emit_bus_wrapper,
        split_dir=split_dir.resolve() if split_dir is not None else None,
        credited_ids=credited_ids if include_strict_deps else None,
        strict_dep_ids=strict_dep_ids,
    )
    for path, content in file_map.items():
        _write_lf(path, content)
    _write_lf(out_manifest.resolve(), json.dumps(manifest_doc, indent=2, sort_keys=True) + "\n")
    if checker_out is not None:
        emit_row_checker(
            checker_out.resolve(),
            credited_ids,
            out_c.resolve(),
            out_manifest.resolve(),
            batch_name,
            c_sources=ordered_c_paths,
            register_rows=register_rows,
        )
    return manifest_doc


def _norm_manifest_path(entry: str) -> str:
    p = Path(entry)
    if not p.is_absolute():
        p = (ROOT / p).resolve()
    else:
        p = p.resolve()
    return _rel_or_str(p)


def check_manifest_outputs(manifest_path: Path, catalog=None) -> int:
    """Byte-exact LF reproduction check of manifest source list and every .c/.h file."""
    doc = json.loads(manifest_path.read_text())
    cat = catalog or load_binary_catalog()
    ids = [fn["id"] for fn in doc["functions"]]
    out_c = Path(doc["c_source"])
    if not out_c.is_absolute():
        out_c = (ROOT / out_c).resolve()
    out_h = Path(doc["c_header"])
    if not out_h.is_absolute():
        out_h = (ROOT / out_h).resolve()
    split_dir = None
    if doc.get("split_dir"):
        sd = Path(doc["split_dir"])
        split_dir = sd if sd.is_absolute() else (ROOT / sd).resolve()
    emit_bus_wrapper = bool(doc.get("emit_bus_wrapper", any("run_symbol" in fn for fn in doc["functions"])))
    file_map, ordered_c_paths, expected_doc = _render_batch_outputs(
        ids=ids,
        batch_name=doc["batch_name"],
        out_c=out_c,
        out_h=out_h,
        catalog=cat,
        emit_bus_wrapper=emit_bus_wrapper,
        split_dir=split_dir,
        credited_ids=doc.get("credited_ids"),
        strict_dep_ids=doc.get("strict_dep_ids"),
    )

    mismatches = []
    # Validate manifest compile-input metadata against regenerated canonical paths
    # before checking file bytes. Preserve legacy single-source fallback when c_sources is absent.
    expected_c_sources = [_rel_or_str(p) for p in ordered_c_paths]
    if "c_sources" in doc:
        actual_raw = doc["c_sources"]
        if not isinstance(actual_raw, list) or not all(isinstance(x, str) for x in actual_raw):
            mismatches.append("MISMATCH manifest:c_sources (must be list of strings)")
        else:
            actual_norm = [_norm_manifest_path(x) for x in actual_raw]
            if actual_norm != expected_c_sources:
                mismatches.append(
                    f"MISMATCH manifest:c_sources (actual={actual_norm} != expected={expected_c_sources})"
                )
    elif split_dir is not None:
        mismatches.append("MISMATCH manifest:c_sources (required when split_dir is set)")

    if _norm_manifest_path(doc["c_source"]) != expected_doc["c_source"]:
        mismatches.append(f"MISMATCH manifest:c_source ({doc['c_source']} != {expected_doc['c_source']})")
    if _norm_manifest_path(doc["c_header"]) != expected_doc["c_header"]:
        mismatches.append(f"MISMATCH manifest:c_header ({doc['c_header']} != {expected_doc['c_header']})")
    if doc.get("register_symbol") != expected_doc["register_symbol"]:
        mismatches.append(
            f"MISMATCH manifest:register_symbol ({doc.get('register_symbol')} != {expected_doc['register_symbol']})"
        )

    # Check per-function split row c_source consistency when split_dir or per-row c_source is present.
    for actual_fn, exp_fn in zip(doc["functions"], expected_doc["functions"]):
        if split_dir is not None or "c_source" in actual_fn:
            act_row_src = actual_fn.get("c_source")
            exp_row_src = exp_fn.get("c_source")
            if not isinstance(act_row_src, str) or exp_row_src is None:
                mismatches.append(
                    f"MISMATCH manifest:functions[{actual_fn.get('id')}].c_source ({act_row_src!r} != {exp_row_src!r})"
                )
            elif _norm_manifest_path(act_row_src) != exp_row_src:
                mismatches.append(
                    f"MISMATCH manifest:functions[{actual_fn.get('id')}].c_source "
                    f"({_norm_manifest_path(act_row_src)} != {exp_row_src})"
                )

    for path, expected in sorted(file_map.items()):
        exp_bytes = expected.replace("\r\n", "\n").encode("utf-8")
        if not path.is_file():
            mismatches.append(f"MISSING {_rel_or_str(path)}")
        elif path.read_bytes() != exp_bytes:
            mismatches.append(f"MISMATCH {_rel_or_str(path)}")
    if mismatches:
        for m in mismatches:
            print(f"EMIT_CHECK {m}", file=sys.stderr)
        return 1
    print(f"EMIT_CHECK OK ({len(file_map)} files)")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Byte-exact check of committed outputs for --manifest")
    parser.add_argument("--manifest", type=Path, default=None, help="Existing manifest JSON for --check")
    parser.add_argument("--ids", default=None, help="Comma-separated OVL_xxxx_yyyy / RES_xxxx_yyyy IDs")
    parser.add_argument("--batch-name", default=None, help="C identifier suffix for batch registration")
    parser.add_argument("--out-c", type=Path, default=None)
    parser.add_argument("--out-h", type=Path, default=None)
    parser.add_argument("--out-manifest", type=Path, default=None)
    parser.add_argument("--split-dir", type=Path, default=None, help="Emit one .c file per function in this directory")
    parser.add_argument("--include-strict-deps", action="store_true", help="Auto-lift transitive already-strict callees as zero-credit deps")
    parser.add_argument("--fail-on-unresolved", action="store_true", help="Fail if any transitive callee is neither RTL, strict, nor in --ids")
    parser.add_argument("--emit-checker", type=Path, default=None, help="Optional output path for audit script")
    parser.add_argument("--register-rows", action="store_true", help="Emit CHECKER_ROWS (registered) instead of FIXTURE_ROWS")
    parser.add_argument("--no-bus-wrapper", action="store_true", help="Omit public pr_bus entry wrapper")
    args = parser.parse_args()

    if args.check:
        if args.manifest is None:
            parser.error("--check requires --manifest")
        raise SystemExit(check_manifest_outputs(args.manifest.resolve()))

    if not all((args.ids, args.batch_name, args.out_c, args.out_h, args.out_manifest)):
        parser.error("Lifting requires --ids, --batch-name, --out-c, --out-h, --out-manifest")

    ids = [x.strip() for x in args.ids.split(",") if x.strip()]
    doc = lift_batch(
        ids=ids,
        batch_name=args.batch_name,
        out_c=args.out_c.resolve(),
        out_h=args.out_h.resolve(),
        out_manifest=args.out_manifest.resolve(),
        emit_bus_wrapper=not args.no_bus_wrapper,
        checker_out=args.emit_checker,
        split_dir=args.split_dir.resolve() if args.split_dir else None,
        include_strict_deps=args.include_strict_deps,
        fail_on_unresolved=args.fail_on_unresolved,
        register_rows=args.register_rows,
    )
    print(f"Lifted {doc['count']} functions -> {doc['c_source']} ({sum(r['code_bytes'] for r in doc['functions'])} code B)")


if __name__ == "__main__":
    main()
