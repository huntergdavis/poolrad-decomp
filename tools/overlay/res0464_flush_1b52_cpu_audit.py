#!/usr/bin/env python3
"""Original-byte and EGA device through-return checker for RES_0464_1B52 (0464:1B52)."""

import argparse
import ctypes as ct
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

CHECKER_ROWS = ("RES_0464_1B52",)
ROOT = Path(__file__).resolve().parents[2]
SOURCES = (
    "src/vm/pr_vm.c",
    "src/vm/pr_vm_harness.c",
    "src/vm/pr_borland_rtl.c",
    "src/recovered/memory_bus.c",
    "src/recovered/ega_hw.c",
    "src/recovered/resident_0464_flush_1b52_cpu.c",
)

EXPECTED_START_SHA = "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
EXPECTED_IMAGE_SHA = "a42a57e68d3f7815831821cc9365bb917befda45a58e958544451fc7a878df8e"
EXPECTED_1B52_SHA = "7b5347e6e6af0127e2d089c495dcf0e67e8882338e2a792e44a318d82b2c228c"
EXPECTED_MOVE_SHA = "1941e7e4eafb9300636ac7ff777605d8ea0b96654893d1198ca3d5f0bfd93972"
EXPECTED_FILL_SHA = "f1c5fade96970aa1dd1a9ffc2d876c7aea57bef8680d929d9f65d6c5190e17f7"

DS_SEG = 0x3000
ES_SEG = 0x3800
CGA_DST_SEG = 0x6000
TANDY_DST_SEG = 0x6500
OFFSCREEN_OFF = 0x1000


def compile_and_bind():
    with tempfile.TemporaryDirectory() as tmp:
        so_path = Path(tmp) / "libres0464_flush_1b52.so"
        subprocess.run(
            [
                "gcc",
                "-std=c11",
                "-O2",
                "-fPIC",
                "-shared",
                "-Wall",
                "-Wextra",
                "-Werror",
                "-I",
                str(ROOT / "include"),
                *[str(ROOT / s) for s in SOURCES],
                "-o",
                str(so_path),
            ],
            check=True,
        )
        lib = ct.CDLL(str(so_path))
        getattr(lib, "pr_borland_rtl_register_all")
        getattr(lib, "pr_vm_register_res0464_flush_1b52")
        getattr(lib, "pr_vm_run_res_0464_1b52")
        getattr(lib, "pr_vm_harness_exec")


def _build_directed_cases():
    """Construct the 9 targeted mode/span/plane cases covering all 305 instruction starts."""
    # Offscreen payload: 2048 distinct non-canary bytes at ES:1017..1817
    src_payload = bytes(((i * 53 + 0x19) & 0xFF) or 0x19 for i in range(2048))

    def base_tables(mode: int, dirty_map: dict, plane_masks=(1, 2, 4, 8)):
        patches = [
            {"seg": "ds", "off": "0x4A1E", "hex": f"{mode & 0xFF:02x}"},
            {"seg": "ds", "off": "0x25F6", "hex": bytes(plane_masks).hex()},
            {"seg": "ds", "off": "0x4A20", "hex": struct.pack("<HH", OFFSCREEN_OFF, ES_SEG).hex()},
            {"seg": "es", "off": hex(OFFSCREEN_OFF + 0x17), "hex": src_payload.hex()},
            {"seg": hex(CGA_DST_SEG), "off": "0x0000", "fill_byte": 0xA5, "len": 0x4000},
            {"seg": hex(TANDY_DST_SEG), "off": "0x0000", "fill_byte": 0x5C, "len": 0x4000},
        ]
        flags_buf = bytearray(168)
        xoff_buf = bytearray(336)
        first_buf = bytearray(b"\xff" * 336)
        last_buf = bytearray(336)
        cga_segs = bytearray(2 * (168 + 8))
        ega_rows = bytearray(2 * (168 + 8))
        tandy_segs = bytearray(2 * (168 + 8))
        for r in range(168):
            struct.pack_into("<H", cga_segs, 2 * (r + 8), CGA_DST_SEG)
            struct.pack_into("<H", ega_rows, 2 * (r + 8), r * 40)
            struct.pack_into("<H", tandy_segs, 2 * (r + 8), TANDY_DST_SEG)
            struct.pack_into("<H", xoff_buf, 2 * r, r * 16)
        for r, (xoff, f_ext, l_ext) in dirty_map.items():
            flags_buf[r] = 1
            struct.pack_into("<H", xoff_buf, 2 * r, xoff)
            struct.pack_into("<H", first_buf, 2 * r, f_ext)
            struct.pack_into("<H", last_buf, 2 * r, l_ext)
        patches.extend([
            {"seg": "ds", "off": "0x4A28", "hex": flags_buf.hex()},
            {"seg": "ds", "off": "0x4AD0", "hex": xoff_buf.hex()},
            {"seg": "ds", "off": "0x4C20", "hex": first_buf.hex()},
            {"seg": "ds", "off": "0x4D70", "hex": last_buf.hex()},
            {"seg": "ds", "off": "0x4EC0", "hex": cga_segs.hex()},
            {"seg": "ds", "off": "0x5050", "hex": ega_rows.hex()},
            {"seg": "ds", "off": "0x51E0", "hex": tandy_segs.hex()},
        ])
        ega_plane_patches = []
        for p in range(4):
            ega_plane_patches.append({"plane": p, "off": "0x0000", "fill_byte": 0xC0 | (p * 0x11), "len": 0x2000})
            ega_plane_patches.append({"plane": p, "off": "0x2000", "fill_byte": 0x30 | (p * 0x11), "len": 0x2000})
        return patches, ega_plane_patches

    cases = []

    # 1. Mode 0 (CGA) all clean
    p, ep = base_tables(0, {})
    cases.append({"name": "mode0_all_clean", "mode": 0, "dirty": {}, "ram_patches": p, "ega_plane_patches": ep})

    # 2. Mode 0 (CGA) separated dirty spans (boundary rows 0 & 167, adjacent 5..6, isolated 42)
    d_m0 = {0: (0x0010, 4, 11), 5: (0x0040, 16, 25), 6: (0x0080, 32, 39), 42: (0x0100, 64, 78), 167: (0x0200, 96, 103)}
    p, ep = base_tables(0, d_m0)
    cases.append({"name": "mode0_separated_dirty", "mode": 0, "dirty": d_m0, "ram_patches": p, "ega_plane_patches": ep})

    # 3. Mode 1 (EGA) all clean with non-default pre-seeded EGA state
    p, ep = base_tables(1, {})
    cases.append({
        "name": "mode1_all_clean",
        "mode": 1,
        "dirty": {},
        "ram_patches": p,
        "ega_plane_patches": ep,
        "ega_regs": {"seq_index": 1, "seq": {"2": 0x05}, "gc_index": 3, "gc": {"5": 0x00}, "latch": [0x91, 0x92, 0x93, 0x94]},
    })

    # 4. Mode 1 (EGA) separated dirty spans: 1-col (row 16: 4 bytes -> 1-iter JBE exit) + multi-col (rows 56..57: 12 bytes, row 103: 8 bytes)
    d_m1 = {16: (2, 8, 11), 56: (6, 20, 31), 57: (10, 40, 51), 103: (14, 80, 87)}
    p, ep = base_tables(1, d_m1, plane_masks=(1, 2, 4, 8))
    cases.append({
        "name": "mode1_separated_dirty_multi_col",
        "mode": 1,
        "dirty": d_m1,
        "masks": (1, 2, 4, 8),
        "ram_patches": p,
        "ega_plane_patches": ep,
    })

    # 5. Mode 1 (EGA) permuted plane masks (DS:25F6..25F9 = 4, 1, 8, 2 -> planes 2, 0, 3, 1)
    d_m1_perm = {24: (4, 100, 107)}
    p, ep = base_tables(1, d_m1_perm, plane_masks=(4, 1, 8, 2))
    cases.append({
        "name": "mode1_permuted_plane_masks",
        "mode": 1,
        "dirty": d_m1_perm,
        "masks": (4, 1, 8, 2),
        "ram_patches": p,
        "ega_plane_patches": ep,
    })

    # 6. Mode 2 (Tandy) all clean
    p, ep = base_tables(2, {})
    cases.append({"name": "mode2_all_clean", "mode": 2, "dirty": {}, "ram_patches": p, "ega_plane_patches": ep})

    # 7. Mode 2 (Tandy) separated dirty spans (boundary 0 & 167, adjacent 18..19)
    d_m2 = {0: (0x0020, 12, 19), 18: (0x0060, 44, 55), 19: (0x00A0, 60, 67), 167: (0x0140, 120, 131)}
    p, ep = base_tables(2, d_m2)
    cases.append({"name": "mode2_separated_dirty", "mode": 2, "dirty": d_m2, "ram_patches": p, "ega_plane_patches": ep})

    # 8 & 9. Other-mode skip paths (DS:4A1E = 3 and 0xFF) with dirty rows pre-seeded
    d_other = {1: (0x0010, 0, 7), 80: (0x0050, 16, 27)}
    for mval, cname in ((3, "mode_other_3"), (0xFF, "mode_other_ff")):
        p, ep = base_tables(mval, d_other)
        cases.append({"name": cname, "mode": mval, "dirty": d_other, "ram_patches": p, "ega_plane_patches": ep})

    return cases, src_payload


def verify_pinned_binaries():
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import resident_loader_map as rlm  # noqa: E402

    exe = (ROOT / "resources" / "DOS" / "POOLRAD" / "START.EXE").read_bytes()
    if hashlib.sha256(exe).hexdigest() != EXPECTED_START_SHA:
        raise AssertionError("START.EXE SHA-256 mismatch")
    img = bytes(rlm.unpack(exe)[0])
    if hashlib.sha256(img).hexdigest() != EXPECTED_IMAGE_SHA:
        raise AssertionError("Expanded START.EXE resident image SHA-256 mismatch")
    if hashlib.sha256(img[0x06192:0x0649C]).hexdigest() != EXPECTED_1B52_SHA:
        raise AssertionError("RES_0464_1B52 span SHA-256 mismatch")
    if hashlib.sha256(img[0x0C605:0x0C628]).hexdigest() != EXPECTED_MOVE_SHA:
        raise AssertionError("System.Move 0AF8:1685 span SHA-256 mismatch")
    if hashlib.sha256(img[0x0C628:0x0C63C]).hexdigest() != EXPECTED_FILL_SHA:
        raise AssertionError("System.FillChar 0AF8:16A8 span SHA-256 mismatch")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--unicorn", action="store_true", help="Accepted for execution profile compatibility")
    parser.add_argument("--trials", type=int, default=16)
    args = parser.parse_args()

    compile_and_bind()
    if args.compile_only:
        print("CHECKER_BUILD_OK")
        return 0

    verify_pinned_binaries()
    sys.path.insert(0, str(ROOT / "tools" / "overlay"))
    import verify_unicorn_vm as vuv  # noqa: E402

    directed_cases, src_payload = _build_directed_cases()
    base_manifest = json.loads((ROOT / "docs" / "re" / "vm_res0464_1b52_manifest.json").read_text())
    if base_manifest["functions"][0]["code_sha256"] != EXPECTED_1B52_SHA:
        raise AssertionError("Manifest SHA-256 mismatch for RES_0464_1B52")
    base_manifest["functions"][0]["directed_cases"] = directed_cases
    # Require unmasked 16-bit raw FLAGS (0xFFFF) on every case and trial
    base_manifest["functions"][0]["flags_mask"] = "0xFFFF"

    checked_directed = []

    def check_case_postconditions(**kw):
        case_spec = kw["case_spec"]
        ram_out = kw["ram_out"]
        ega_out = kw["ega_out"]
        cpu_init = kw["cpu_init"]
        cpu_out = kw["cpu_out"]
        dev_events = kw["dev_events"]
        call_events = kw["call_events"]

        # Outer RETF stack & sentinel return assertion on every case
        if cpu_out.cs != vuv.SENTINEL_RET_CS or cpu_out.ip != vuv.SENTINEL_RET_IP:
            raise AssertionError(f"{kw['label']}: did not return to outer RETF sentinel")
        if cpu_out.sp != ((cpu_init.sp + 4) & 0xFFFF):
            raise AssertionError(f"{kw['label']}: unexpected outer SP cleanup")

        # All 168 dirty flags and extents must be reset on EVERY execution
        ds_base = cpu_out.ds << 4
        if ram_out[ds_base + 0x4A28:ds_base + 0x4A28 + 168] != b"\x00" * 168:
            raise AssertionError(f"{kw['label']}: 168 dirty flags not cleared")
        if ram_out[ds_base + 0x4C20:ds_base + 0x4C20 + 336] != b"\xff" * 336:
            raise AssertionError(f"{kw['label']}: 168 first-extent words not reset to 0xFFFF")
        if ram_out[ds_base + 0x4D70:ds_base + 0x4D70 + 336] != b"\x00" * 336:
            raise AssertionError(f"{kw['label']}: 168 last-extent words not reset to 0x0000")

        if case_spec is None:
            return

        mode = case_spec["mode"]
        dirty = {int(row): span for row, span in case_spec["dirty"].items()}
        move_entries = [ev for ev in call_events if ev == (0x0AF8, 0x1685, 0)]
        move_returns = [ev for ev in call_events if ev == (0x0AF8, 0x1685, 1)]
        fill_entries = [ev for ev in call_events if ev == (0x0AF8, 0x16A8, 0)]
        fill_returns = [ev for ev in call_events if ev == (0x0AF8, 0x16A8, 1)]
        if len(fill_entries) != 3 or len(fill_returns) != 3:
            raise AssertionError(f"{kw['label']}: expected 3 FillChar entry/return pairs, got {len(fill_entries)}")

        expected_moves = len(dirty) if mode in (0, 1, 2) else 0
        if len(move_entries) != expected_moves or len(move_returns) != expected_moves:
            raise AssertionError(
                f"{kw['label']}: expected {expected_moves} Move entry/return pairs, got {len(move_entries)}"
            )

        if mode == 0:
            if dev_events:
                raise AssertionError(f"{kw['label']}: unexpected EGA device events in CGA mode 0")
            cga_base = CGA_DST_SEG << 4
            touched = set()
            for r, (xoff, f_ext, l_ext) in dirty.items():
                dst_off = xoff + 2
                length = l_ext - f_ext + 1
                got = ram_out[cga_base + dst_off:cga_base + dst_off + length]
                want = src_payload[f_ext:f_ext + length]
                if got != want or got == bytes([0xA5]) * length:
                    raise AssertionError(f"{kw['label']}: CGA row {r} copy mismatch or zero delta")
                touched.update(range(dst_off, dst_off + length))
            for off_i in range(0x1000):
                if off_i not in touched and ram_out[cga_base + off_i] != 0xA5:
                    raise AssertionError(f"{kw['label']}: clean CGA neighbor byte mutated at 0x{off_i:04X}")

        elif mode == 2:
            if dev_events:
                raise AssertionError(f"{kw['label']}: unexpected EGA device events in Tandy mode 2")
            t_base = TANDY_DST_SEG << 4
            touched = set()
            for r, (xoff, f_ext, l_ext) in dirty.items():
                dst_off = xoff + 4
                length = l_ext - f_ext + 1
                got = ram_out[t_base + dst_off:t_base + dst_off + length]
                want = src_payload[f_ext:f_ext + length]
                if got != want or got == bytes([0x5C]) * length:
                    raise AssertionError(f"{kw['label']}: Tandy row {r} copy mismatch or zero delta")
                touched.update(range(dst_off, dst_off + length))
            for off_i in range(0x1000):
                if off_i not in touched and ram_out[t_base + off_i] != 0x5C:
                    raise AssertionError(f"{kw['label']}: clean Tandy neighbor byte mutated at 0x{off_i:04X}")

        elif mode == 1:
            out_events = [(a, v) for k, a, v, _ in dev_events if k == vuv.PR_VM_DEV_PORT_OUT]
            if not out_events or out_events[0] != (0x03C4, 0x02) or out_events[-1] != (0x03CF, 0x00):
                raise AssertionError(f"{kw['label']}: missing mode-1 EGA port framing OUTs: {out_events[:4]}..{out_events[-2:]}")
            masks = case_spec.get("masks", (1, 2, 4, 8))
            mask_to_plane = {1: 0, 2: 1, 4: 2, 8: 3}
            touched_offsets = set()
            for r, (xoff, f_ext, l_ext) in dirty.items():
                cols = ((l_ext - f_ext) >> 2) + 1
                row_pos = r * 40 + xoff + 1
                for c_idx in range(cols):
                    poff = row_pos + c_idx
                    touched_offsets.add(poff)
                    for stream_i, mbit in enumerate(masks):
                        p_idx = mask_to_plane[mbit]
                        want_b = src_payload[f_ext + stream_i + 4 * c_idx]
                        got_stage = ega_out.plane[p_idx][0x2000 + poff]
                        got_page = ega_out.plane[p_idx][poff]
                        init_stage = 0x30 | (p_idx * 0x11)
                        init_page = 0xC0 | (p_idx * 0x11)
                        if got_stage != want_b or got_page != want_b:
                            raise AssertionError(
                                f"{kw['label']}: EGA plane {p_idx} row {r} col {c_idx} mismatch: "
                                f"stage=0x{got_stage:02X} page=0x{got_page:02X} want=0x{want_b:02X}"
                            )
                        if want_b == init_stage and want_b == init_page:
                            raise AssertionError(f"{kw['label']}: zero-delta plane byte on row {r}")
            for p_idx in range(4):
                init_stage = 0x30 | (p_idx * 0x11)
                init_page = 0xC0 | (p_idx * 0x11)
                for off_i in range(0x1BA0):
                    if off_i not in touched_offsets:
                        if ega_out.plane[p_idx][0x2000 + off_i] != init_stage:
                            raise AssertionError(f"{kw['label']}: clean A200 neighbor mutated at plane {p_idx} +0x{off_i:04X}")
                        if ega_out.plane[p_idx][off_i] != init_page:
                            raise AssertionError(f"{kw['label']}: clean A000 neighbor mutated at plane {p_idx} +0x{off_i:04X}")

        else:
            if dev_events:
                raise AssertionError(f"{kw['label']}: unexpected EGA events on unsupported mode {mode}")

        checked_directed.append(kw["label"])

    with tempfile.NamedTemporaryFile("w", suffix=".json", delete=False) as tf:
        tf.write(json.dumps(base_manifest, indent=2))
        tmp_manifest = Path(tf.name)

    try:
        res = vuv.verify_manifest(
            [
                ROOT / "docs" / "re" / "vm_borland_rtl_manifest.json",
                tmp_manifest,
            ],
            target_ids={"RES_0464_1B52"},
            trials=args.trials,
            enforce_coverage=True,
            post_case_hook=check_case_postconditions,
        )
    finally:
        tmp_manifest.unlink(missing_ok=True)

    row_summary = res["rows"][0]
    if len(checked_directed) != len(directed_cases):
        raise AssertionError(f"Expected {len(directed_cases)} directed cases, ran {len(checked_directed)}")
    if row_summary["observed_starts"] != 305 or row_summary["expected_starts"] != 305:
        raise AssertionError(f"Expected 305/305 instruction starts, got {row_summary}")
    print(
        f"RES_0464_1B52_AUDIT_OK: {row_summary['cases']} cases "
        f"({len(checked_directed)} directed + {args.trials} random + {row_summary['corpus_cases']} retained), "
        f"{row_summary['observed_starts']}/{row_summary['expected_starts']} instruction starts, "
        f"flags_mask={row_summary['flags_mask']}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
