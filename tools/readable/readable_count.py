#!/usr/bin/env python3
"""How many of the credited routines have READABLE C (rule and limits: docs/re/READABLE_C.md).

docs/re/readable_c.csv has one row per credited routine. The columns id, credited_file and credited_symbol are
kept by hand; kind and the classification basis are computed from the C itself. Validated batch gate matrices
can annotate that basis with A-LIMITED test scope; this never determines the classification:

  machine     one case per instruction, or a register machine of its own: C outside the shared dos16.h form
              that keeps CPU registers, return addresses and flags by hand (also when the credited function
              only hands over to such a one)
  borderline  the dos16.h form, but it reads FLAGS
  readable    everything else: structured C with conditions on values, or C without registers

Every read of FLAGS counts, also in an assignment, a ?:, a macro or a header of the repository. It is allowed only with
its reason in a comment in front of it, in the same statement:
    if (/* FLAGS: carry of the 32-bit sum */ flag_c(c))

    python3 tools/readable/readable_count.py --write   # kind, basis and docs/re/readable_progress.json
    python3 tools/readable/readable_count.py --check   # exit 1 when they are stale
"""
import argparse
import csv
import io
import json
import re
import sys
from collections import Counter
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/overlay"))
from model_sources import SOURCE_ROOTS  # noqa: E402
import start_unit_rows  # noqa: E402  (the one spelling of the two unit 16h routines)

TABLE, PROGRESS = "docs/re/readable_c.csv", "docs/re/readable_progress.json"
STRICT, TOPLINE = "docs/re/strict_full_c_addresses.csv", "docs/re/progress.json"
FIELDS = ["id", "kind", "credited_file", "credited_symbol", "basis"]
REGISTER = re.compile(r"(?:->|\.)(?:ax|bx|cx|dx|si|di|bp|sp|flags|ip|es|ds|cs|ss|al|ah|bl|bh|cl|ch|dl|dh)\b")
# the register itself, the accessors of dos16.h, and the usual names of single bits
FLAGS = re.compile(r"(?:->|\.)flags\b|\bflag_[acdiopsz]\s*\(|\b(?:zf|cf|sf|of)\b|\b\w*_(?:ZF|CF|SF|OF)\b")
FLAGS_WRITE = re.compile(r"(?:->|\.)flags\s*(?:[&|^]?=)(?!=)")
INCLUDE = re.compile(r'(?m)^[ \t]*#[ \t]*include[ \t]+"([^"]+)"')
BY_IP = re.compile(r"\[[^\]]*(?:->|\.)ip\b")
ADDRESS_CASE = re.compile(r"\bcase\s+0x[0-9A-Fa-f]{3,4}[uU]?\s*:")
CALL = re.compile(r"\b(\w+)\s*\(")
ALLOWED = " FLAGS_ALLOWED_BY_COMMENT "


def strip(text):
    """Code without comments and strings; a FLAGS reason becomes a mark."""
    def one(m):
        if m[0].startswith("/*"):
            mark = ALLOWED if re.match(r"/\*\s*FLAGS:\s*\w", m[0]) else " "
            return mark + "\n" * m[0].count("\n")
        return " " if m[0].startswith("//") else '""'
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', one, text, flags=re.S).replace("\\\n", " ")


HANDLER = re.compile(r"\bDOS16_HANDLER\w*\s*\(\s*(\w+)\s*,[^,]*,\s*(\w+)")


def definitions(code):
    """Yield top-level bodies before combining helpers or indexing by name."""
    depth, start, opened = 0, 0, 0
    for i, ch in enumerate(code):
        if ch == "{":
            if depth == 0:
                head, opened = code[start:i].rstrip(), i
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0:
                if head.endswith(")"):
                    level, q = 0, len(head)
                    while q:
                        q -= 1
                        level += (head[q] == ")") - (head[q] == "(")
                        if level == 0:
                            break
                    name = re.search(r"(\w+)\s*$", head[max(0, q - 120):q])
                    if name:
                        yield name[1], code[opened:i + 1]
                start = i + 1
        elif ch == ";" and depth == 0:
            start = i + 1


def check_locations(root, rows):
    """Each stable ID must have exactly one definition of its credited symbol.

    Look in both trees, including unlisted files. A declaration, header helper,
    address in a comment or differently named trial is not a definition.
    """
    root = Path(root).resolve()
    found = {r["credited_symbol"]: [] for r in rows}
    if len(found) != len(rows):
        raise ValueError("multiple IDs claim the same credited symbol")
    for folder in SOURCE_ROOTS:
        for path in sorted((root / folder).rglob("*.c")):
            rel = path.relative_to(root).as_posix()
            if path.resolve() != path:
                raise ValueError(f"non-local model source: {rel}")
            text = path.read_text(errors="replace")
            if not any(m[0] in found for m in re.finditer(r"\b\w+", text)):
                continue
            code = re.sub(r"(?m)^[ \t]*#.*$", "", strip(text))
            bodies = [name for name, _ in definitions(code)]
            for name in bodies:
                if name in found:
                    found[name].append(rel)
            for match in HANDLER.finditer(code):
                if match[1] in found:
                    if match[2] not in bodies:
                        raise ValueError(f"{rel}: no body for {match[1]} ({match[2]})")
                    found[match[1]].append(rel)
    for row in rows:
        symbol = row["credited_symbol"]
        if found[symbol] != [row["credited_file"]]:
            raise ValueError(f"{row['id']}: expected one definition of {symbol} in "
                             f"{row['credited_file']}, found {found[symbol]}")


@lru_cache(maxsize=None)
def parse(root, rel):
    """(functions, function-like and other macros, dos16 handler names, is dos16 form) of one C file."""
    text = (Path(root) / rel).read_text(errors="replace")
    code = strip(text)
    macros = {m[1]: m[2] for m in re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)(?:\([^)]*\))?[ \t]*(.*)$", code)}
    code = re.sub(r"(?m)^[ \t]*#.*$", "", code)
    functions = dict(definitions(code))
    handlers = {m[1]: m[2] for m in HANDLER.finditer(code)}
    # helpers and macros of the repository's own headers belong to the row; dos16.h is the shared form itself
    for name in INCLUDE.findall(text):
        for folder in (str(Path(rel).parent), "include", "src/recovered"):
            header = Path(folder) / name
            if Path(name).name != "dos16.h" and (Path(root) / header).is_file():
                more = parse(root, header.as_posix())
                functions, macros = {**more[0], **functions}, {**more[1], **macros}
                break
    return functions, macros, handlers, bool(handlers) or '"dos16.h"' in text


def flag_reads(code):
    """The reads of FLAGS that have no reason in front of them in the same statement."""
    out = []
    for m in FLAGS.finditer(code):
        if FLAGS_WRITE.match(code, m.start()):
            continue
        before = re.split(r"[;{}]", code[max(0, m.start() - 400):m.start()])[-1]
        if ALLOWED.strip() not in before:
            out.append(m[0])
    return out


def closure(functions, macros, name):
    """The text of a function and of everything in the same file that it calls."""
    seen, todo, out = set(), [name], []
    while todo:
        n = todo.pop()
        body = functions.get(n, macros.get(n))
        if n in seen or body is None:
            continue
        seen.add(n)
        out.append(body)
        todo += [x for x in re.findall(r"\b\w+\b", body) if x not in seen and (x in functions or x in macros)]
    return ";\n".join(out)


def conditions(code):
    for m in re.finditer(r"\b(if|while|for|switch)\s*\(", code):
        i, depth = m.end(), 1
        while depth and i < len(code):
            depth += (code[i] == "(") - (code[i] == ")")
            i += 1
        yield m[1], code[m.end():i - 1]


@lru_cache(maxsize=None)
def where(root):
    """Function name -> file, for functions that a credited one hands over to."""
    out = {}
    for p in sorted((Path(root) / "src").rglob("*.c")):
        for m in re.finditer(r"(?m)^[A-Za-z_][\w \t*]*?\b(pr_\w+)\s*\([^;{}]*\)\s*\{", p.read_text(errors="replace")):
            out.setdefault(m[1], p.relative_to(root).as_posix())
    return out


def classify(root, row_id, rel, symbol, seen=()):
    functions, macros, handlers, dos16 = parse(str(root), rel)
    name = handlers.get(symbol, symbol)
    if name not in functions:
        raise ValueError(f"{row_id}: {symbol} is not defined in {rel}")
    code = closure(functions, macros, name)
    conds = list(conditions(code))
    if len(ADDRESS_CASE.findall(code)) >= 3 or any(
            k == "switch" and re.search(r"\b(?:pc|ip)\s*$", c.strip()) for k, c in conds):
        return "machine", "one case per instruction"
    if BY_IP.search(code):
        return "machine", "a table indexed by IP"
    if not dos16 and len(REGISTER.findall(code)) >= 5:
        return "machine", "register machine of its own"
    offset = row_id.rsplit("_", 1)[1].lower()
    for other in sorted(set(CALL.findall(functions[name]))):
        # a routine may call another credited one; it is a handoff when it does nothing else, or names the same offset
        handoff = offset in other.lower() or functions[name].count(";") <= 3
        if other in functions or other in seen or not handoff or other not in where(str(root)):
            continue
        if classify(root, row_id, where(str(root))[other], other, (*seen, symbol))[0] == "machine":
            return "machine", f"hands over to {other}, a register machine"
    reads = flag_reads(code)
    if reads:
        return "borderline", f"reads FLAGS {len(reads)} times without a reason"
    return "readable", "dos16 form, conditions on values" if dos16 else "no register machine"


def scope_items(text, pattern, field, path, rid):
    """Normalize an empty/none field, otherwise require unique ordered addresses."""
    values = [] if text.strip() in ("", "none") else text.split()
    if values != sorted(set(values)) or any(not re.fullmatch(pattern, a) for a in values):
        raise ValueError(f"{path.name}: invalid {field} for {rid}")
    return values


def limited_scopes(root):
    """Read measured gaps and explicit domain exclusions, not unreachable proofs.

    A domain_exclusion is ``ADDR [ADDR...]: condition and limit``. The
    independent reading binds the meaning; this parser checks its shape.
    """
    address = r"[0-9A-F]{4}"
    result = {}
    for path in sorted((root / "docs/re").glob("readable_batch_*_gates.csv")):
        with path.open(newline="") as f:
            for row in csv.DictReader(f):
                rid = row["id"]
                domain = row.get("domain_exclusion") or ""
                if row["disposition"] != "A-LIMITED":
                    if domain:
                        raise ValueError(f"{path.name}: domain_exclusion requires A-LIMITED for {rid}")
                    continue
                if rid in result:
                    raise ValueError(f"{path.name}: duplicate A-LIMITED scope for {rid}")
                directions = scope_items(row.get("exact_open_directions") or "", address + r":(?:taken|fallthrough)",
                                         "open directions", path, rid)
                refusals = scope_items(row.get("exact_open_refusals") or "", address, "open refusals", path, rid)
                exact = row.get("exact_unrun_starts") or ""
                unrun = scope_items(exact, address, "named-unrun ledger scope", path, rid)
                # Batch 5's existing annotation is directions-only, even for
                # its named-unrun rows. Never hide a new start-only scope.
                legacy = path.name == "readable_batch_5_gates.csv" and directions
                named = not legacy and (row.get("group") == "unrun-instruction A-LIMITED" or unrun)
                starts = row.get("ledger_unrun_starts") or ""
                reading = row.get("ledger_unrun_reading") or ""
                ref = row.get("reader_ref") or ""
                bound_reader = bool(ref.strip()) and ref == " ".join(ref.split())
                parts = ["open directions: " + " ".join(directions)] if directions else []
                if named or starts or reading:
                    if (not unrun or starts != exact or starts != " ".join(unrun)
                            or not bound_reader or reading != ref):
                        raise ValueError(f"{path.name}: invalid named-unrun ledger scope for {rid}")
                    parts.extend(("unrun instruction starts: " + starts, "both outcomes: " + reading))
                if refusals:
                    if not bound_reader:
                        raise ValueError(f"{path.name}: open refusals need a reader binding for {rid}")
                    parts.append("unrun refusal sites: " + " ".join(refusals))
                if domain:
                    m = re.fullmatch(rf"({address}(?: {address})*): (.+)", domain)
                    if (not m or domain != " ".join(domain.split()) or not re.search(r"\w", m[2])
                            or m[1].split() != sorted(set(m[1].split())) or not bound_reader):
                        raise ValueError(f"{path.name}: invalid domain_exclusion for {rid}")
                    parts.append("domain exclusion: " + domain)
                if not parts:
                    raise ValueError(f"{path.name}: A-LIMITED requires an open gap or domain exclusion for {rid}")
                result[rid] = "; ".join(parts)
    return result


def build(root):
    """(table text, progress text, counts) as they should be; ValueError when the hand-kept columns are wrong."""
    root = Path(root)
    with (root / TABLE).open(newline="") as f:
        rows = list(csv.DictReader(f))
    ids = [r["id"] for r in rows]
    with (root / STRICT).open(newline="") as f:
        credited = [r["id"] for r in start_unit_rows.check_spelling(list(csv.DictReader(f)), "strict_full_c_addresses.csv")]
    if ids != sorted(set(ids)) or set(ids) != set(credited):
        raise ValueError(f"{TABLE} must list every credited routine once, sorted; "
                         f"wrong: {sorted(set(ids) ^ set(credited))[:5]}")
    check_locations(root, rows)
    limited = limited_scopes(root)
    if limited.keys() - set(ids):
        raise ValueError(f"A-LIMITED scope for uncredited rows: {sorted(limited.keys() - set(ids))}")
    for r in rows:
        r["kind"], r["basis"] = classify(root, r["id"], r["credited_file"], r["credited_symbol"])
        if r["id"] in limited:
            if r["kind"] != "readable":
                raise ValueError(f"A-LIMITED scope for a non-readable row: {r['id']}")
            r["basis"] += "; A-LIMITED " + limited[r["id"]]
    out = io.StringIO()
    w = csv.DictWriter(out, FIELDS, lineterminator="\n")
    w.writeheader()
    w.writerows(rows)
    counts = Counter(r["kind"] for r in rows)
    total = json.loads((root / TOPLINE).read_text())["locked_denominator"]
    progress = json.dumps({"readable_c_callables": counts["readable"], "locked_denominator": total}, indent=2) + "\n"
    return out.getvalue(), progress, counts


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--write", action="store_true")
    action.add_argument("--check", action="store_true")
    parser.add_argument("--root", type=Path, default=ROOT)
    args = parser.parse_args()
    try:
        table, progress, counts = build(args.root)
    except (ValueError, OSError) as e:
        print(f"READABLE COUNT ERROR: {e}")
        return 1
    print(", ".join(f"{counts[k]} {k}" for k in ("readable", "borderline", "machine")))
    if args.write:
        (args.root / TABLE).write_text(table)
        (args.root / PROGRESS).write_text(progress)
        return 0
    stale = [p for p, want in ((TABLE, table), (PROGRESS, progress))
             if not (args.root / p).is_file() or (args.root / p).read_text() != want]
    if stale:
        print(f"READABLE COUNT STALE: {', '.join(stale)}; run tools/readable/readable_count.py --write")
    return 1 if stale else 0


if __name__ == "__main__":
    sys.exit(main())
