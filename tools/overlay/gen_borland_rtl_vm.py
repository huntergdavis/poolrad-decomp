#!/usr/bin/env python3
"""Generate unified Borland Turbo Pascal 0x0AF8 RTL + 404 INT 3Fh overlay stub trampolines on pr_vm."""

import hashlib
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import overlay_inventory as oi  # noqa: E402
import resident_loader_map as rlm  # noqa: E402
import lift_unit_vm as luv  # noqa: E402

# 18 transitively closed pure-CPU Borland Turbo Pascal System (0x0AF8) procedures
# covering >1,550 incoming far call sites across GAME.OVR + RES_0709/0464/00BA:
RTL_OFFSETS = (
    0x0A3F,  # Move(src, dst, count) variant / block helper
    0x0A5B,  # LongMul (DX:AX * CX:BX)
    0x0B0B,  # StrLoad (copy Pascal string to local buffer, 665+ callers)
    0x0B25,  # StrStore (store Pascal string with max capacity, 293+ callers)
    0x0B98,  # StrCat (concatenate Pascal string, 281+ callers)
    0x0C10,  # StrCmp (lexicographical Pascal string compare)
    0x0C3B,  # Char->String helper
    0x0D12,  # SetExpand (expand range/byte set to 32-byte Pascal set)
    0x0DC0,  # SetIn / SetRel comparison
    0x11C0,  # Random(range)
    0x11D6,  # RandomBit / word step
    0x120F,  # NextRandSeed LCG step
    0x1254,  # Unsigned/signed integer to ASCII core (near callee of Str)
    0x1366,  # Str(longint, var s)
    0x13E2,  # String/numeric runtime helper
    0x1685,  # Move(src, dst, count)
    0x16A8,  # FillChar(dst, count, byte)
    0x182A,  # System far-pointer / table helper (used by RES_0709_01DF)
)


def generate_borland_rtl(root=ROOT):
    start_bytes = (root / "resources" / "DOS" / "POOLRAD" / "START.EXE").read_bytes()
    ovr_bytes = (root / "resources" / "DOS" / "POOLRAD" / "GAME.OVR").read_bytes()
    start_sha = hashlib.sha256(start_bytes).hexdigest()
    ovr_sha = hashlib.sha256(ovr_bytes).hexdigest()
    if start_sha != rlm.START_SHA256 or ovr_sha != rlm.OVR_SHA256:
        raise ValueError("Media SHA-256 mismatch")

    im = bytes(rlm.unpack(start_bytes)[0])
    units = oi.find_units(start_bytes[rlm.HEADER_BYTES:], ovr_bytes)

    # Extract all 404 Borland INT 3Fh public overlay stubs -> (stub_seg, stub_off, target_unit_seg, target_entry_off)
    # Note: stub_seg in runtime resident memory is u["memory_segment"], while canonical overlay unit ID is u["stub_para"].
    stubs = []
    for u in units:
        sseg = u["memory_segment"]
        tseg = u["stub_para"]
        for idx, raw_entry in enumerate(u["entries"]):
            soff = 0x20 + 5 * idx
            pos = 16 * sseg + soff
            if im[pos] != 0xCD or im[pos + 1] != 0x3F:
                raise ValueError(f"Expected INT 3Fh stub at 0x{sseg:04X}:0x{soff:04X}")
            stubs.append((sseg, soff, tseg, raw_entry))

    h_path = root / "include" / "poolrad" / "borland_rtl.h"
    c_path = root / "src" / "vm" / "pr_borland_rtl.c"
    m_path = root / "docs" / "re" / "vm_borland_rtl_manifest.json"

    h_lines = [
        "#ifndef POOLRAD_BORLAND_RTL_H",
        "#define POOLRAD_BORLAND_RTL_H",
        "",
        '#include "poolrad/vm.h"',
        "",
        "#ifdef __cplusplus",
        'extern "C" {',
        "#endif",
        "",
        "/* Registers 18 core Borland Turbo Pascal System (0x0AF8) procedures,",
        " * Halt/RunError declared boundaries (0x00DF, 0x00E2), and all 404 INT 3Fh",
        " * public overlay stub trampolines on the unified pr_vm registry.",
        " * Supporting compiler runtime infrastructure; 0 game-function credit. */",
        "void pr_borland_rtl_register_all(void);",
        "",
    ]

    c_lines = [
        '#include "poolrad/borland_rtl.h"',
        "",
        "/* Declared runtime halt/error boundaries (0x0AF8:0x00DF, 0x0AF8:0x00E2) */",
        "static pr_vm_status pr_rtl_boundary_stop(pr_vm *vm)",
        "{",
        "    vm->fault_cs = vm->cpu.cs;",
        "    vm->fault_ip = vm->cpu.ip;",
        "    return PR_VM_STOP_BOUNDARY;",
        "}",
        "",
        "typedef struct {",
        "    uint16_t stub_seg;",
        "    uint16_t stub_off;",
        "    uint16_t target_unit_seg;",
        "    uint16_t target_entry_off;",
        "} pr_overlay_stub_route;",
        "",
        "static const pr_overlay_stub_route g_overlay_stubs[] = {",
    ]
    for sseg, soff, tseg, toff in stubs:
        c_lines.append(f"    {{ 0x{sseg:04X}u, 0x{soff:04X}u, 0x{tseg:04X}u, 0x{toff:04X}u }},")
    c_lines.extend([
        "};",
        "",
        "/* Generic Borland INT 3Fh overlay stub trampoline: tail-dispatches to the",
        " * loaded overlay unit entry without altering the caller's Pascal stack frame. */",
        "static pr_vm_status pr_borland_overlay_stub_trampoline(pr_vm *vm)",
        "{",
        "    uint16_t cseg = pr_vm_canonical_seg(vm, vm->cpu.cs);",
        "    uint16_t off = vm->cpu.ip;",
        "    size_t i;",
        "    for (i = 0u; i < sizeof(g_overlay_stubs) / sizeof(g_overlay_stubs[0]); ++i) {",
        "        if (g_overlay_stubs[i].stub_seg == cseg && g_overlay_stubs[i].stub_off == off) {",
        "            uint16_t tseg = g_overlay_stubs[i].target_unit_seg;",
        "            uint16_t toff = g_overlay_stubs[i].target_entry_off;",
        "            const pr_vm_entry *target = pr_vm_lookup(tseg, toff);",
        "            uint16_t caller_cs = vm->cpu.cs;",
        "            uint16_t caller_ip = off;",
        "            vm->cpu.cs = pr_vm_runtime_cs(vm, tseg);",
        "            vm->cpu.ip = toff;",
        "            if (target && target->fn && target->fn != pr_borland_overlay_stub_trampoline) {",
        "                pr_vm_status st;",
        "                if (vm->on_call_trace) {",
        "                    vm->on_call_trace(vm, caller_cs, caller_ip, tseg, toff, 0, vm->call_trace_ctx);",
        "                }",
        "                st = target->fn(vm);",
        "                if (st == PR_VM_OK && vm->on_call_trace) {",
        "                    vm->on_call_trace(vm, vm->cpu.cs, vm->cpu.ip, tseg, toff, 1, vm->call_trace_ctx);",
        "                }",
        "                return st;",
        "            }",
        "            if (vm->on_unmapped_call) {",
        "                return vm->on_unmapped_call(vm, tseg, vm->cpu.cs, toff, 1, vm->fallback_ctx);",
        "            }",
        "            vm->callee_seg = tseg;",
        "            vm->callee_off = toff;",
        "            return PR_VM_ERR_UNMAPPED_CALL;",
        "        }",
        "    }",
        "    return PR_VM_ERR_UNMAPPED_CALL;",
        "}",
        "",
    ])

    manifest_rows = []
    for off in RTL_OFFSETS:
        base = 0x0AF8 * 16 + off
        insns = luv.decode_cfg(im[base:base + 256], off)
        end = max(i.address + i.size for i in insns)
        bnd = end - off
        fmeta = {
            "id": f"RES_0AF8_{off:04X}",
            "domain": "resident",
            "seg": 0x0AF8,
            "offset": off,
            "bound_bytes": bnd,
            "span": im[base:base + bnd],
        }
        emitter = luv.CFunctionEmitter(fmeta, insns)
        c_src, mrow = emitter.emit_function()
        # MUL/IMUL/DIV leaves SZP/AF architecturally undefined on 8086; mask to CF|OF|DF|IF when MUL/DIV present
        mnems = {i.mnemonic for i in insns}
        if mnems & {"mul", "imul", "div", "idiv"}:
            mrow["flags_mask"] = "0x0EC1"
        c_lines.append(c_src)
        h_lines.append(f"pr_vm_status {mrow['c_symbol']}(pr_vm *vm);")
        manifest_rows.append(mrow)

    c_lines.extend([
        "void pr_borland_rtl_register_all(void)",
        "{",
        "    static const pr_vm_entry rtl_entries[] = {",
        '        { "RES_0AF8_00DF", 0x0AF8u, 0x00DFu, 3u, 0u, pr_rtl_boundary_stop },',
        '        { "RES_0AF8_00E2", 0x0AF8u, 0x00E2u, 16u, 0u, pr_rtl_boundary_stop },',
    ])
    for m in manifest_rows:
        c_lines.append(
            f'        {{ "{m["id"]}", 0x0AF8u, {m["offset"]}u, {m["bound_bytes"]}u, {m["retf_pop"]}u, {m["c_symbol"]} }},'
        )
    c_lines.extend([
        "    };",
        "    size_t i;",
        "    for (i = 0u; i < sizeof(rtl_entries) / sizeof(rtl_entries[0]); ++i) {",
        "        pr_vm_register(&rtl_entries[i]);",
        "    }",
        "    for (i = 0u; i < sizeof(g_overlay_stubs) / sizeof(g_overlay_stubs[0]); ++i) {",
        "        pr_vm_entry stub_e;",
        '        stub_e.id = "BORLAND_INT3F_STUB";',
        "        stub_e.canonical_seg = g_overlay_stubs[i].stub_seg;",
        "        stub_e.offset = g_overlay_stubs[i].stub_off;",
        "        stub_e.body_bytes = 5u;",
        "        stub_e.retf_pop = 0u;",
        "        stub_e.fn = pr_borland_overlay_stub_trampoline;",
        "        pr_vm_register(&stub_e);",
        "    }",
        "}",
        "",
    ])

    h_lines.extend([
        "",
        "#ifdef __cplusplus",
        "}",
        "#endif",
        "",
        "#endif /* POOLRAD_BORLAND_RTL_H */",
        "",
    ])

    h_path.write_text("\n".join(h_lines))
    c_path.write_text("\n".join(c_lines))
    manifest_doc = {
        "schema_version": 1,
        "batch_name": "borland_rtl",
        "c_source": "src/vm/pr_borland_rtl.c",
        "c_header": "include/poolrad/borland_rtl.h",
        "register_symbol": "pr_borland_rtl_register_all",
        "overlay_stubs_registered": len(stubs),
        "inputs": {
            "start_exe_sha256": start_sha,
            "game_ovr_sha256": ovr_sha,
        },
        "count": len(manifest_rows),
        "functions": manifest_rows,
    }
    m_path.write_text(json.dumps(manifest_doc, indent=2, sort_keys=True) + "\n")
    print(f"Generated Borland RTL ({len(manifest_rows)} 0x0AF8 procedures + {len(stubs)} INT 3Fh overlay stubs)")


if __name__ == "__main__":
    generate_borland_rtl()
