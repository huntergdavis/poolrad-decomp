#!/usr/bin/env python3
"""Query, summarize, and import pre/post gameplay fixtures in a Pillar 3 corpus bank."""

import argparse
import collections
import json
from pathlib import Path


def load_corpus(jsonl_path: Path):
    rows = []
    if not jsonl_path.exists():
        return rows
    for line in jsonl_path.read_text().splitlines():
        line = line.strip()
        if line:
            rows.append(json.loads(line))
    return rows


def summarize_corpus(rows):
    by_id = collections.defaultdict(list)
    for r in rows:
        by_id[r["id"]].append(r)
    summary = {
        "total_fixtures": len(rows),
        "distinct_functions": len(by_id),
        "functions": {},
    }
    for fid in sorted(by_id):
        items = by_id[fid]
        summary["functions"][fid] = {
            "fixtures": len(items),
            "modes_ds_4a1e": sorted({x.get("ds_4a1e", 0) for x in items}),
            "retf_pops": sorted({x.get("retf_pop", 0) for x in items}),
            "max_diff_chunks": max((len(x.get("diff_chunks", [])) for x in items), default=0),
        }
    return summary


def import_retained_checkpoints(oracle_runs_dir: Path, out_jsonl: Path):
    """Import existing retained one-shot checkpoint.{json,ram} runs into corpus metadata index."""
    imported = 0
    out_jsonl.parent.mkdir(parents=True, exist_ok=True)
    existing = {(r["id"], r.get("source_run")) for r in load_corpus(out_jsonl)}
    with out_jsonl.open("a") as out:
        for ck_json in sorted(oracle_runs_dir.glob("*/checkpoint.json")):
            run_dir = ck_json.parent
            ck_ram = run_dir / "checkpoint.ram"
            if not ck_ram.exists():
                continue
            meta = json.loads(ck_json.read_text())
            fid = meta["id"]
            if (fid, run_dir.name) in existing:
                continue
            ram = ck_ram.read_bytes()
            q = meta["registers"]
            ds = q["ds"] & 0xFFFF
            ss = q["ss"] & 0xFFFF
            sp = q["esp"] & 0xFFFF
            ds_4a1e = ram[((ds << 4) + 0x4A1E) & 0xFFFFF]
            stack_phys = ((ss << 4) + sp) & 0xFFFFF
            record = {
                "schema": 1,
                "kind": "retained_pre_entry",
                "id": fid,
                "source_run": run_dir.name,
                "arrival": meta.get("arrival", 1),
                "start_insn": meta.get("instruction", 0),
                "ds_4a1e": ds_4a1e,
                "entry_regs": {
                    "ax": q["eax"] & 0xFFFF,
                    "bx": q["ebx"] & 0xFFFF,
                    "cx": q["ecx"] & 0xFFFF,
                    "dx": q["edx"] & 0xFFFF,
                    "si": q["esi"] & 0xFFFF,
                    "di": q["edi"] & 0xFFFF,
                    "bp": q["ebp"] & 0xFFFF,
                    "sp": sp,
                    "cs": q["cs"] & 0xFFFF,
                    "ip": q["eip"] & 0xFFFF,
                    "ds": ds,
                    "es": q["es"] & 0xFFFF,
                    "ss": ss,
                    "flags": q["flags"] & 0xFFFF,
                },
                "stack_window": ram[stack_phys:stack_phys + 32].hex(),
                "ram_path": str(ck_ram),
            }
            out.write(json.dumps(record, sort_keys=True) + "\n")
            imported += 1
    return imported


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="cmd", required=True)

    p_sum = sub.add_parser("summary")
    p_sum.add_argument("corpus_jsonl", type=Path)

    p_imp = sub.add_parser("import-retained")
    p_imp.add_argument("--oracle-runs", type=Path, default=Path("resources/oracle-runs"))
    p_imp.add_argument("--out", type=Path, default=Path("resources/corpus/retained_index.jsonl"))

    args = parser.parse_args()
    if args.cmd == "summary":
        print(json.dumps(summarize_corpus(load_corpus(args.corpus_jsonl)), indent=2))
    elif args.cmd == "import-retained":
        n = import_retained_checkpoints(args.oracle_runs, args.out)
        print(f"Imported {n} retained checkpoint fixtures -> {args.out}")


if __name__ == "__main__":
    main()
