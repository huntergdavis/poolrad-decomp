#!/usr/bin/env python3
"""Collect UNKNOWN and GUESS comments from the readable C ledger's sources."""

import argparse
import csv
import io
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUTPUT = 'docs/re/unknown_names.csv'
LEDGER = 'docs/re/readable_c.csv'
FIELDS = ('address_or_field', 'unit', 'file', 'line', 'observed', 'guess', 'reason')
# Consume literals before looking for comment delimiters inside them.
TOKEN = re.compile(r'''/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*' ''', re.S | re.X)
MARK = re.compile(r'\b(UNKNOWN|GUESS)\s*:\s*')
UNKNOWN = re.compile(r'([\w:+-]+)\s+-\s+(.+)')
GUESS = re.compile(r'(.+?);\s+because\s+(.+)')


def markers(text, source):
    """Yield (line, label, observation, guess, reason) for marked comments."""
    line, cursor = 1, 0
    for token in TOKEN.finditer(text):
        line += text.count('\n', cursor, token.start())
        cursor = token.start()
        comment = token[0]
        if not comment.startswith('/'):
            continue
        raw = comment[2:-2] if comment.startswith('/*') else comment[2:]
        cleaned = re.sub(r'(?m)^\s*\*(?!/)[ \t]?', ' ', raw)
        marks = list(MARK.finditer(cleaned))
        if not marks:
            continue
        # Recover exact source lines before whitespace folding.
        source_marks = list(MARK.finditer(raw))
        assert len(source_marks) == len(marks)
        current = None
        for i, mark in enumerate(marks):
            where = line + raw.count('\n', 0, source_marks[i].start())
            end = marks[i + 1].start() if i + 1 < len(marks) else len(cleaned)
            clause = ' '.join(cleaned[mark.end():end].split())
            error = ValueError(f'{source}:{where}: malformed or unpaired {mark[1]} comment')
            if mark[1] == 'UNKNOWN':
                match = UNKNOWN.fullmatch(clause)
                if not match:
                    raise error
                if current:
                    yield tuple(current)
                current = [where, *match.groups(), '', '']
            else:
                match = GUESS.fullmatch(clause)
                if not current or not match or current[3]:
                    raise error
                current[3:] = match.groups()
        if current:
            yield tuple(current)


def address(label, row_ids):
    """Normalize call and DS labels while preserving local field spellings."""
    if m := re.fullmatch(r'call_([0-9A-Fa-f]{4})_([0-9A-Fa-f]{4})', label):
        return f'{m[1].upper()}:{m[2].upper()}'
    if m := re.fullmatch(r'call_near_([0-9A-Fa-f]{4})', label):
        return f'+{m[1].upper()}'
    if m := re.fullmatch(r'DS_([0-9A-Fa-f]{4})', label):
        return f'DS:{m[1].upper()}'
    if label == 'purpose' and len(row_ids) == 1:
        return f'+{next(iter(row_ids)).rsplit("_", 1)[1]} (purpose)'
    return label


def build(root):
    files = defaultdict(set)
    with (root / LEDGER).open(newline='', encoding='utf-8') as f:
        for row in csv.DictReader(f):
            if row['kind'] == 'readable':
                files[row['credited_file']].add(row['id'])
    out = io.StringIO(newline='')
    writer = csv.writer(out, lineterminator='\n')
    writer.writerow(FIELDS)
    for file, ids in sorted(files.items()):
        units = sorted({rid.rsplit('_', 1)[0].removeprefix('OVL_').replace('RES_', 'RES:') for rid in ids})
        for line, label, observed, guess, reason in markers((root / file).read_text(encoding='utf-8'), file):
            writer.writerow((address(label, ids), '/'.join(units), file, line, observed, guess, reason))
    return out.getvalue()


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--write', action='store_true')
    mode.add_argument('--check', action='store_true')
    parser.add_argument('--root', type=Path, default=ROOT)
    args = parser.parse_args(argv)
    path = args.root / OUTPUT
    try:
        expected = build(args.root).encode('utf-8')
        if args.write:
            path.write_bytes(expected)
        elif not path.is_file() or path.read_bytes() != expected:
            print(f'{OUTPUT} is stale; run tools/readable/unknown_names.py --write', file=sys.stderr)
            return 1
    except (OSError, ValueError) as exc:
        print(f'UNKNOWN NAMES ERROR: {exc}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
