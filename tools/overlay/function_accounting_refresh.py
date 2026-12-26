#!/usr/bin/env python3
"""Stage and publish one explicitly approved accounting change.

The approval is a PM-supplied record, never inferred from C files or passing
tests. Native products remain under ignored resources/. Existing candidate
addresses only, one per run, in GAME.OVR or START.EXE; demotions and library
code fail explicitly. Credit without a game identity needs "without_identity"
in the approval (docs/re/CREDIT_WITHOUT_IDENTITY.md).
"""

import argparse
from collections import Counter
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import subprocess
import sys

from classify_overlay import BASE_VERIFIED, load_reviewed_identities
import credited_without_identity
from function_alias_audit import audit_aliases
from function_queue import DIGESTS
import owner_countable
import start_unit_rows


BEGIN = "<!-- FUNCTION_ACCOUNTING:BEGIN -->"
END = "<!-- FUNCTION_ACCOUNTING:END -->"
IDENTITY_FIELDS = ("id", "evidence_doc", "review_pr", "reviewed_commit", "body_sha256", "body_bytes")
# The locked total of tools/update_c_callable_progress.py (owner decision 2026-12-24); a test keeps the two equal.
LOCKED_TOTAL = 771
APPROVERS = ("PM", "Owner", "VP", "Poolrad Coordinator")
# Segments of START.EXE that no queue row names yet, with the instruction that names them in the unpacked image.
# 042Bh: relocated far call at image 0002Eh (0000:002E) to 042B:00A4.
RESIDENT_SEGMENTS = {0x042B}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def digest(content):
    return hashlib.sha256(content).hexdigest()


def csv_bytes(rows, fields):
    stream = io.StringIO(newline="")
    writer = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
    writer.writeheader()
    writer.writerows(sorted(rows, key=lambda row: row["id"]))
    return stream.getvalue().encode()


def aliases_for(queue):
    aliases = {}
    for row in queue["rows"]:
        for key in [row["id"], row["original_address"]] + row["aliases"]:
            require(key not in aliases or aliases[key]["id"] == row["id"], "ambiguous original alias")
            aliases[key] = row
    return aliases


def resident_target(queue, name):
    """The START.EXE row a full RES_ name stands for when the queue has no such alias yet, else None.

    An image address can be written with many segments; only the segment the routine lies in is accepted, the highest
    known one at or below the address: named by a queue row or listed in RESIDENT_SEGMENTS."""
    match = credited_without_identity.ROW_ID.fullmatch(name)
    if not match or match[1] != "RES":
        return None
    rows = {row["original_address"]: row for row in queue["rows"] if row["domain"] == "resident"}
    start = credited_without_identity.resident_start(name)
    segments = {int(m[1], 16) for row in rows.values() for alias in row["aliases"]
                for m in [re.fullmatch(r"(?:RES|SYS)_([0-9A-F]{4})_[0-9A-F]{4}", alias)]
                if m and alias != start_unit_rows.PROGRAM_ENTRY}
    segments |= RESIDENT_SEGMENTS
    # Segment 0000 is the main program's own: the loader jumps to 0000:0006 (resident_callable_coverage.py), where
    # the initialization calls run and fall into the entry. It is known for the entry's name alone.
    if name == start_unit_rows.PROGRAM_ENTRY:
        segments.add(0)
    require(int(match[2], 16) == max((s for s in segments if 16 * s <= start), default=None),
            "resident name does not use the segment of the routine")
    return rows.get(f"image:0x{start:05X}")


def unqueued_listed(name, countable):
    """A routine of the owner's list that the candidate walk does not see has no queue row until it is credited,
    and nor have the two routines of unit 16h (start_unit_rows.py). The approved run adds that one row; any other
    absent name is refused."""
    if name in start_unit_rows.OFFSETS:
        return start_unit_rows.row(name)
    if name not in countable:
        return None
    start = credited_without_identity.resident_start(name)
    return dict(id=f"RES_IMAGE_{start:05X}", domain="resident", original_address=f"image:0x{start:05X}",
                aliases=[name], classification="unresolved", game_or_library="unknown", strict_full_c=0)


def manifest_name(target, asked):
    """The name a manifest uses: the OVL_ ID, or the one RES_SSSS_OOOO name of a START.EXE row."""
    if target["domain"] == "overlay":
        return target["id"]
    names = [alias for alias in target["aliases"] if re.fullmatch(r"RES_[0-9A-F]{4}_[0-9A-F]{4}", alias)] or [asked]
    require(len(names) == 1 and credited_without_identity.ROW_ID.fullmatch(names[0]), "resident row has no single RES_ name")
    return names[0]


def plan_change(queue, credits, identities, approval, resident_identities=(), without_identity=(),
                countable=None, members=None):
    require(approval.get("status") == "approved" and approval.get("approved_by") in APPROVERS,
            "an explicit approval record naming the approver (PM, Owner, VP or Poolrad Coordinator) is required")
    require(type(approval.get("review_pr")) is int and approval["review_pr"] > 0
            and re.fullmatch(r"[0-9a-f]{40}", approval.get("reviewed_commit", "")),
            "approval requires exact reviewed merge commit and PR")
    require(re.fullmatch(r"[0-9a-f]{64}", approval.get("body_sha256", ""))
            and type(approval.get("body_bytes")) is int and approval["body_bytes"] > 0,
            "approval requires bounded original-body hash")
    require(all(isinstance(approval.get(key), bool) for key in ("game_identity", "strict_full_c")),
            "approval must state identity and strict-C decisions separately")
    doc = approval.get("evidence_doc", "")
    require(doc.startswith("docs/re/") and ".." not in doc.split("/"), "invalid evidence document")
    start_unit_rows.check_spelling(credits, "strict_full_c_addresses.csv")
    start_unit_rows.check_spelling(without_identity, "credited_without_identity.csv")
    aliases = aliases_for(queue)
    countable = owner_countable.load() if countable is None else countable
    members = owner_countable.class_members() if members is None else members
    reasons = {row["id"]: row["reason"] for row in without_identity}
    for row in (*identities, *resident_identities):
        owner_countable.check([row["id"]], identity=True, listed=countable, members=members)
    for row in (*without_identity, *credits):
        row_id = row["id"]
        require(row_id in aliases, f"{row_id}: in a manifest and absent from the baseline queue")
        original = aliases[row_id]
        if original["domain"] == "resident":
            owner_countable.check([row_id, original["original_address"], *original["aliases"]],
                                  reasons.get(row_id), listed=countable, members=members)
    target = aliases.get(approval["original_id"]) or resident_target(queue, approval["original_id"])
    new_original = None
    if target is None:
        target = unqueued_listed(approval["original_id"], countable)
        new_original = target and target["id"]
    require(target is not None, "approved original absent from queue")
    require(target["domain"] in ("overlay", "resident"), "unknown domain")
    if target["id"] in start_unit_rows.OFFSETS:
        require(approval.get("without_identity") is not None and not approval["game_identity"]
                and target["id"] not in [start_unit_rows.routine(row["id"])
                                         for row in (*identities, *resident_identities)],
                f"{target['id']}: credited by name only (without_identity), never with an identity")
    resident = target["domain"] == "resident"
    name = manifest_name(target, approval["original_id"])
    without = approval.get("without_identity")
    if without is not None:
        require(set(without) == {"reason", "ruling"}, "without_identity takes a reason and a ruling, nothing else")
        credited_without_identity.check_text(name, without["reason"], without["ruling"])
        require(approval["strict_full_c"] and not approval["game_identity"], "without_identity is only for strict credit")
        require(target["game_or_library"] == "unknown", "without_identity is only for a row of unknown ownership")
    if resident:
        # Driver and runtime-helper code (owner, 2026-12-25): the closed list, by name, marked, never an identity.
        reason = without["reason"] if without is not None else reasons.get(name)
        owner_countable.check([name, target["id"], target["original_address"], *target["aliases"]], reason,
                              approval["game_identity"] or target["game_or_library"] == "game_verified",
                              countable, members)
    listed = [aliases[row["id"]]["id"] for row in without_identity]
    require(len(listed) == len(set(listed)) and
            set(listed) == {r["id"] for r in queue["rows"] if r.get("credited_without_identity")},
            "list without identity differs from baseline queue")
    credit_ids = [aliases[row["id"]]["id"] for row in credits]
    require(len(credit_ids) == len(set(credit_ids)), "duplicate existing strict credit through aliases")
    require(set(credit_ids) == {r["id"] for r in queue["rows"] if r["strict_full_c"]},
            "canonical credit manifest differs from baseline queue")
    identity_ids = [row["id"] for row in list(identities) + list(resident_identities)]
    require(len(identity_ids) == len(set(identity_ids)), "duplicate existing reviewed identity")
    if approval["strict_full_c"]:
        require(target["id"] not in credit_ids, "original already has strict full-C credit")
        require(target["game_or_library"] == "game_verified" or approval["game_identity"] or without,
                "strict credit lacks approved game identity")
    identity_delta = int(approval["game_identity"] and target["game_or_library"] != "game_verified")
    strict_delta = int(approval["strict_full_c"])
    require(identity_delta or strict_delta, "approval makes no new accounting change")
    if identity_delta:
        require(target["game_or_library"] == "unknown" and name not in identity_ids,
                "duplicate identity or inferred-library ownership conflict")
    normalized = dict(approval, original_id=target["id"])
    new_credits = list(credits)
    if strict_delta:
        new_credits.append(dict(id=name, evidence_doc=doc))
    new_identities, new_residents = list(identities), list(resident_identities)
    if identity_delta:
        (new_residents if resident else new_identities).append(
            {key: name if key == "id" else normalized[key] for key in IDENTITY_FIELDS})
    # An identity found later takes the row out of the list; the credit stays.
    new_without = [row for row in without_identity if not (identity_delta and aliases[row["id"]]["id"] == target["id"])]
    without_delta = len(new_without) - len(without_identity)
    if without:
        without_delta = 1
        new_without.append(dict(normalized, id=name, **without))
    return dict(approval=normalized, target=target, new_original=new_original, credits=new_credits,
                identities=new_identities,
                resident_identities=new_residents, without_identity=new_without, without_delta=without_delta,
                strict_delta=strict_delta, identity_delta=identity_delta)


def verify_transition(before, after, plan):
    old = {r["id"]: r for r in before["rows"]}
    new = {r["id"]: r for r in after["rows"]}
    require(len(old) == len(before["rows"]) and len(new) == len(after["rows"]), "duplicate candidate originals")
    target = plan["approval"]["original_id"]
    # The one row that may appear: the approved routine of the owner's list that had none (unqueued_listed).
    added = plan.get("new_original")
    if added:
        require(added == target and added not in old and added in new
                and new[added]["original_address"] == plan["target"]["original_address"]
                and set(plan["target"]["aliases"]) <= set(new[added]["aliases"]),
                "the added original is not the approved one")
        old[added] = plan["target"]
    require(set(old) == set(new), "candidate originals changed during accounting refresh")
    changed_credits = {key for key in old if old[key]["strict_full_c"] != new[key]["strict_full_c"]}
    changed_owners = {key for key in old if old[key]["game_or_library"] != new[key]["game_or_library"]}
    require(changed_credits == ({target} if plan["strict_delta"] else set()), "unapproved strict-credit change")
    require(changed_owners == ({target} if plan["identity_delta"] else set()), "unapproved ownership change")
    changed_docs = {key for key in old if old[key].get("strict_full_c_evidence") != new[key].get("strict_full_c_evidence")}
    require(changed_docs == changed_credits, "unapproved change of an evidence document")
    changed_list = {key for key in old if old[key].get("credited_without_identity") != new[key].get("credited_without_identity")}
    require(changed_list == ({target} if plan["without_delta"] else set()), "unapproved change of the list without identity")
    require(new[target]["game_or_library"] == ("unknown" if plan["without_delta"] == 1 else "game_verified"),
            "approved original not game verified")
    strict = sum(r["strict_full_c"] for r in new.values())
    verified = sum(r["game_or_library"] == "game_verified" for r in new.values())
    require(strict == sum(r["strict_full_c"] for r in old.values()) + plan["strict_delta"]
            and verified == sum(r["game_or_library"] == "game_verified" for r in old.values()) + plan["identity_delta"],
            "accounting deltas differ from exact approval")
    require(after["summary"]["strict_full_c_originals"] == strict
            and after["summary"]["ownership"]["game_verified"] == verified, "stale generated counts")
    require(after["summary"]["whole_game_denominator"] == "unknown"
            and after["summary"]["completion_percentage"] is None, "denominator was promoted")
    return strict, verified


def make_checkpoint(queue, queue_content, approval=None):
    rows = queue["rows"]
    return dict(schema_version=1, inputs=queue["inputs"], queue_sha256=digest(queue_content),
                artifacts_sha256=queue["artifacts_sha256"],
                strict_full_c_originals=sum(r["strict_full_c"] for r in rows),
                verified_game_identities=sum(r["game_or_library"] == "game_verified" for r in rows),
                strict_full_c_by_domain=dict(Counter(r["domain"] for r in rows if r["strict_full_c"])),
                verified_game_by_domain=dict(Counter(r["domain"] for r in rows if r["game_or_library"] == "game_verified")),
                credited_without_identity=sum(bool(r.get("credited_without_identity")) for r in rows),
                queue_originals=len(rows), unknown_ownership=sum(r["game_or_library"] == "unknown" for r in rows),
                whole_game_denominator="unknown", reviewed_change=approval)


def render_battle_card(text, checkpoint):
    require(text.count(BEGIN) == text.count(END) == 1, "battle-card accounting markers missing or ambiguous")
    strict, verified = checkpoint["strict_full_c_by_domain"], checkpoint["verified_game_by_domain"]
    pr = checkpoint["reviewed_change"]["review_pr"]
    paragraph = (f"The independently reviewed checkpoint after PR #{pr} is "
                 f"**{checkpoint['strict_full_c_originals']} strict full-C game routines** of the {LOCKED_TOTAL} counted "
                 f"({strict.get('overlay', 0)} overlay, {strict.get('resident', 0)} resident), "
                 f"{checkpoint['credited_without_identity']} of them without a game identity, and "
                 f"**{checkpoint['verified_game_identities']} verified game identities** "
                 f"({verified.get('overlay', 0)} overlay, {verified.get('resident', 0)} resident). "
                 "Both whole-game denominators remain unknown. Counts and queue provenance are in "
                 "[the generated accounting checkpoint](re/function_accounting_checkpoint.json).")
    return text.split(BEGIN)[0] + BEGIN + "\n" + paragraph + "\n" + END + text.split(END)[1]


def refresh_dashboard(snapshot, queue, classification, checkpoint):
    """Refresh local accounting fields; preserve separately observed replay data."""
    result = json.loads(json.dumps(snapshot))
    aliases = aliases_for(queue)
    features = {row["id"]: row for row in classification}
    for row in result["queue"]:
        if row["id"] not in aliases:
            continue
        original = aliases[row["id"]]
        row["classification"] = original["classification"]
        row["identity_verified"] = original["game_or_library"] == "game_verified"
        row["full_c"] = bool(original["strict_full_c"])
        row["queue_state"] = "reviewed_full_c" if row["full_c"] else row["queue_state"]
        if row["id"] in features:
            source = features[row["id"]]
            row["confidence"] = source["confidence"]
            row["verified_calls"] = int(source["ver_calls"])
    result["strict_full_c_checkpoint"] = dict(count=checkpoint["strict_full_c_originals"],
        meaning=f"independently reviewed through PR #{checkpoint['reviewed_change']['review_pr']}; original-address credit",
        source="docs/re/function_accounting_checkpoint.json")
    result["function_accounting_checkpoint"] = checkpoint
    result["summary"]["overlay_verified_identities"] = checkpoint["verified_game_by_domain"].get("overlay", 0)
    result["summary"]["resident_verified_identities"] = checkpoint["verified_game_by_domain"].get("resident", 0)
    result["summary"]["overlay_unverified_candidates"] = (result["summary"]["overlay_candidates"] -
                                                           result["summary"]["overlay_verified_identities"])
    return result


def original_body(target, size, exe, ovr):
    """The approved span in the original, located by the hash-locked inventory or the unpacked START.EXE image."""
    if target["domain"] == "resident":
        from resident_loader_map import unpack
        image, start = bytes(unpack(exe)[0]), int(target["original_address"].split(":")[1], 16)
        require(start + size <= len(image), "approved span exceeds the START.EXE image")
        return image[start:start + size]
    # Derive the original file span from the hash-locked inventory, not a
    # user-provided file offset. The documented body hash binds the review.
    from overlay_inventory import find_units, parse_mz
    inventory_units = find_units(exe[parse_mz(exe)["header_bytes"]:], ovr)
    para, rel = (int(x, 16) for x in target["original_address"].split(":"))
    if para == start_unit_rows.UNIT:            # its header is in START.EXE, not where find_units looks
        require(rel in start_unit_rows.OFFSETS.values(), "no accounting row for this address of unit 16h")
        code = start_unit_rows.unit_code(exe, ovr)
        require(rel + size <= len(code), "approved span exceeds unit code")
        return code[rel:rel + size]
    unit = next(u for u in inventory_units if u["stub_para"] == para)
    require(rel + size <= unit["code_size"], "approved span exceeds unit code")
    return ovr[unit["ovr_offset"] + rel:unit["ovr_offset"] + rel + size]


def check_resident_ledger(before, after, target, added=False):
    """Only the approved START.EXE row may change in the ledger, and only its name, classification and confidence.

    `added`: the routine had no row (unqueued_listed); exactly its row appears, unresolved and under its name."""
    key = lambda row: row["image_offset"]
    old, new = {key(r): r for r in before}, {key(r): r for r in after}
    require(len(old) == len(before) and len(new) == len(after) and set(old) <= set(new), "resident ledger rows changed")
    allowed = {f"0x{int(target['original_address'].split(':')[1], 16):05X}"} if target["domain"] == "resident" else set()
    require(set(new) - set(old) == (allowed if added else set()), "resident ledger rows changed")
    if added:
        for start in allowed:
            require(new[start]["id"] in target["aliases"] and new[start]["classification"] == "unresolved",
                    "the added ledger row is not the approved routine")
    for start in old:
        fields = {name for name in set(old[start]) | set(new[start]) if old[start].get(name) != new[start].get(name)}
        require(not fields or (start in allowed and fields <= {"id", "classification", "confidence"}),
                "unapproved change in the resident ledger")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for flag in ("approval", "baseline-queue", "exe", "ovr", "out-dir"):
        parser.add_argument("--" + flag, required=True)
    parser.add_argument("--apply", action="store_true", help="publish only after regeneration, tests and hygiene")
    parser.add_argument("--dashboard-snapshot")
    parser.add_argument("--dashboard-html")
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    out = Path(args.out_dir).resolve()
    require(out.is_relative_to(root / "resources"), "generated products must stay under ignored resources")
    require(bool(args.dashboard_snapshot) == bool(args.dashboard_html), "both dashboard paths are required")
    credit_path = root / "docs/re/strict_full_c_addresses.csv"
    identity_path = root / "docs/re/reviewed_function_identities.csv"
    checkpoint_path = root / "docs/re/function_accounting_checkpoint.json"
    resident_path = root / "docs/re/reviewed_resident_identities.csv"
    without_path = credited_without_identity.PATH
    ledger_path = root / "docs/re/resident_callable_ledger.csv"
    baseline_content = Path(args.baseline_queue).read_bytes()
    baseline = json.loads(baseline_content)
    require(baseline["inputs"] == DIGESTS, "unsupported baseline build")
    require(digest(credit_path.read_bytes()) == baseline["artifacts_sha256"]["full_c_map"]
            and digest((root / "docs/re/overlay_classification.csv").read_bytes()) ==
            baseline["artifacts_sha256"]["classification"], "baseline source manifests are stale")
    if checkpoint_path.exists():
        require(json.loads(checkpoint_path.read_text())["queue_sha256"] == digest(baseline_content),
                "baseline queue differs from published checkpoint")
    credits = list(csv.DictReader(credit_path.read_text().splitlines()))
    identities = list(csv.DictReader(identity_path.read_text().splitlines()))
    source_verified = BASE_VERIFIED | load_reviewed_identities(identity_path)
    require({f"OVL_{p:04X}_{r:04X}" for p, r in source_verified} ==
            {r["id"] for r in baseline["rows"] if r["domain"] == "overlay" and r["game_or_library"] == "game_verified"},
            "classifier identity set differs from baseline queue")
    resident_identities = list(csv.DictReader(resident_path.read_text().splitlines()))
    without_identity = credited_without_identity.load(without_path)
    for path, key, rows in ((resident_path, "reviewed_resident_identities", resident_identities),
                            (without_path, "credited_without_identity", without_identity)):
        require(baseline["artifacts_sha256"].get(key) == (digest(path.read_bytes()) if rows else None),
                f"baseline source manifest is stale: {key}")
    plan = plan_change(baseline, credits, identities, json.loads(Path(args.approval).read_text()),
                       resident_identities, without_identity)
    approval = plan["approval"]
    doc = root / approval["evidence_doc"]
    require(doc.is_file() and approval["body_sha256"] in doc.read_text(), "evidence note lacks approved body hash")
    subprocess.run(["git", "merge-base", "--is-ancestor", approval["reviewed_commit"], "HEAD"], cwd=root, check=True)
    for path, key in ((Path(args.exe), "start_exe_sha256"), (Path(args.ovr), "game_ovr_sha256")):
        require(digest(path.read_bytes()) == DIGESTS[key], "owner-media hash mismatch")
    body = original_body(plan["target"], approval["body_bytes"], Path(args.exe).read_bytes(), Path(args.ovr).read_bytes())
    require(digest(body) == approval["body_sha256"], "approved original-body hash differs")
    out.mkdir(parents=True, exist_ok=True)
    (out / "strict.csv").write_bytes(csv_bytes(plan["credits"], ("id", "evidence_doc")))
    (out / "identities.csv").write_bytes(csv_bytes(plan["identities"], IDENTITY_FIELDS))
    (out / "resident_identities.csv").write_bytes(csv_bytes(plan["resident_identities"], IDENTITY_FIELDS))
    (out / "without_identity.csv").write_bytes(csv_bytes(
        [{key: row[key] for key in credited_without_identity.FIELDS} for row in plan["without_identity"]],
        credited_without_identity.FIELDS))
    previous = make_checkpoint(baseline, baseline_content)
    (out / "previous_checkpoint.json").write_text(json.dumps(previous, indent=2, sort_keys=True) + "\n")
    def run(script, *arguments):
        result = subprocess.run([sys.executable, str(root / "tools/overlay" / script), *map(str, arguments)],
                                cwd=root, capture_output=True, text=True)
        (out / (script + ".log")).write_text(result.stdout + result.stderr)
        require(result.returncode == 0, f"stage failed: {script}; inspect ignored stage log")
    regenerated = out / "regenerated"
    run("function_queue_audit.py", "--exe", Path(args.exe).resolve(), "--ovr", Path(args.ovr).resolve(),
        "--out-dir", regenerated, "--full-c-map", out / "strict.csv",
        "--reviewed-identities", out / "identities.csv", "--refresh-classification",
        "--reviewed-resident-identities", out / "resident_identities.csv",
        "--credited-without-identity", out / "without_identity.csv",
        *(["--refresh-residents"] if plan["target"]["domain"] == "resident" else []))
    queue_content = (regenerated / "queue.json").read_bytes()
    queue = json.loads(queue_content)
    strict, verified = verify_transition(baseline, queue, plan)
    check_resident_ledger(*(list(csv.DictReader(path.read_text().splitlines()))
                            for path in (ledger_path, regenerated / "resident.csv")), plan["target"],
                          plan["new_original"] is not None)
    audit_aliases(queue, json.loads((regenerated / "inventory.json").read_text()),
                  json.loads((regenerated / "resident.json").read_text()))
    checkpoint = make_checkpoint(queue, queue_content, approval)
    (out / "checkpoint.json").write_text(json.dumps(checkpoint, indent=2, sort_keys=True) + "\n")
    card_path = root / "docs/BATTLE_CARD.md"
    card = render_battle_card(card_path.read_text(), checkpoint)
    if args.apply:
        tests = subprocess.run([sys.executable, "-m", "unittest", "tools/overlay/test_function_queue.py",
            "tools/overlay/test_classify_overlay.py", "tools/overlay/test_function_alias_audit.py",
            "tools/overlay/test_function_accounting_refresh.py", "tools/overlay/test_credited_without_identity.py",
            "tools/overlay/test_start_unit_rows.py"], cwd=root, capture_output=True, text=True)
        (out / "tests.log").write_text(tests.stdout + tests.stderr)
        require(tests.returncode == 0, "synthetic tests failed; published accounting unchanged")
        checks = (["git", "diff", "--check"], ["bash", "-n", "tools/oracle/prepare_run.sh", "tools/oracle/launch.sh"])
        for command in checks:
            subprocess.run(command, cwd=root, check=True)
        subprocess.run(["sha256sum", "-c", "SHA256SUMS"], cwd=root / "docs/prior-research/macmaps",
                       check=True, stdout=subprocess.DEVNULL)
        tracked = subprocess.check_output(["git", "ls-files"], cwd=root, text=True).splitlines()
        require(not any(re.search(r"^resources/|(^|/)(\.DS_Store|\._)|\.(DAX|EXE|OVR|SAV|ITM|SPC|ZIP|ADF|D64|PRG|SID)$", p, re.I)
                        for p in tracked), "tracked media hygiene failed")
        dashboard_writes = []
        if args.dashboard_snapshot:
            snapshot_path, html_path = Path(args.dashboard_snapshot), Path(args.dashboard_html)
            snapshot = refresh_dashboard(json.loads(snapshot_path.read_text()), queue,
                list(csv.DictReader((regenerated / "classification.csv").read_text().splitlines())), checkpoint)
            html = html_path.read_text()
            pattern = r'(<script id="data" type="application/json">)(.*?)(</script>)'
            require(len(re.findall(pattern, html, re.S)) == 1, "dashboard embedded-data block is ambiguous")
            html = re.sub(pattern, lambda m: m[1] + json.dumps(snapshot).replace("</", "<\\/") + m[3], html, flags=re.S)
            dashboard_writes = [(snapshot_path, (json.dumps(snapshot, indent=2, sort_keys=True) + "\n").encode()),
                                (html_path, html.encode())]
        writes = [(credit_path, (out / "strict.csv").read_bytes()),
                  (identity_path, (out / "identities.csv").read_bytes()),
                  (resident_path, (out / "resident_identities.csv").read_bytes()),
                  (without_path, (out / "without_identity.csv").read_bytes()),
                  (ledger_path, (regenerated / "resident.csv").read_bytes()),
                  (root / "docs/re/overlay_classification.csv", (regenerated / "classification.csv").read_bytes()),
                  (root / "docs/re/overlay_classification_summary.md", (regenerated / "classification.md").read_bytes()),
                  (checkpoint_path, (out / "checkpoint.json").read_bytes()), (card_path, card.encode())] + dashboard_writes
        for path, content in writes:
            path.with_name(path.name + ".accounting-tmp").write_bytes(content)
        for path, _ in writes:                  # only when every file is written out in full
            path.with_name(path.name + ".accounting-tmp").replace(path)
    print(json.dumps(dict(applied=args.apply, strict_full_c_originals=strict, verified_game_identities=verified,
                          credited_without_identity=checkpoint["credited_without_identity"],
                          queue_sha256=checkpoint["queue_sha256"], whole_game_denominator="unknown"), sort_keys=True))


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, subprocess.CalledProcessError) as error:
        raise SystemExit(f"accounting refresh refused: {error}")
