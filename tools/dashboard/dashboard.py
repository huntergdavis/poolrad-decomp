#!/usr/bin/env python3
"""Local, dependency-free Poolrad evidence queue and verification dashboard.

This reads the source repository but writes only inside this directory (and an
isolated /tmp build directory). It never reads original game media by default.
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import json
import re
import subprocess
from datetime import datetime
from pathlib import Path
from zoneinfo import ZoneInfo

HERE = Path(__file__).resolve().parent
DEFAULT_REPO = HERE.parent.parent
STATE = HERE / "state"


def timestamp() -> str:
    return datetime.now(ZoneInfo("America/Los_Angeles")).isoformat(timespec="seconds")


def head(repo: Path) -> str:
    return subprocess.check_output(["git", "-C", str(repo), "rev-parse", "HEAD"], text=True).strip()


def rows(path: Path) -> list[dict[str, str]]:
    with path.open(newline="", encoding="utf-8") as stream:
        return list(csv.DictReader(stream))


def queue(repo: Path) -> tuple[list[dict], dict]:
    ledger = {r["id"]: r for r in rows(repo / "docs/re/overlay_function_ledger.csv")}
    classes = rows(repo / "docs/re/overlay_classification.csv")
    result = []
    for item in classes:
        detail = ledger.get(item["id"], {})
        identity = item["classification"] == "game_verified"
        # A ranking hint, not an owner assignment or a claim of full C status.
        score = (10 if item["grade"] == "A" else 0) + min(int(item["ver_calls"]), 10)
        score += min(int(item["strings"]), 5) + (3 if item["doc_globals"] else 0)
        result.append({
            "id": item["id"], "domain": "overlay", "classification": item["classification"],
            "confidence": item["confidence"], "grade": item["grade"],
            "identity_verified": identity, "full_c": "unlinked",
            "queue_state": "identity verified; C status unlinked" if identity else "triage candidate",
            "priority_hint": score, "strings": int(item["strings"]),
            "verified_calls": int(item["ver_calls"]),
            "decoded": int(item["decoded"]), "bound": int(item["bound"]),
            "ledger_class": detail.get("cls", ""),
        })
    resident = rows(repo / "docs/re/resident_callable_ledger.csv")
    for item in resident:
        identity = item["classification"] == "game_verified"
        score = min(int(item["overlay_far_sites"]), 20) + min(int(item["decoded_near_sites"]), 10)
        result.append({
            "id": item["id"], "domain": "resident", "classification": item["classification"],
            "confidence": item["confidence"], "grade": item["boundary"],
            "identity_verified": identity, "full_c": "unlinked",
            "queue_state": "identity verified; C status unlinked" if identity else "triage candidate",
            "priority_hint": score, "strings": 0, "verified_calls": 0,
            "decoded": 0, "bound": 0, "ledger_class": item["kind"],
        })
    result.sort(key=lambda x: (x["identity_verified"], -x["priority_hint"], x["id"]))
    summary = {
        "overlay_candidates": len(classes),
        "overlay_verified_identities": sum(r["identity_verified"] for r in result if r["domain"] == "overlay"),
        "overlay_unverified_candidates": sum(not r["identity_verified"] for r in result if r["domain"] == "overlay"),
        "resident_ledger_rows": len(resident),
        "resident_verified_identities": sum(r["identity_verified"] for r in result if r["domain"] == "resident"),
    }
    return result, summary


def mark(repo: Path, function_id: str, status: str, note: str) -> dict:
    available = {item["id"] for item in queue(repo)[0]}
    if function_id not in available:
        raise ValueError(f"unknown function id: {function_id}")
    path = STATE / "queue_marks.json"
    marks = read_json(path) or {}
    marks[function_id] = {"status": status, "note": note, "time": timestamp(),
                          "source_commit": head(repo)}
    write_json(path, marks)
    return marks[function_id]


def cited_evidence(repo: Path) -> list[dict]:
    # Only claim results actually present in published reports. Never combine
    # different runs or treat a bounded comparison as whole-frame parity.
    cases = [
        ("EGA first-view row 64", "docs/re/SLOT_A_FIRST_EGA_ROW64.md",
         r"\*\*320 indexed pixels match all 320\*\*", 320, 320,
         "one 320-pixel row at the saved first-view return"),
        ("Printer page, row 6 column 38", "docs/re/SLOT_A_ROW6_COL38_PRINTER_PAGE.md",
         r"\*\*28,160/28,160\*\* pixel indices equal", 28160, 28160,
         "one reached printer call; 320×88 diagnostic crop"),
    ]
    output = []
    for label, source, proof, matched, compared, scope in cases:
        path = repo / source
        body = path.read_text(encoding="utf-8")
        output.append({
            "label": label, "source": source, "scope": scope,
            "matched": matched if re.search(proof, body) else None,
            "compared": compared if re.search(proof, body) else None,
            "status": "reported in source" if re.search(proof, body) else "source claim changed; re-review",
            "method": "published scoped report; not rerun by dashboard",
        })
    return output


def read_json(path: Path) -> dict | None:
    return json.loads(path.read_text(encoding="utf-8")) if path.exists() else None


def write_json(path: Path, value: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=2, sort_keys=True) + "\n", encoding="utf-8")


def function_progress(repo: Path) -> dict:
    """Use reviewed accounting and a separately reviewed, same-binary census."""
    checkpoint = read_json(repo / "docs/re/function_accounting_checkpoint.json")
    if not checkpoint or checkpoint.get("schema_version") != 1:
        raise ValueError("reviewed function accounting checkpoint is missing or unsupported")
    strict = checkpoint["strict_full_c_originals"]
    identities = checkpoint["verified_game_identities"]
    if not all(type(value) is int and value >= 0 for value in (strict, identities)):
        raise ValueError("reviewed function counts must be nonnegative integers")
    without = checkpoint.get("credited_without_identity", 0)
    if type(without) is not int or not 0 <= without <= strict:
        raise ValueError("reviewed count without a game identity is invalid")
    unknown = checkpoint.get("unknown_ownership")
    progress = {
        "status": "pending", "strict_full_c": strict, "unknown_ownership": unknown,
        "without_identity": without,
        "verified_identities": identities, "ceiling": None,
        "bound_kind": None, "strict_percent": None,
        "identity_percent": None, "evidence_doc": None,
        "accounting_source": "docs/re/function_accounting_checkpoint.json",
        "scope": "original game functions in the overlay and resident program",
    }
    census = read_json(repo / "docs/re/function_ceiling_census.json")
    if not census or census.get("status") == "pending":
        return progress
    if census.get("status") != "reviewed":
        raise ValueError("function ceiling census has unsupported status")
    ceiling = census.get("count")
    if (type(ceiling) is not int or ceiling <= 0 or
            ceiling < max(strict, identities)):
        raise ValueError("reviewed function ceiling must cover the accounting counts")
    if census.get("bound_kind") not in ("exact", "upper_bound"):
        raise ValueError("reviewed census must say whether the count is exact or an upper bound")
    if census.get("scope") != "original-game-functions-overlay-and-resident":
        raise ValueError("census scope does not match the accounting checkpoint")
    if census.get("source_digests") != checkpoint.get("inputs"):
        raise ValueError("census and accounting checkpoint use different original binaries")
    evidence_doc = census.get("evidence_doc")
    if (not isinstance(evidence_doc, str) or
            not evidence_doc.startswith("docs/re/") or
            not (repo / evidence_doc).is_file() or
            census.get("reviewed_by") != "PM"):
        raise ValueError("reviewed census needs a PM-reviewed repository evidence document")
    progress.update({
        "status": "reviewed", "ceiling": ceiling,
        "bound_kind": census["bound_kind"],
        "strict_percent": (
            (strict * 1000 // ceiling) / 10 if census["bound_kind"] == "upper_bound"
            else round(100 * strict / ceiling, 1)
        ),
        "identity_percent": (
            (identities * 1000 // ceiling) / 10 if census["bound_kind"] == "upper_bound"
            else round(100 * identities / ceiling, 1)
        ),
        "evidence_doc": evidence_doc,
    })
    return progress


def hybrid_status(repo: Path) -> dict:
    """Tile 3 numbers, each shown only while its source document still states it."""
    spec = read_json(HERE / "hybrid_status.json")
    out = {}
    for key, claim in spec["claims"].items():
        path = repo / claim["source"]
        body = path.read_text(encoding="utf-8") if path.is_file() else ""
        out[key] = claim["value"] if re.search(claim["proof"], body) else None
    out["sources"] = sorted({claim["source"] for claim in spec["claims"].values()})
    out["verified"] = all(out[key] is not None for key in spec["claims"])
    return out


def verify(repo: Path) -> dict:
    STATE.mkdir(exist_ok=True)
    build = Path("/tmp/poolrad-dashboard-build")
    steps = [
        ("configure", ["cmake", "-S", str(repo), "-B", str(build), "-DCMAKE_BUILD_TYPE=Debug",
                       "-DCMAKE_C_FLAGS=-Wall -Wextra -Wpedantic -Werror"]),
        ("build", ["cmake", "--build", str(build), "-j", "4"]),
        ("ctest", ["ctest", "--test-dir", str(build), "--output-on-failure", "-j", "4"]),
    ]
    report = {"commit": head(repo), "time": timestamp(), "steps": [], "status": "failed"}
    for label, command in steps:
        run = subprocess.run(command, text=True, stdout=subprocess.PIPE,
                             stderr=subprocess.STDOUT, check=False)
        log_path = STATE / f"{label}.log"
        log_path.write_text(run.stdout, encoding="utf-8")
        last = re.search(r"(\d+)% tests passed, (\d+) tests failed out of (\d+)", run.stdout)
        report["steps"].append({"name": label, "exit": run.returncode,
                                "log": str(log_path),
                                "tests_total": int(last.group(3)) if last else None,
                                "tests_failed": int(last.group(2)) if last else None})
        if run.returncode:
            break
    else:
        report["status"] = "passed"
    report["head_unchanged"] = report["commit"] == head(repo)
    if not report["head_unchanged"]:
        report["status"] = "stale: repo head changed during verification"
    write_json(STATE / "verification.json", report)
    return report


def compare(dos: Path, portable_c: Path, width: int, height: int, label: str) -> dict:
    if width <= 0 or height <= 0:
        raise ValueError("width and height must be positive")
    native = dos.read_bytes()
    candidate = portable_c.read_bytes()
    expected = width * height
    if len(native) != expected or len(candidate) != expected:
        raise ValueError(f"both files must contain exactly {expected} indexed pixel bytes")
    matched = sum(a == b for a, b in zip(native, candidate))
    report = {"label": label, "time": timestamp(), "scope": f"{width}×{height} indexed pixels",
              "matched": matched, "compared": expected, "mismatched": expected - matched,
              "dos_sha256": hashlib.sha256(native).hexdigest(),
              "c_sha256": hashlib.sha256(candidate).hexdigest(),
              "method": "direct local byte comparison; input files retained outside dashboard",
              "qualification": "Caller must establish same state, palette, and capture provenance separately"}
    write_json(STATE / "local_diff.json", report)
    return report


def render(repo: Path) -> Path:
    q, counts = queue(repo)
    progress = function_progress(repo)
    rev = head(repo)
    marks = read_json(STATE / "queue_marks.json") or {}
    for item in q:
        annotation = marks.get(item["id"])
        if annotation:
            item["local_review"] = annotation
    verification = read_json(STATE / "verification.json")
    if verification and verification["commit"] != rev:
        verification = {**verification, "status": "stale: commit differs from current repo"}
    evidence = cited_evidence(repo)
    reports_dir = STATE / "reports"
    reports_dir.mkdir(parents=True, exist_ok=True)
    for item in evidence:
        source = repo / item["source"]
        (reports_dir / source.name).write_bytes(source.read_bytes())
    local_diff = read_json(STATE / "local_diff.json")
    data = {"generated": timestamp(), "commit": rev, "summary": counts, "queue": q,
            "function_progress": progress,
            "verification": verification, "published_comparisons": evidence, "local_diff": local_diff}
    write_json(STATE / "snapshot.json", data)
    data["hybrid"] = hybrid_status(repo)
    owner_data = {key: data[key] for key in (
        "generated", "commit", "function_progress", "verification",
        "published_comparisons", "local_diff", "hybrid")}
    payload = json.dumps(owner_data).replace("<", "\\u003c").replace(">", "\\u003e")
    page = """<!doctype html><html lang="en"><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>Poolrad progress</title>
<style>body{font:18px/1.5 system-ui;margin:0 auto;padding:1rem 16px;max-width:980px;background:#101924;color:#f0f5f8}
h1,h2{color:#faf2bb}h1{font-size:2rem;margin:.2rem 0}.cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(240px,1fr));gap:1rem}.card{background:#203141;border:1px solid #48617a;border-radius:8px;padding:1.2rem}
.tiles{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:1rem}@media(max-width:640px){.tiles{grid-template-columns:1fr}}
.kicker{font-size:.8rem;font-weight:800;letter-spacing:.08em;color:#b9cbd8}.tiles .card{padding:.9rem 1.2rem}.big{font-size:3rem;font-weight:800;line-height:1.1}.pct{font-size:1.2rem;color:#a9db7d;font-weight:700}
.num{font-size:2.6rem;font-weight:750}.label{font-weight:700}small,.muted{color:#b9cbd8}.track{height:12px;background:#0d1721;border-radius:8px;overflow:hidden;margin:.8rem 0}.fill{height:100%;background:#a9db7d}
.truth{margin:1rem 0 .4rem;padding:.8rem 1.2rem;border-left:5px solid #faf2bb;background:#18263a;font-weight:700}
a{color:#92d5ff}summary{cursor:pointer;font-weight:700;color:#faf2bb}.warning{color:#ffda86;font-weight:700}
#details{display:none}#details:target{display:block}#details:target~#overview{display:none}nav{margin:.2rem 0 .7rem}#meta{margin:.2rem 0}</style>
<h1>POOLRAD // PORT PROGRESS</h1><p id="meta" class="muted"></p>
<section id="details"><nav><a href="#">&larr; Overview</a></nav>
<p id="ceiling_note" class="muted"></p>
<h2>Playable game</h2><div class="card"><div class="label">First playable C demo: unverified</div><p>Next evidence gate: one reached game route with a same-state DOS/C full-frame comparison. Published row and crop comparisons do not establish that gate.</p></div>
<h2>Running inside the game</h2><div class="card" id="hybrid_detail"></div>
<h2>Build verification</h2><div class="card" id="verification"></div>
<h2>DOS and C comparisons</h2><p>Each comparison has its own run and scope; they cannot be added into frame coverage.</p><div class="cards" id="comparisons"></div>
<p class="muted">The long function candidate list is retained in the research snapshot. It is not the PM assignment queue and does not determine the percentages above.</p></section>
<section id="overview"><nav><a href="#details">Details and evidence &rarr;</a></nav>
<div class="tiles" id="tiles"></div>
<p class="truth">815 is a ceiling, not a denominator; a body counts only when a differential proves registers, flags and all 1 MiB of RAM equal.</p>
<p class="muted">815 is an UPPER BOUND on callable starts, not a verified denominator. 800 was an earlier, looser figure; 815 is the current ceiling.</p></section>
<script id="data" type="application/json">""" + payload + """</script><script>
const d=JSON.parse(document.getElementById('data').textContent);const esc=s=>String(s).replace(/[&<>\\"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','\\"':'&quot;',"'":'&#39;'}[c]));
document.getElementById('meta').textContent=`Generated ${d.generated} | source commit ${d.commit.slice(0,12)}`;
const p=d.function_progress,ready=p.status==='reviewed',h=d.hybrid;
const pct=x=>ready?(p.bound_kind==='upper_bound'?'≥':'')+esc(x)+'% of the '+esc(p.ceiling)+' ceiling':'percentage awaits a reviewed census';
const bar=x=>`<div class="track"><div class="fill" style="width:${ready?Math.max(0,Math.min(100,x)):0}%"></div></div>`;
const tile=(kicker,big,body)=>`<div class="card"><div class="kicker">${kicker}</div><div class="big">${big}</div>${body}</div>`;
const drop=h.verified?Math.round(100*(h.entries_before-h.entries_after)/h.entries_before):null;
document.getElementById('tiles').innerHTML=
 tile('CODE REPLACED',esc(p.strict_full_c),`<div class="pct">${pct(p.strict_percent)}</div>${bar(p.strict_percent)}<small>original game bodies rewritten in strict full C, ${esc(p.without_identity)} of them without a game identity</small>`)+
 tile('IDENTITIES PROVEN',esc(p.verified_identities),`<div class="pct">${pct(p.identity_percent)}</div>${bar(p.identity_percent)}<small>bodies proven to be the game's own code</small>`)+
 (h.verified?tile('RUNNING AS OUR C',esc(h.running_as_c)+' <span class="pct">of '+esc(h.credited_on_route)+'</span>',
   `<div>credited bodies the cold start reaches run as our C inside the real game (${esc(h.c_only)} with the original bytes never executed, ${esc(h.shadow)} in shadow form, where the original still runs first)</div>`+
   `<div class="pct">credited originals executed on the save walk: ${esc(h.entries_before.toLocaleString('en-US'))} &rarr; ${esc(h.entries_after.toLocaleString('en-US'))} (&minus;${drop}%)</div>`+
   `<div class="warning">${esc(h.credited_off_route)} credited bodies are NOT on that route yet.</div>`)
  :tile('RUNNING AS OUR C','?','<div class="warning">A source document changed; re-review before quoting.</div>'))+
 tile('UNKNOWN',p.unknown_ownership===null||p.unknown_ownership===undefined?'?':esc(p.unknown_ownership),`<div>starts with no ownership verdict yet (game or library)</div><div class="warning">So no percentage here is the whole game.</div>`);
document.getElementById('hybrid_detail').innerHTML=h.verified?`The cold start reaches ${esc(h.credited_on_route)} credited bodies; ${esc(h.running_as_c)} run as our C, measured on the save walk that starts with it (${esc(h.c_only)} C-only, ${esc(h.shadow)} shadow, where the original still runs first and its result wins on any mismatch). Credited originals executed on the walk: ${esc(h.entries_before)} unsubstituted, ${esc(h.entries_after)} with the glue. ${esc(h.credited_off_route)} credited bodies are not on the cold start. Sources: `+h.sources.map(esc).join(', ')+'.':'Re-review: a cited number is no longer stated in '+h.sources.map(esc).join(', ')+'.';
document.getElementById('ceiling_note').textContent=ready?'These are minimum function-coverage percentages: the PM-reviewed '+p.ceiling+' is an upper bound that includes bodies whose game ownership is unresolved. It is not a whole-game completion percentage. Numerators: '+p.accounting_source+'. Bound: '+p.evidence_doc+'.':'Function-coverage percentages await a PM-reviewed census of the same original binaries. Whole-game completion is unknown.';
const v=d.verification;document.getElementById('verification').innerHTML=v?`<b>${esc(v.status)}</b> at ${esc(v.time)} on ${esc(v.commit.slice(0,12))}<br>`+v.steps.map(s=>`${esc(s.name)}: exit ${s.exit}`+(s.tests_total!==null?`, ${s.tests_total-s.tests_failed}/${s.tests_total} CTests`:'')).join('<br>'):'Not run on this dashboard. Use <code>python3 tools/dashboard/dashboard.py verify</code>.';
let evidence=d.published_comparisons.map(x=>`<div class="card"><b>${esc(x.label)}</b><br>${esc(x.scope)}<br>${x.matched===null?'Source claim changed; re-review':`${x.matched}/${x.compared} matched`}<br><small>${esc(x.method)}</small><br><a href="${esc('state/reports/'+x.source.split('/').pop())}">source report</a></div>`);
if(d.local_diff){let x=d.local_diff;evidence.push(`<div class="card"><b>${esc(x.label)}</b><br>${esc(x.scope)}<br>${x.matched}/${x.compared} matched; ${x.mismatched} mismatched<br><small>${esc(x.method)} at ${esc(x.time)}</small></div>`)}
document.getElementById('comparisons').innerHTML=evidence.join('');
</script></html>"""
    output = HERE / "dashboard.html"
    output.write_text(page, encoding="utf-8")
    return output


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repo", type=Path, default=DEFAULT_REPO)
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("render")
    sub.add_parser("verify")
    diff = sub.add_parser("compare")
    diff.add_argument("--dos", type=Path, required=True)
    diff.add_argument("--c", type=Path, required=True)
    diff.add_argument("--width", type=int, required=True)
    diff.add_argument("--height", type=int, required=True)
    diff.add_argument("--label", required=True)
    queue_mark = sub.add_parser("mark")
    queue_mark.add_argument("--id", required=True)
    queue_mark.add_argument("--status", required=True,
                            choices=["watch", "needs-evidence", "ready-for-review", "blocked", "archived"])
    queue_mark.add_argument("--note", default="")
    args = parser.parse_args()
    repo = args.repo.resolve()
    if args.action == "verify":
        print(json.dumps(verify(repo), indent=2))
    elif args.action == "compare":
        print(json.dumps(compare(args.dos, args.c, args.width, args.height, args.label), indent=2))
    elif args.action == "mark":
        print(json.dumps(mark(repo, args.id, args.status, args.note), indent=2))
    print(render(repo))


if __name__ == "__main__":
    main()
