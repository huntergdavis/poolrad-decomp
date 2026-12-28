"""Content bindings for the private replay. No environment or guest data is serialized."""
from hashlib import sha256
import json
from pathlib import Path
import os
import shlex
import shutil
import subprocess
import sys

from sample import ROOT, HERE, BASE, require, git, digest

SRC = ROOT / 'src/experimental/spells_pack_e'
MODES = {'O2': [], 'O2-NDEBUG': ['-DNDEBUG']}
MEDIA = {'START.EXE':'d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd',
         'GAME.OVR':'872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'}


def filehash(path):
    h = sha256()
    with Path(path).open('rb') as f:
        for part in iter(lambda:f.read(1048576), b''):
            h.update(part)
    return h.hexdigest()


def canonical(obj):
    return digest(json.dumps(obj, sort_keys=True, separators=(',',':')).encode())


def commands(rows):
    jobs = {}
    for mode, flags in MODES.items():
        base = ['cc','-std=c11','-Wall','-Wextra','-Wpedantic','-Werror','-O2',*flags,'-fPIC']
        jobs['typed-'+mode] = base + sorted(str(p.relative_to(ROOT)) for p in SRC.glob('*.c'))
        jobs['retained-'+mode] = base + ['-DDOS16_SHIFT_AF=0','-Iinclude','-Isrc/recovered',
                                        *(r['source'] for r in rows)]
    return jobs


def toolchain():
    cc = Path(shutil.which('cc')).resolve()
    tools = {'cc':cc, 'python':Path(sys.executable).resolve()}
    for name in ('cc1','as','collect2','ld'):
        path = subprocess.check_output([cc,'-print-prog-name='+name], text=True).strip()
        tools[name] = Path(shutil.which(path) or path).resolve(strict=True)
    for name in ('libgcc.a','libgcc_s.so','crtbeginS.o','crtendS.o','crti.o','crtn.o'):
        path = subprocess.check_output([cc,'-print-file-name='+name], text=True).strip()
        tools[name] = Path(path).resolve(strict=True)
    return {name:filehash(path) for name,path in tools.items()}


def dependencies(jobs):
    paths = set()
    for cmd in jobs.values():
        raw = subprocess.check_output([*cmd,'-M','-MT','binding'],cwd=ROOT,text=True)
        for line in raw.replace('\\\n',' ').splitlines():
            require(line.startswith('binding:'), 'unexpected compiler dependency output')
            for path in shlex.split(line.split(':',1)[1]):
                paths.add((ROOT/path).resolve(strict=True))
    return paths


def runtime():
    import capstone
    import unicorn
    # Bind actual mapped native libraries, not just package version strings.
    objects = set()
    for line in Path('/proc/self/maps').read_text().splitlines():
        fields = line.split(None,5)
        if len(fields)!=6 or 'x' not in fields[1] or not fields[5].startswith('/'):
            continue
        path = Path(fields[5])
        if '.so' in path.name and path.is_file():
            objects.add((path.name,filehash(path)))
    require(all(any(k in name for name,_ in objects) for k in ('capstone','unicorn')),
            'missing loaded emulator library')
    python = {}
    for name, module in tuple(sys.modules.items()):
        path = getattr(module,'__file__',None)
        if path and Path(path).is_file() and not Path(path).resolve().is_relative_to(ROOT):
            python[name] = filehash(path)
    return dict(capstone=capstone.__version__, unicorn=unicorn.__version__,
                python=sys.version, mapped=sorted([list(pair) for pair in objects]), modules=python)


def bindings(rows):
    jobs = commands(rows)
    files = dependencies(jobs)
    for folder in (SRC,HERE):
        files.update(p for p in folder.rglob('*') if p.is_file() and '__pycache__' not in p.parts)
    files.add(ROOT/'.github/workflows/spells-packs-plain.yml')
    files.update(ROOT/'tests/recovered/dos16_cases'/(row['id']+'.json') for row in rows)
    files.update((ROOT/'tests/recovered').glob('dos16*.json'))
    files.update(ROOT/p for p in ('src/experimental/spells_pack_b/spells.h',
                'tests/experimental/spells_pilot1/locks.json','tests/experimental/spells_pilot2/sample_lock.json',
                'docs/re/move_proofs/spells-batch1-production.json','docs/re/move_proofs/spells-batch2-production.json'))
    for mod in tuple(sys.modules.values()):
        path = getattr(mod,'__file__',None)
        if path and path != '<stdin>' and Path(path).resolve().is_relative_to(ROOT):
            files.add(Path(path).resolve(strict=True))
    local, system = {}, []
    inherited = []
    for path in sorted(files):
        if path.is_relative_to(ROOT):
            key = str(path.relative_to(ROOT))
            local[key] = filehash(path)
            if not any(path.is_relative_to(folder) for folder in (SRC,HERE)):
                inherited.append(key)
        else:
            system.append([path.name,filehash(path)])
    for file in ('bridge.py','replay.py','fields.py'):
        require('tests/experimental/spells_pack_b/'+file in inherited, 'missing inherited bridge')
    # Reviewed MOVE 215 successor: accept the original pair or the exact
    # successor pair, never one member of each. Every other inherited input
    # retains the original exact-base diff check.
    successor = {
        'include/poolrad/recovered/dos16_handlers.h': (
            '10120a3fb20d3ea5b0ec6e326f2ff33580bc7df8a689bc98cf1466dbfd32c556',
            '7b5d41879d4888a9929d377870bc44ded88d7d12fe517b343cce544af093afa5'),
        'tests/experimental/spells_pilot1/locks.json': (
            '38dcf0014b1448419ac53429030c88e1f240dbe26ea010c085fc4c3d6ea1f1f0',
            '6cc03acd6f2b63d995f35e3986bddf6d626b3540d393f9a3849d0c559bce3402'),
    }
    require(successor.keys() <= set(inherited), 'missing inherited MOVE pin')
    observed = []
    for key, (original, moved) in successor.items():
        path = ROOT/key
        require(path.is_file() and not path.is_symlink() and not path.stat().st_mode & 0o111,
                'inherited MOVE pin mode drift')
        require(git('ls-tree', BASE, '--', key).startswith(b'100644 blob ') and
                git('ls-files', '--stage', '--', key).startswith(b'100644 '),
                'inherited MOVE pin tracked mode drift')
        require(digest(git('show', f'{BASE}:{key}')) == original, 'inherited original pin drift')
        observed.append(local[key])
    move220 = ('dabe8d5b890f116800f7732a2911e2edd3f0ee021266a6df4d1914c7c9c5025a',
               'cd1c9cf0502b487ac7975da756b8e7cb23f6f6acf60494e00b8ba59d978950ab')
    require(tuple(observed) in (*zip(*successor.values()), move220),
            'changed or mixed inherited MOVE pins')
    if tuple(observed)==move220:
        for key in successor:
            oid = git('hash-object','--no-filters','--',key).strip()
            suffix = b'\t' + key.encode() + b'\0'
            require(git('ls-tree','-z','HEAD','--',key)==b'100644 blob '+oid+suffix and
                    git('ls-files','--stage','-z','--',key)==b'100644 '+oid+b' 0'+suffix,
                    'canonical inherited MOVE tracked blob or mode drift')
    other = [key for key in inherited if key not in successor]
    require(not git('diff','--no-ext-diff',BASE,'--',*other), 'changed inherited input')
    media = {name:filehash(Path(os.environ['POOLRAD_DOS_DIR'])/name) for name in MEDIA}
    require(media==MEDIA, 'unrecognized original input')
    return dict(files=local, system_headers=sorted(system), commands=jobs, media=media,
                tools=toolchain(), inherited=sorted(inherited))


def check_runtime(before,after):
    for k in ('capstone','unicorn','python'):
        require(before[k]==after[k], 'runtime version drift')
    require(before['modules'].items() <= after['modules'].items(), 'runtime module drift')
    require(all(obj in after['mapped'] for obj in before['mapped']), 'native runtime drift')
