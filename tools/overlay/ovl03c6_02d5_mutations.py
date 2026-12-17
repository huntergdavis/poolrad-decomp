#!/usr/bin/env python3
"""Mutation check of the lifted OVL_03C6_02D5 body against its checker (ovl03c6_02d5_cpu_audit).

Three groups, all built from the committed src/recovered/overlay_u3c6_02d5_cpu.c into temporary copies:

1. VALUE_MUTANTS: one substring changed inside one generated `case 0xADDR:` block (an address, an offset, a
   condition, a call target, the RETF size). The whole-function oracle must report every one.
2. Single skips: each of the 87 instruction cases, one at a time, replaced by a no-op that only advances pc.
   The whole-function oracle must report every one EXCEPT the eight in STEP3_BLIND_SKIPS, whose effect no path
   can observe (see docs/re/OVL_03C6_02D5_CPU.md). Those eight must pass the oracle: if one stops passing, or
   another starts passing, the run fails.
3. All skips at once, against the per-instruction differential: all 87 starts must be reported, which is what
   covers the eight above.

A surprise in any group fails the run. No mutant is claimed equivalent beyond the eight named ones.
"""
# NOT_A_ROW_CHECKER: drives the 03C6 +02D5 audit with mutated copies of its lifted body; it registers and checks no row of its own
import io
import json
from pathlib import Path
import re
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import ovl03c6_02d5_cpu_audit as A  # noqa: E402

BODY = ROOT / "src/recovered/overlay_u3c6_02d5_cpu.c"
VALUE_MUTANTS = [
    (0x02DB, "0x6716u", "0x6718u", "G loaded from DS:6718"),
    (0x02DF, "0x0002u", "0x0003u", "first origin byte read from G+3"),
    (0x02E6, "0x0008u", "0x0006u", "X read from [BP+6]"),
    (0x02FA, "0x0006u", "0x0008u", "Y read from [BP+8]"),
    (0x030B, "0x00u", "0x01u", "third +052B argument 0 -> 1"),
    (0x030F, "0x052Bu", "0x04BEu", "first near call goes to +04BE"),
    (0x031A, "0xFFFDu", "0xFFFCu", "first out-pointer is [BP-4]"),
    (0x0328, "0xFFFDu", "0xFFFCu", "slot test reads [BP-4]"),
    (0x032C, "pr_cc_be", "pr_cc_b", "JBE -> JB"),
    (0x0335, "0x01u", "0x02u", "slot index shifted by 3, not 2"),
    (0x0339, "0x65BBu", "0x65B9u", "segment word of the slot pointer read from its offset word"),
    (0x0345, "0x071Au", "0x052Bu", "third near call goes to +052B"),
    (0x034A, "pr_cc_e", "pr_cc_ne", "JE -> JNE"),
    (0x0353, "0x604Au", "0x604Bu", "first pushed byte from DS:604B+s"),
    (0x035F, "0x6092u", "0x6093u", "second pushed byte from DS:6093+s"),
    (0x0373, "0x0108u", "0x010Au", "inner record pointer read from +10Ah"),
    (0x0378, "0x0009u", "0x0008u", "inner record byte +9 -> +8"),
    (0x038F, "0x00BFu", "0x00BEu", "slot record byte +BFh -> +BEh"),
    (0x0395, "0x0039u", "0x0034u", "far call through stub slot 4, not slot 5"),
    (0x039D, "0x0004u", "0x0002u", "RETF 4 -> RETF 2"),
]
# Skips the whole-function oracle cannot see; the per-instruction differential reports each of them.
STEP3_BLIND_SKIPS = (0x02E3, 0x02E9, 0x02EF, 0x035B, 0x035D, 0x0367, 0x0369, 0x0383)


def case_block(text, address):
    m = re.search(rf"        case 0x{address:04X}u:\n(?:(?!        case 0x|        default:).*\n)+", text)
    if m is None:
        raise SystemExit(f"case 0x{address:04X} not found in the lifted body")
    return m


def value_mutant(text, address, old, new):
    m = case_block(text, address)
    if m.group(0).count(old) != 1:
        raise SystemExit(f"mutant text absent or repeated at {address:04X}: {old}")
    return text[:m.start()] + m.group(0).replace(old, new) + text[m.end():]


def skip_mutant(text, address, next_address):
    m = case_block(text, address)
    return (text[:m.start()] + f"        case 0x{address:04X}u:\n            vm->cpu.ip = 0x{address:04X}u;\n"
            f"            pc = 0x{next_address:04X}u; break;\n" + text[m.end():])


def oracle_reports(path, cache):
    try:
        A.whole_function(body_source=str(path), obj_cache=cache)
    except SystemExit as exc:
        return str(exc).startswith("WHOLE_FUNCTION_MISMATCH")
    return False


def main():
    import lift_unit_vm as luv  # noqa: E402
    import verify_insn_vm as viv  # noqa: E402
    original = BODY.read_text()
    row = luv.load_binary_catalog()["functions"]["OVL_03C6_02D5"]
    insns = sorted(luv.decode_cfg(row["span"], row["offset"]), key=lambda i: i.address)
    surprises = []
    with tempfile.TemporaryDirectory(prefix="mut03c6-02d5-") as tmp:
        tmp = Path(tmp)
        cache = tmp / "obj"
        print(A.whole_function(obj_cache=cache).split(":")[0] + " on the unmodified body")

        caught = 0
        for address, old, new, label in VALUE_MUTANTS:
            path = tmp / f"value_{address:04X}.c"
            path.write_text(value_mutant(original, address, old, new))
            if oracle_reports(path, cache):
                caught += 1
                print(f"caught +{address:04X} {label}")
            else:
                surprises.append(f"value mutant survived: +{address:04X} {label}")
                print(f"SURVIVED +{address:04X} {label}")
        print(f"VALUE_MUTANTS: {caught}/{len(VALUE_MUTANTS)} caught by the whole-function oracle")

        skips_caught, blind = 0, []
        for ins in insns:
            path = tmp / f"skip_{ins.address:04X}.c"
            path.write_text(skip_mutant(original, ins.address, ins.address + ins.size))
            reported = oracle_reports(path, cache)
            skips_caught += int(reported)
            if not reported:
                blind.append(ins.address)
            if reported == (ins.address in STEP3_BLIND_SKIPS):
                surprises.append(f"single skip +{ins.address:04X} was {'reported' if reported else 'not reported'} by the oracle")
        print(f"SINGLE_SKIPS: {skips_caught}/{len(insns)} caught by the whole-function oracle; not seen by it: "
              + ", ".join(f"+{a:04X}" for a in blind))

        all_skipped = original
        for ins in insns:
            all_skipped = skip_mutant(all_skipped, ins.address, ins.address + ins.size)
        path = tmp / "skip_all.c"
        path.write_text(all_skipped)
        manifest = json.loads((ROOT / A.MANIFEST).read_text())
        manifest["c_source"], manifest["c_sources"] = str(path), [str(path)]
        manifest["functions"][0]["c_source"] = str(path)
        (tmp / "skip_all.json").write_text(json.dumps(manifest))
        res = viv.verify_manifest([ROOT / A.RTL_MANIFEST, tmp / "skip_all.json"], target_ids=set(A.CHECKER_ROWS),
                                  states=64, obj_cache_dir=cache, out=io.StringIO())
        flagged = res["rows"][0]["starts_disagree"]
        print(f"ALL_SKIPPED: {flagged}/{len(insns)} starts reported by the per-instruction differential")
        if flagged != len(insns):
            surprises.append(f"per-instruction differential reported {flagged} of {len(insns)} skipped starts")

    if surprises:
        for line in surprises:
            print("SURPRISE", line)
        return 1
    print(f"MUTATION_CHECK_OK: {len(VALUE_MUTANTS)} value mutants and {len(insns)} single skips behaved as declared")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
