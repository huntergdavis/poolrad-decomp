#!/usr/bin/env python3
"""Regenerable flag-semantics census: every static model helper that writes a FLAGS value has a row.

A helper is a `static` function whose body assigns to `flags` (`flags &=`, `flags |=`, `flags =`, also a local `flags`).
Helpers that are identical modulo struct type names, the `cpu->`/`c->`-style accessor name, comments and whitespace share one row, keyed by the md5 of the normalized body,
so a copy of an already classified helper needs no new row and a CHANGED body needs a fresh verdict.

  flag_census.py --check   exit 1 if a helper has no row or its row is UNCLASSIFIED (the CI-able gate)
  flag_census.py --carry-from REV   after editing helper bodies, keep each row on its edited helper (matched by file and
                           function against REV's tree) and mark disagree rows FIXED; then run --regen
  flag_census.py --regen   refresh the files/n_helpers columns, drop rows no helper matches, add UNCLASSIFIED rows

The classified_by column says who read the helper against the pinned source ("agent only" = a read-only sub-agent; "agent + body
hand-read when fixed" = the body was also read and edited by hand). The verdict columns are written by a person after reading the PINNED DOSBox-X source (stored FillFlags rule; see
docs/re/FLAG_SEMANTICS_CENSUS.md). The branched_on column needs the original bytes (resources/) and is kept as data.
"""
import argparse
import csv
import hashlib
import re
import sys
from pathlib import Path

from model_sources import SOURCE_ROOTS, census_files

ROOT = Path(__file__).resolve().parents[2]
TSV = ROOT / "docs/re/FLAG_SEMANTICS_CENSUS.tsv"
COLUMNS = ["hash", "n_helpers", "files", "instruction", "assumed_rule", "pinned_rule_and_citation", "agent_verdict",
           "stored_flags_verdict(FillFlags)", "detail", "classified_by", "branched_on"]
# Between ")" and "{" a definition may carry whitespace, newlines and comments: "static T f(args)   /* note */" with
# "{" on the next line was invisible to the census (29 helpers in 21 files, par-d2 i23004). A block comment is
# matched without re.S, so it cannot run past its own "*/" into the next function; a ";" still ends a prototype.
GAP = r"(?:\s|/\*(?:[^*]|\*(?!/))*\*/|//[^\n]*)*"
FUNCTION = re.compile(r"^static\s+[A-Za-z0-9_ \*]+?\b([A-Za-z0-9_]+)\s*\(([^)]*)\)" + GAP + r"\{", re.M)
# Non-static definitions too: a body function that computes FLAGS inline (OVL_005E_0E52, PM i21766) was invisible
# to a static-only scan. Unindented, not a declaration, not a control statement.
PUBLIC = re.compile(r"^(?!static\b)(?:[A-Za-z_][A-Za-z0-9_]*[ \t\*]+)+([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{)]*)\)" + GAP + r"\{", re.M)
WRITES_FLAGS = re.compile(r"\bflags\s*(?:&=|\|=|\^=|=(?!=))")
UNCLASSIFIED = "UNCLASSIFIED"


def normalize(body):
    n = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    n = re.sub(r"//.*", "", n)
    n = re.sub(r"\b(cpu|c|st|state|m|h)->", "X->", n)
    n = re.sub(r"pr_[a-z0-9_]+|cpu_t|machine", "T", n)
    n = re.sub(r"^static [^\(]*\(", "static F(", n)
    n = re.sub(r"^(?!static )[^\(]*\(", "public F(", n)   # non-static bodies: own prefix, static hashes unchanged
    return re.sub(r"\s+", "", n)


DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)(\([^)]*\))?[ \t]*((?:[^\n\\]|\\\n|\\.)*)", re.M)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"]', re.M)
IDENT = re.compile(r"\b[A-Za-z_][A-Za-z0-9_]*\b")


def macro_env(path, root=ROOT):
    """#define name -> normalized definition, from the file and every file it #includes directly (one level deep).

    The census hash covers these definitions for the macros a body names, because a flag rule can live in a macro:
    OVL_0025_0756's AF fix was a #define edit that the body text never showed (census #1464 family 1). Limits: only
    one include level, no conditional compilation (#ifdef branches are all read), and a later #define wins."""
    root = Path(root)
    texts = [path.read_text()]
    for name in INCLUDE.findall(texts[0]):
        for base in (path.parent, root / "include", root / "src/recovered"):
            candidate = base / name
            if candidate.is_file():
                texts.append(candidate.read_text())
                break
    env = {}
    for text in texts:
        for m in DEFINE.finditer(text):
            value = re.sub(r"/\*.*?\*/", "", (m.group(2) or "") + m.group(3), flags=re.S)
            env[m.group(1)] = re.sub(r"\s+", "", re.sub(r"//.*", "", value.replace("\\\n", " ")))
    return env


def digest_of(body, env):
    """md5 of the normalized body; a body that names macros also covers their definitions (macro-free bodies keep
    exactly the hash they had before macros were covered)."""
    used = sorted(set(IDENT.findall(re.sub(r"/\*.*?\*/", "", body, flags=re.S))) & set(env))
    key = normalize(body)
    if used:
        key += "|" + ";".join(f"{name}={env[name]}" for name in used)
    return hashlib.md5(key.encode()).hexdigest()


def helpers(root=ROOT):
    """Yield (file name, function name, body, hash) for every flag-writing function (static or not)."""
    for key, path in census_files(root):
        text = path.read_text()
        env = macro_env(path, root)
        for m in sorted(list(FUNCTION.finditer(text)) + list(PUBLIC.finditer(text)), key=lambda x: x.start()):
            i, depth = m.end(), 1
            while depth and i < len(text):
                depth += (text[i] == "{") - (text[i] == "}")
                i += 1
            body = text[m.start():i]
            if WRITES_FLAGS.search(body):
                yield key, m.group(1), body, digest_of(body, env)


def groups(root=ROOT):
    found = {}
    for name, function, _, digest in helpers(root):
        found.setdefault(digest, []).append((name, function))
    return found


def read_rows(path=TSV):
    with open(path, newline="") as handle:
        return {row["hash"]: row for row in csv.DictReader(handle, delimiter="\t")}


def write_rows(rows, path=TSV):
    with open(path, "w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=COLUMNS, delimiter="\t", lineterminator="\n", restval="")
        writer.writeheader()
        for digest in sorted(rows, key=lambda d: (rows[d]["files"], d)):
            writer.writerow(rows[digest])


def gaps(root=ROOT, path=TSV):
    """(helpers with no row, helpers whose row is UNCLASSIFIED)."""
    rows, found = read_rows(path), groups(root)
    missing = sorted((f, fn) for d, members in found.items() if d not in rows for f, fn in members)
    pending = sorted((f, fn) for d, members in found.items() if d in rows and rows[d]["agent_verdict"] == UNCLASSIFIED
                     for f, fn in members)
    return missing, pending


def regen(root=ROOT, path=TSV):
    rows, found = (read_rows(path) if Path(path).exists() else {}), groups(root)
    out, dropped = {}, 0
    for digest, members in found.items():
        row = dict(rows.get(digest) or {c: "" for c in COLUMNS})
        if not row["agent_verdict"]:
            row.update(agent_verdict=UNCLASSIFIED, **{"stored_flags_verdict(FillFlags)": UNCLASSIFIED,
                                                       "branched_on": "not scanned (new row)"})
        row["classified_by"] = row.get("classified_by") or "agent only"
        row.update(hash=digest, n_helpers=str(len(members)), files=" ".join(sorted({f for f, _ in members})))
        if not row["instruction"]:
            row["instruction"] = ", ".join(sorted({fn for _, fn in members}))[:80]
        out[digest] = row
    dropped = len(set(rows) - set(out))
    write_rows(out, path)
    return len(out), dropped, sum(1 for r in out.values() if r["agent_verdict"] == UNCLASSIFIED)


def rev_digests(rev, root=ROOT):
    """{(file, function): hash} for every flag-writing helper as of `rev`.

    The archive must include `include/` as well as the model roots: since the hash covers the #defines a body names,
    from its file and its direct includes, an old tree without the headers gives bodies that name a header macro a
    different hash, and `--carry-from` silently skipped their rows (four non-static rows were carried by hand)."""
    import subprocess
    import tarfile
    import io
    import tempfile
    # Older revisions predate some roots. Only pass existing trees to archive.
    git = ["git", "-C", str(root)]
    folders = subprocess.check_output(git + ["ls-tree", "-d", "--name-only", rev, "--", *SOURCE_ROOTS],
                                      text=True).splitlines()
    blob = subprocess.run(git + ["archive", rev, *folders, "include"], check=True,
                          capture_output=True).stdout
    with tempfile.TemporaryDirectory() as tmp:
        tarfile.open(fileobj=io.BytesIO(blob)).extractall(tmp)
        return {(f, fn): d for f, fn, _, d in helpers(Path(tmp))}


def carry_from(rev, root=ROOT, path=TSV):
    """Move rows whose helper body changed since `rev` onto the new hash (matched by file and function)."""
    old = rev_digests(rev, root)
    new = {(f, fn): d for f, fn, _, d in helpers(root)}
    rows, moved = read_rows(path), 0
    for key, od in old.items():
        nd = new.get(key)
        if not nd or nd == od or od not in rows:
            continue
        row = dict(rows[od])
        row["hash"] = nd
        if row["stored_flags_verdict(FillFlags)"].startswith("disagree"):
            row["stored_flags_verdict(FillFlags)"] = "FIXED to pinned stored flags"
        rows.setdefault(nd, row)
        moved += 1
    for od in {old[k] for k in old if new.get(k) not in (None, old[k])}:
        if od in rows and od not in set(new.values()):
            del rows[od]
    write_rows(rows, path)
    return moved


def main(argv=None):
    p = argparse.ArgumentParser()
    p.add_argument("--check", action="store_true")
    p.add_argument("--regen", action="store_true")
    p.add_argument("--carry-from", metavar="REV")
    a = p.parse_args(argv)
    if a.carry_from:
        print(f"{carry_from(a.carry_from)} rows carried from {a.carry_from}")
    if a.regen:
        rows, dropped, pending = regen()
        print(f"{rows} rows written, {dropped} stale rows dropped, {pending} UNCLASSIFIED")
    missing, pending = gaps()
    for f, fn in missing:
        print(f"NO ROW: {f}:{fn}")
    for f, fn in pending:
        print(f"UNCLASSIFIED: {f}:{fn}")
    if a.check or a.regen:
        print(f"census gaps: {len(missing)} without a row, {len(pending)} unclassified")
    return 1 if (a.check and (missing or pending)) else 0


if __name__ == "__main__":
    sys.exit(main())
