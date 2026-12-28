#!/usr/bin/env python3
"""Run `replay` or `wrong` from measured source only.

    python3 run.py replay|wrong PACK OUTPUT [options]

Python may execute a cached or shadowing module whose source file looks right.
So this file, which Python always compiles from source, restarts isolated,
reads each bridge module once, requires those bytes to be the blob at HEAD, and
compiles exactly those bytes. No bytecode cache is consulted for any import.
"""
import sys

if __name__ == '__main__' and not (sys.flags.isolated and sys.flags.dont_write_bytecode):
    import os
    os.execv(sys.executable, [sys.executable, '-I', '-B', os.path.abspath(__file__), *sys.argv[1:]])

import hashlib
import importlib.abc
import importlib.util
import os
import secrets
import subprocess

HERE = os.path.dirname(os.path.realpath(__file__))
MODULES = ('snapshot', 'rows', 'wire', 'replay', 'wrong')


def measured():
    """{module: (path, blob ID, source)}; every one must be a regular 100644 blob at HEAD."""
    env = {k: v for k, v in os.environ.items() if not k.startswith('GIT_')}
    listing = subprocess.run(['git', '--no-replace-objects', '-C', HERE, 'ls-tree', '-z', 'HEAD', './'],
                             env=env, check=True, capture_output=True).stdout
    head = {}
    for item in listing.split(b'\0')[:-1]:
        meta, name = item.split(b'\t', 1)
        head[os.path.basename(name.decode())] = meta.decode().split()
    out = {}
    for name in MODULES + ('run',):
        path = os.path.join(HERE, name + '.py')
        with open(os.open(path, os.O_RDONLY | os.O_NOFOLLOW), 'rb') as f:
            source = f.read()
        oid = hashlib.sha1(b'blob %d\0' % len(source) + source).hexdigest()
        if head.get(name + '.py') != ['100644', 'blob', oid]:
            raise SystemExit('bridge source is not the committed one: ' + name + '.py')
        out[name] = path, oid, source
    return out


class Measured(importlib.abc.MetaPathFinder, importlib.abc.Loader):
    """First on the import path: the bridge names can come from nowhere else."""
    def __init__(self, sources):
        self.sources = sources

    def find_spec(self, name, path=None, target=None):
        if name in self.sources:
            return importlib.util.spec_from_file_location(name, self.sources[name][0], loader=self)
        return None

    def create_module(self, spec):
        return None

    def exec_module(self, module):
        path, _, source = self.sources[module.__name__]
        exec(compile(source, path, 'exec', dont_inherit=True), module.__dict__)


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('replay', 'wrong'):
        raise SystemExit(__doc__)
    sys.pycache_prefix = os.path.join(HERE, '.no-cache-' + secrets.token_hex(16))      # never created
    sources = measured()
    if set(sources) & set(sys.modules):
        raise SystemExit('a bridge module is already loaded')
    sys.meta_path.insert(0, Measured(sources))
    import replay
    replay.EXECUTED = {name: oid for name, (_, oid, _) in sources.items()}
    command = importlib.import_module(sys.argv.pop(1))
    return command.main()


if __name__ == '__main__':
    raise SystemExit(main())
