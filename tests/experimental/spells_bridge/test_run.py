#!/usr/bin/env python3
"""What executes and what is bound, tested on a throwaway clone of HEAD. No media, compiler or case."""
import importlib.util
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
FOLDER = HERE.relative_to(ROOT)
passed = 0


def git(repo, *args):
    return subprocess.run(['git', '-C', str(repo), *args], check=True, capture_output=True, text=True).stdout.strip()


def check(ok, name):
    global passed
    if not ok:
        raise SystemExit('failed: ' + name)
    passed += 1


with tempfile.TemporaryDirectory(dir=ROOT / 'resources') as box:
    clone = Path(box) / 'clone'
    git(ROOT, 'clone', '-q', '--shared', '--no-checkout', str(ROOT), str(clone))
    git(clone, 'checkout', '-q', '--detach', git(ROOT, 'rev-parse', 'HEAD'))
    git(clone, 'config', 'user.name', 'control')
    git(clone, 'config', 'user.email', 'control@example.invalid')
    git(clone, 'config', 'commit.gpgsign', 'false')
    bridge, turn = clone / FOLDER, [0]
    table = bridge / 'packs/spells_c.json'

    def bind(*, env=None):
        """(exit status, output) of an isolated bind-only run."""
        turn[0] += 1
        out = clone / 'resources' / str(turn[0])
        out.parent.mkdir(exist_ok=True)
        run = subprocess.run([sys.executable, str(bridge / 'run.py'), 'replay', 'spells_c', str(out), '--bind-only'],
                             capture_output=True, text=True, env=dict(os.environ, **(env or {})))
        shutil.rmtree(out, ignore_errors=True)
        return run.returncode, run.stdout + run.stderr

    def refused(expected, env=None):
        code, text = bind(env=env)
        check(code != 0 and expected in text, f'wanted {expected!r}, got {code}: {text[-300:]}')

    code, text = bind()
    check(code == 0 and json.loads(text)['bound'], 'the clean clone binds: ' + text[-300:])

    # A cache that Python accepts for the unchanged source, holding other code.
    source = bridge / 'wire.py'
    cache = Path(importlib.util.cache_from_source(str(source)))
    cache.parent.mkdir(exist_ok=True)
    st = source.stat()
    poison = compile("print('POISON'); from pathlib import Path", str(source), 'exec')
    import marshal
    cache.write_bytes(importlib.util.MAGIC_NUMBER + (0).to_bytes(4, 'little') + int(st.st_mtime).to_bytes(4, 'little') +
                      (st.st_size & 0xFFFFFFFF).to_bytes(4, 'little') + marshal.dumps(poison))
    plain = subprocess.run([sys.executable, '-B', '-c', 'import wire'], cwd=bridge, capture_output=True, text=True)
    check('POISON' in plain.stdout, 'the poisoned cache is one that plain Python executes')
    code, text = bind()
    check(code == 0 and 'POISON' not in text, 'a poisoned cache cannot reach a measured run')
    code, text = bind(env={'PYTHONPYCACHEPREFIX': str(Path(box) / 'elsewhere'), 'PYTHONPATH': str(cache.parent)})
    check(code == 0 and 'POISON' not in text, 'Python environment settings do not matter')
    shutil.rmtree(cache.parent)
    for name in ('replay', 'wrong'):
        run = subprocess.run([sys.executable, '-B', str(bridge / (name + '.py')), 'spells_c', 'x'], capture_output=True, text=True)
        check(run.returncode and 'use run.py' in run.stderr, name + '.py refuses direct use')
    code = f"import sys; sys.argv = ['x', 'spells_c', {str(clone / 'resources/direct')!r}]; import replay; replay.main()"
    run = subprocess.run([sys.executable, '-B', '-c', code], cwd=bridge, capture_output=True, text=True)
    check(run.returncode and 'executed bridge source is not measured' in run.stderr, 'imported modules refuse to run unmeasured')

    # Changed, shadowing or uncommitted bridge source.
    original = source.read_text()
    source.write_text(original + '\n')
    refused('bridge source is not the committed one: wire.py')
    source.write_text(original)
    (bridge / 'numbers.py').write_text('')
    refused('untracked or missing files')
    (bridge / 'numbers.py').unlink()

    # The transitive runner inputs: disk mode, disk bytes, staged content and absence.
    for path in ('tools/overlay/resident_inventory.py', 'docs/re/reviewed_resident_identities.csv',
                 json.loads(table.read_text())['present'][0]):
        file = clone / path
        os.chmod(file, 0o755)
        refused('working file differs from HEAD: ' + path)
        os.chmod(file, 0o644)
        data = file.read_bytes()
        file.write_bytes(data + b'\n')
        refused('working file differs from HEAD: ' + path)
        git(clone, 'add', path)
        file.write_bytes(data)
        refused('index differs from HEAD: ' + path)
        git(clone, 'reset', '-q')
        file.unlink()
        refused('missing or linked file: ' + path)
        file.write_bytes(data)
    check(bind()[0] == 0, 'the restored clone binds again')

    # A table that leaves a dependency out, committed so that only the closure can object.
    text = table.read_text()
    for path, key, expected in (
            ('tools/overlay/resident_inventory.py', 'inherited', 'runner module is not declared: tools/overlay/resident_inventory.py'),
            ('docs/re/reviewed_resident_identities.csv', 'inherited', 'pinned dependency missing'),
            (json.loads(text)['present'][0], 'present', 'evidence document is absent')):
        data = json.loads(text)
        data[key].remove(path)
        table.write_text(json.dumps(data))
        git(clone, 'commit', '-qam', 'control')
        refused(expected)
        table.write_text(text)
        git(clone, 'commit', '-qam', 'restore')

    # Existence-only documents may gain text later; bound inputs may not.
    for path, fine in ((json.loads(text)['present'][0], True), ('docs/re/reviewed_resident_identities.csv', False)):
        with open(clone / path, 'a') as f:
            f.write('\n')
        git(clone, 'commit', '-qam', 'later text')
        code, said = bind()
        check((code == 0) == fine and (fine or 'changed inherited input' in said), 'later change to ' + path)
print(f'measured execution and closure: {passed} controls held')
