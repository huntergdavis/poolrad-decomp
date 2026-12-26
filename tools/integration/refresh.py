#!/usr/bin/env python3
"""Recompute the integration numbers after a merge to main, without a model: rebuild what changed, run every complete call tree
through the dispatcher, rewrite docs/integration/TREES.md and graph.json (and CONVERT.md), and print the one-line number.

    refresh.py                       in this checkout: regenerate, build, run, write, print
    refresh.py --pull                first fast-forward this checkout to origin/main (refuses a dirty tree or a diverged branch)
    refresh.py --watch 600 --pull    every 600 s: fetch, and when origin/main moved, do all of the above
    refresh.py --history FILE        also append one tab-separated line per commit to FILE (date, commit, numbers)

Run it in a checkout that follows main (the tools are part of the branch until it merges). It never commits or pushes: it leaves
the regenerated files in the working tree and says so. It uses one build folder, so after the first run only what changed is rebuilt
(the first build of the 371 sources takes about 18 minutes with -j1 on a busy machine). One build job at a time and `nice` by default;
a lock file keeps two refreshes apart. Exit 0 when done (or nothing to do), 1 when a step failed, 2 on a usage error.
No game data is read or written."""
import argparse
import json
import os
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / 'tools/integration'


def sh(cmd, check=True, **kw):
    p = subprocess.run(cmd, cwd=ROOT, text=True, capture_output=True, **kw)
    if check and p.returncode:
        raise RuntimeError(f"{' '.join(map(str, cmd))} failed ({p.returncode}):\n{(p.stdout + p.stderr)[-1500:]}")
    return p


def git_head():
    return sh(['git', 'rev-parse', '--short=9', 'HEAD']).stdout.strip()


def pull():
    if sh(['git', 'status', '--porcelain', '--untracked-files=no']).stdout.strip():
        raise RuntimeError('the working tree has changes; refusing to pull (commit or discard them first)')
    sh(['git', 'fetch', '-q', 'origin', 'main'])
    p = sh(['git', 'merge', '--ff-only', 'origin/main'], check=False)
    if p.returncode:
        raise RuntimeError('this branch cannot fast-forward to origin/main: ' + (p.stdout + p.stderr).strip()[-300:])


def refresh(a):
    nice = [] if a.no_nice else ['nice', '-n', '15']
    t0 = time.time()
    steps = []
    stale = sh([sys.executable, str(TOOLS / 'gen_entry_table.py'), '--check'], check=False)
    if stale.returncode:
        sh([sys.executable, str(TOOLS / 'gen_entry_table.py')])
        steps.append('entry table regenerated (commit src/integration/*generated*, runtime_entries.c, cmake/integration_entries.cmake)')
    stubs = sh([sys.executable, str(TOOLS / 'gen_overlay_stubs.py'), '--check'], check=False)
    if stubs.returncode:
        sh([sys.executable, str(TOOLS / 'gen_overlay_stubs.py')])
        steps.append('overlay stub table regenerated')
    build = Path(a.build_dir)
    build.mkdir(parents=True, exist_ok=True)
    sh(nice + ['cmake', '-S', str(ROOT), '-B', str(build)] + ([] if (build / 'CMakeCache.txt').exists() else ['-DCMAKE_BUILD_TYPE=Release']))
    sh(nice + ['cmake', '--build', str(build), '--target', 'poolrad_integration_run_trees', '-j', str(a.jobs)])
    binary = build / 'poolrad_integration_run_trees'
    sh(nice + [sys.executable, str(TOOLS / 'trees.py'), '--binary', str(binary), '--write'])
    sh(nice + [sys.executable, str(TOOLS / 'graph.py'), '--write'])
    sh(nice + [sys.executable, str(TOOLS / 'convert_list.py'), '--write'])
    trees = json.loads((ROOT / 'docs/integration/trees_results.json').read_text())
    graph = json.loads((ROOT / 'docs/integration/graph.json').read_text())['summary']
    strict = [r for r in trees['roots'] if not r['runtime_leaks']]
    ran = sum(r['ran'] for r in strict)
    full = sum(r['all_callees_exercised'] for r in strict)
    line = (f"{ran} of {len(strict)} complete trees run end to end; {full} exercised their whole tree; "
            f"largest connected group {graph['largest_connected_group_with_runtime']} "
            f"(credited only {graph['largest_connected_group_credited_only']}); "
            f"{graph['with_shared_machine_form']} of {graph['credited']} credited routines have a shared-machine form")
    out = {'commit': git_head(), 'complete_trees': len(strict), 'run_end_to_end': ran, 'whole_tree_exercised': full,
           'group_with_runtime': graph['largest_connected_group_with_runtime'],
           'group_credited_only': graph['largest_connected_group_credited_only'],
           'with_form': graph['with_shared_machine_form'], 'credited': graph['credited'], 'seconds': round(time.time() - t0)}
    if a.history:
        with open(a.history, 'a') as f:
            f.write('\t'.join(str(x) for x in (time.strftime('%Y-%m-%d %H:%M:%S'), out['commit'], len(strict), ran, full,
                                               out['group_with_runtime'], out['group_credited_only'], out['with_form'])) + '\n')
    print(f"[{out['commit']}] {line}")
    print(json.dumps(out))
    for s in steps:
        print('NOTE:', s)
    if sh(['git', 'status', '--porcelain', 'docs/integration']).stdout.strip():
        print('NOTE: docs/integration changed in the working tree; nothing was committed')
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--pull', action='store_true')
    ap.add_argument('--watch', type=int, default=0, metavar='SECONDS')
    ap.add_argument('--history')
    ap.add_argument('--build-dir', default=str(Path(tempfile.gettempdir()) / 'poolrad-integration-build'))
    ap.add_argument('--jobs', type=int, default=1)
    ap.add_argument('--no-nice', action='store_true')
    a = ap.parse_args()
    if a.watch and not a.pull:
        ap.error('--watch needs --pull (the numbers are for the checkout, so the checkout must follow origin/main)')
    lock = Path(tempfile.gettempdir()) / 'poolrad-integration-refresh.lock'
    try:
        fd = os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
    except FileExistsError:
        age = time.time() - lock.stat().st_mtime
        if age < 4 * 3600:
            print(f'another refresh holds {lock} ({int(age)} s old); remove it if that run died', file=sys.stderr)
            return 1
        lock.unlink()
        fd = os.open(lock, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
    os.close(fd)
    try:
        last = None
        while True:
            try:
                if a.pull:
                    pull()
                head = git_head()
                if head != last:
                    refresh(a)
                    last = head
                elif not a.watch:
                    print('nothing to do')
            except RuntimeError as e:
                print('FAILED:', e, file=sys.stderr)
                if not a.watch:
                    return 1
            if not a.watch:
                return 0
            time.sleep(a.watch)
    finally:
        lock.unlink(missing_ok=True)


if __name__ == '__main__':
    sys.exit(main())
