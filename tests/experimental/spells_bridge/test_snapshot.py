#!/usr/bin/env python3
"""Positive and negative binding controls in throwaway repositories, on both filemode settings."""
import os
from pathlib import Path
import subprocess
import tempfile

import snapshot as s

HERE = Path(__file__).resolve().parent
WORK = HERE.parents[2] / 'resources'
passed = [0]


def run(repo, *args, stdin=None):
    return subprocess.run(['git', '-C', str(repo), *args], check=True, capture_output=True, input=stdin).stdout


def refuse(expected, fn, *args):
    try:
        fn(*args)
    except s.Unbound as exc:
        if expected not in str(exc):
            raise SystemExit(f'wrong refusal: wanted {expected!r}, got {exc}')
        passed[0] += 1
    else:
        raise SystemExit('negative control passed: ' + expected)


def check(ok, name):
    if not ok:
        raise SystemExit('failed: ' + name)
    passed[0] += 1


def fresh(folder, filemode):
    repo = Path(folder)
    run(repo, 'init', '-q')
    for k, v in (('core.filemode', filemode), ('user.name', 'control'), ('user.email', 'control@example.invalid'),
                 ('commit.gpgsign', 'false'), ('core.autocrlf', 'false')):
        run(repo, 'config', '--local', k, v)
    (repo / 'd').mkdir()
    for name, text in (('d/a.h', 'old header\n'), ('d/lock.json', 'old lock\n'), ('d/other.yml', 'other\n'), ('run.sh', 'x\n')):
        (repo / name).write_text(text)
        os.chmod(repo / name, 0o644)
    os.chmod(repo / 'run.sh', 0o755)
    run(repo, 'add', '.')
    run(repo, 'update-index', '--chmod=+x', 'run.sh')
    run(repo, 'commit', '-qm', 'pin')
    return repo, run(repo, 'rev-parse', 'HEAD').decode().strip()


def controls(filemode):
    with tempfile.TemporaryDirectory(dir=WORK) as box:
        box = Path(box)
        (box / 'r').mkdir()
        repo, pin = fresh(box / 'r', filemode)
        old = s.tree(repo, pin)
        names = sorted(old)
        check(s.bind_checkout(repo, names) == old, 'clean checkout binds')
        check(old['run.sh'][0] == '100755' and old['d/a.h'][0] == '100644', 'modes are read from the tree')
        check(old['d/a.h'][1] == run(repo, 'hash-object', 'd/a.h').decode().strip(), 'blob ID is the Git ID')

        s.materialize(repo, old, box / 'snap')
        for label, spoil, undo in (
                ('snapshot file changed', lambda: (box / 'snap/d/a.h').write_text('x'), lambda: (box / 'snap/d/a.h').write_text('old header\n')),
                ('snapshot file changed', lambda: os.chmod(box / 'snap/d/a.h', 0o755), lambda: os.chmod(box / 'snap/d/a.h', 0o644)),
                ('snapshot file set changed', lambda: (box / 'snap/extra').write_text(''), lambda: (box / 'snap/extra').unlink())):
            spoil()
            refuse(label, s.verify, box / 'snap', old)
            undo()
        s.verify(box / 'snap', old)

        # The working executable bit alone, which core.filemode=false hides from git diff.
        os.chmod(repo / 'd/other.yml', 0o755)
        check((not run(repo, 'diff', pin, '--', 'd/other.yml')) == (filemode == 'false'), 'git diff behaves as the issue says')
        refuse('working file differs', s.bind_checkout, repo, names)
        os.chmod(repo / 'd/other.yml', 0o654)
        refuse('ambiguous executable class', s.bind_checkout, repo, names)
        os.chmod(repo / 'd/other.yml', 0o644)

        # Changed staged content with the working file restored.
        (repo / 'd/other.yml').write_text('changed\n')
        run(repo, 'add', 'd/other.yml')
        (repo / 'd/other.yml').write_text('other\n')
        refuse('index differs from HEAD', s.bind_checkout, repo, names)
        run(repo, 'reset', '-q')
        run(repo, 'update-index', '--chmod=+x', 'd/other.yml')
        refuse('index differs from HEAD', s.bind_checkout, repo, names)
        run(repo, 'reset', '-q')

        # An edit that the index is told to ignore.
        run(repo, 'update-index', '--assume-unchanged', 'd/other.yml')
        (repo / 'd/other.yml').write_text('hidden\n')
        refuse('working file differs', s.bind_checkout, repo, names)
        (repo / 'd/other.yml').write_text('other\n')
        run(repo, 'update-index', '--no-assume-unchanged', 'd/other.yml')

        # Unmerged stages, a link, a missing file and an untracked path.
        oid = old['d/other.yml'][1]
        run(repo, 'update-index', '--index-info', stdin=(
            f'0 {"0" * 40}\td/other.yml\n' + ''.join(f'100644 {oid} {n}\td/other.yml\n' for n in (1, 2, 3))).encode())
        refuse('unmerged or absent', s.bind_checkout, repo, names)
        run(repo, 'reset', '-q')
        (repo / 'd/other.yml').rename(repo / 'kept')
        refuse('missing or linked', s.bind_checkout, repo, names)
        (repo / 'd/other.yml').symlink_to('../kept')
        refuse('missing or linked', s.bind_checkout, repo, names)
        (repo / 'd/other.yml').unlink()
        (repo / 'kept').rename(repo / 'd/other.yml')
        refuse('not tracked at HEAD', s.bind_checkout, repo, [*names, 'absent'])
        (repo / 'd').rename(repo / 'real')
        (repo / 'd').symlink_to('real')
        refuse('parent is not a real directory', s.bind_checkout, repo, names)
        (repo / 'd').unlink()
        (repo / 'real').rename(repo / 'd')

        # A later paired move: only the exact pair is admitted; the pin still materializes.
        (repo / 'd/a.h').write_text('new header\n')
        run(repo, 'commit', '-qam', 'half')
        half = s.bind_checkout(repo, names)
        (repo / 'd/lock.json').write_text('new lock\n')
        run(repo, 'commit', '-qam', 'pair')
        pair = s.bind_checkout(repo, names)
        moves = {'move': {p: pair[p] for p in ('d/a.h', 'd/lock.json')}}
        check(s.admit(old, old, moves) == 'historical', 'historical state')
        check(s.admit(pair, old, moves) == 'move', 'exact successor pair')
        refuse('mixed or unknown', s.admit, half, old, moves)
        refuse('changed inherited input', s.admit, dict(pair, **{'run.sh': ('100644', old['run.sh'][1])}), old, moves)
        refuse('changed inherited input', s.admit, pair, old, {})
        refuse('mixed or unknown', s.admit, dict(pair, **{'d/a.h': ('100755', pair['d/a.h'][1])}), old, moves)
        refuse('path set changed', s.admit, {k: v for k, v in pair.items() if k != 'run.sh'}, old, moves)
        s.materialize(repo, s.tree(repo, pin), box / 'again')
        check((box / 'again/d/a.h').read_text() == 'old header\n', 'the pin survives a later move')
        refuse('differ only by case', s.materialize, repo, {'d/a.h': old['d/a.h'], 'D/b.h': old['d/a.h']}, box / 'case')
        check(s.colliding(['x/A', 'x/a', 'x/b', 'Y/c', 'y/d']) == {'x/A', 'x/a', 'Y/c', 'y/d'}, 'only colliding names are left out')
        check(not (box / 'case').exists(), 'nothing written for a case collision')
        refuse('another tree', s.tree, repo, pin, '0' * 40)
        refuse('full object ID', s.tree, repo, 'HEAD')
        refuse('missing pinned blob', lambda: list(s.blobs(repo, ['0' * 40])))


check(s.blob_id(b'') == 'e69de29bb2d1d6434b8b29ae775ad8c2e48c5391', 'known empty blob ID')
WORK.mkdir(exist_ok=True)
for mode in ('true', 'false'):
    controls(mode)
print(f'snapshot binding: {passed[0]} controls held')
