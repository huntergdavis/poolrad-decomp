"""Bind files to Git objects by their real blob IDs, never by checkout state.

A blob ID is SHA-1 over "blob <size>\\0" plus the content. Modes, types and
bytes are measured here rather than read from `git diff`, so core.filemode,
index flags and restored worktrees cannot hide a change.
"""
from __future__ import annotations

from hashlib import sha1
import os
from pathlib import Path
import re
import stat
import subprocess

MODES = {'100644': 0o644, '100755': 0o755}
OID = re.compile(r'[0-9a-f]{40}')


class Unbound(RuntimeError):
    pass


def require(ok, message):
    if not ok:
        raise Unbound(message)


def blob_id(data):
    return sha1(b'blob %d\0' % len(data) + data).hexdigest()


def paired(*groups):
    """zip() that refuses unequal lengths; zip(strict=True) needs Python 3.10."""
    groups = [tuple(g) for g in groups]
    require(len({len(g) for g in groups}) <= 1, 'unequal lengths')
    return zip(*groups)


def git(repo, *args, stdin=None):
    env = {k: v for k, v in os.environ.items() if not k.startswith('GIT_')}
    env['LC_ALL'] = 'C'
    run = subprocess.run(['git', '--no-optional-locks', '--no-replace-objects', '--literal-pathspecs',
                          '-C', str(repo), *args], input=stdin, capture_output=True, env=env)
    require(run.returncode == 0, 'git ' + args[0] + ' failed')
    return run.stdout


def clean_path(path):
    parts = path.split('/')
    require(path and not path.startswith('/') and not {'', '.', '..', '.git'} & set(parts), 'unsafe tracked path')
    return path


def tree(repo, commit, expected_tree=None):
    """{path: (mode, blob ID)} of one exact commit."""
    require(OID.fullmatch(commit) is not None, 'commit pin must be a full object ID')
    require(git(repo, 'rev-parse', '--show-object-format').strip() == b'sha1', 'unsupported object format')
    require(git(repo, 'cat-file', '-t', commit).strip() == b'commit', 'pin is not a commit')
    actual = git(repo, 'rev-parse', '--verify', commit + '^{tree}').decode().strip()
    require(expected_tree is None or actual == expected_tree, 'pinned commit has another tree')
    out = {}
    for item in git(repo, 'ls-tree', '-r', '-z', commit).split(b'\0')[:-1]:
        head, name = item.split(b'\t', 1)
        mode, kind, oid = head.decode().split()
        path = clean_path(name.decode())
        require(kind == 'blob' and mode in MODES and path not in out, 'pinned entry is not a regular file')
        out[path] = mode, oid
    require(out, 'empty pinned tree')
    return out


def blobs(repo, oids):
    """Yield (oid, content); the content must hash to the ID that was asked for."""
    oids = list(oids)
    data = git(repo, 'cat-file', '--batch', stdin=''.join(o + '\n' for o in oids).encode())
    at = 0
    for oid in oids:
        end = data.index(b'\n', at)
        head = data[at:end].split()
        require(len(head) == 3 and head[0].decode() == oid and head[1] == b'blob', 'missing pinned blob')
        start, stop = end + 1, end + 1 + int(head[2])
        content = data[start:stop]
        require(data[stop:stop + 1] == b'\n' and blob_id(content) == oid, 'pinned blob content does not match its ID')
        at = stop + 1
        yield oid, content
    require(at == len(data), 'unexpected object data')


def measure(root, path):
    """(mode, blob ID) of the bytes on disk; refuses links and other non-regular files."""
    where = Path(root)
    for part in clean_path(path).split('/')[:-1]:
        where = where / part
        require(stat.S_ISDIR(os.lstat(where).st_mode), 'parent is not a real directory: ' + path)
    try:
        fd = os.open(Path(root) / path, os.O_RDONLY | os.O_NOFOLLOW | os.O_NONBLOCK | os.O_CLOEXEC)
    except OSError:
        raise Unbound('missing or linked file: ' + path) from None
    with os.fdopen(fd, 'rb') as f:
        st = os.fstat(fd)
        require(stat.S_ISREG(st.st_mode), 'not a regular file: ' + path)
        data = f.read()
    execute = st.st_mode & 0o111
    require(not execute or execute & 0o100, 'ambiguous executable class: ' + path)
    return ('100755' if execute else '100644'), blob_id(data)


def bind_checkout(repo, paths):
    """HEAD, the only stage-zero index entry and the file on disk must be the same (mode, blob)."""
    paths = sorted(set(map(clean_path, paths)))
    head = tree(repo, git(repo, 'rev-parse', '--verify', 'HEAD^{commit}').decode().strip())
    index = {}
    for item in git(repo, 'ls-files', '--stage', '-z').split(b'\0')[:-1]:
        meta, name = item.split(b'\t', 1)
        mode, oid, stage = meta.decode().split()
        index.setdefault(name.decode(), []).append((stage, mode, oid))
    out = {}
    for path in paths:
        require(path in head, 'not tracked at HEAD: ' + path)
        entries = index.get(path, [])
        require(len(entries) == 1 and entries[0][0] == '0', 'unmerged or absent index entry: ' + path)
        require(entries[0][1:] == head[path], 'index differs from HEAD: ' + path)
        require(measure(repo, path) == head[path], 'working file differs from HEAD: ' + path)
        out[path] = head[path]
    return out


def admit(observed, historical, successors):
    """Name the exact admitted state. Coupled paths move together or not at all.

    successors: {name: {path: (mode, blob ID)}}; each names the same coupled paths.
    """
    require(set(observed) == set(historical), 'inherited path set changed')
    coupled = set()
    for name, state in successors.items():
        require(state and (not coupled or set(state) == coupled), 'successors must cover the same coupled paths')
        require(set(state) <= set(historical), 'successor names a path that is not inherited')
        require(all(tuple(v) != tuple(historical[k]) for k, v in state.items()), 'successor repeats a historical input')
        coupled = set(state)
    changed = {p for p in observed if tuple(observed[p]) != tuple(historical[p])}
    if not changed:
        return 'historical'
    require(changed <= coupled, 'changed inherited input: ' + ', '.join(sorted(changed - coupled)[:3]))
    for name, state in successors.items():
        if all(tuple(observed[p]) == tuple(v) for p, v in state.items()):
            return name
    raise Unbound('mixed or unknown coupled inputs')


def colliding(entries):
    """Files whose path, or a parent of it, differs from another only by case. macOS cannot hold both."""
    spellings = {}
    for path in entries:
        parts = path.split('/')
        for i in range(len(parts)):
            name = '/'.join(parts[:i + 1])
            spellings.setdefault(name.casefold(), set()).add(name)
    twins = {n for names in spellings.values() if len(names) > 1 for n in names}
    return {p for p in entries if any(p == t or p.startswith(t + '/') for t in twins)}


def materialize(repo, entries, target):
    """Write the admitted objects into a new directory, then measure all of it."""
    require(not colliding(entries), 'admitted paths differ only by case')
    target = Path(target)
    target.mkdir(mode=0o700)
    contents = {}
    for path, (mode, oid) in entries.items():
        contents.setdefault(oid, []).append((path, mode))
    for oid, data in blobs(repo, contents):
        for path, mode in contents[oid]:
            file = target / path
            file.parent.mkdir(parents=True, exist_ok=True)
            with open(file, 'xb') as f:
                f.write(data)
            os.chmod(file, MODES[mode])
    verify(target, entries)


def verify(target, entries):
    """The directory holds exactly the admitted regular files, nothing more."""
    found = set()
    for folder, dirs, files in os.walk(target):
        for name in dirs:
            require(not (Path(folder) / name).is_symlink(), 'linked directory in snapshot')
        found.update(str((Path(folder) / name).relative_to(target)) for name in files)
    require(found == set(entries), 'snapshot file set changed')
    for path, want in entries.items():
        require(measure(target, path) == tuple(want), 'snapshot file changed: ' + path)
