"""Bind the F-only sources and inherited Pack B/E materials."""
from importlib.util import module_from_spec, spec_from_file_location
import os
from pathlib import Path
import stat
import sys

from sample import (BASE, HERE, LOCK_PATH, MOVE220, MOVE220_TREE, ROOT, TREE,
                    digest, git, locator_phase, move220_rows, require)
from f_bridge import SRC

SUCCESSOR = '7c438070726edaa8b1dc4315e091de32087fb425'
SUCCESSOR_TREE = '8a2bbb6787b0dd11ece6bb27adec23783dbe9736'
PAIR = {
    'include/poolrad/recovered/dos16_handlers.h': (
        ('c858d163eb21101f6e7a796477c2db68b47579fd',
         '10120a3fb20d3ea5b0ec6e326f2ff33580bc7df8a689bc98cf1466dbfd32c556'),
        ('39303a263501371a6c6d754d59f5efdd5879a520',
         '7b5d41879d4888a9929d377870bc44ded88d7d12fe517b343cce544af093afa5'),
        ('b4dad6f09c649719e86e0ead8521ef1402fcd689',
         'dabe8d5b890f116800f7732a2911e2edd3f0ee021266a6df4d1914c7c9c5025a')),
    'tests/experimental/spells_pack_e/provenance.py': (
        ('b73f73be50938642457bf5c577fa4425389fd689',
         '2ee5a155c38e81d8a96e1857f5c31990985c6bd6430f882fd351e34084584fa0'),
        ('537a4563656c53fb5bdc5e0da38e73efbdf4f9d3',
         '4fe4fbf4aa0323d320cbb8db8fde9a6e3575819db0004e124a2f3c4b705fac45'),
        ('7828ce3afdd0f9d8ed2746e2e69c57b9e2ac5135',
         '317da537690c0ee7ce43fc045b71034e485c0f347ff0483413fd63cc70bbf38f')),
}
INHERITED_SET = '110e73e4f15fa65736f7572c2e4df69bd555d2c837b64bb5ab3ffd7691b139b5'
ORIGINAL_INHERITED = '34a3ae42ba89fe85c5767019d4c111e76608dd786e7e54ca54ba38dc7ee4ad0c'
INHERITED_MODES = 'b9bee9260f48c238cbb0d1b7997b95c3ca1c8b1bc422027230560aaf903128e3'


def select_pair(observed):
    for phase in (0,1,2):
        if observed == {path: options[phase][1] for path,options in PAIR.items()}:
            return phase
    raise RuntimeError('changed or mixed F inherited dependency pair')


def tree_entries(pin, paths):
    entries = {}
    for entry in git('ls-tree','-z',pin,'--',*paths).split(b'\0'):
        if entry:
            meta, path = entry.decode().split('\t',1)
            mode, kind, blob = meta.split()
            require(kind=='blob' and path not in entries,'invalid F inherited tree entry')
            entries[path]=(mode,blob)
    return entries


def working_mode(path):
    mode = (ROOT/path).lstat().st_mode
    require(stat.S_ISREG(mode),'non-regular F inherited input: '+path)
    return '100755' if mode & 0o111 else '100644'


def index_entries(paths):
    entries = {}
    for entry in git('ls-files','--stage','-z','--',*paths).split(b'\0'):
        if entry:
            meta, path = entry.decode().split('\t',1)
            mode, blob, stage = meta.split()
            require(stage=='0' and path not in entries,'unmerged F inherited index entry')
            entries[path]=(mode,blob)
    return entries


def paired_pin():
    require(all(working_mode(path)=='100644' for path in PAIR),'F dependency pair mode drift')
    phase = select_pair({path:digest((ROOT/path).read_bytes()) for path in PAIR})
    moved, _, _ = locator_phase()
    require(moved == (phase==2), 'mixed F dependency and locator snapshots')
    pin, tree = ((BASE,TREE),(SUCCESSOR,SUCCESSOR_TREE),(MOVE220,MOVE220_TREE))[phase]
    require(git('rev-parse',pin+'^{tree}').decode().strip()==tree,'wrong F dependency tree')
    if moved:
        lock = tree_entries(pin,[LOCK_PATH])
        require(working_mode(LOCK_PATH)=='100644' and
                tree_entries('HEAD',[LOCK_PATH])==index_entries([LOCK_PATH])==lock,
                'F successor manifest mode or object drift')
    require(all(digest(git('show',BASE+':'+p))==spec[0][1] for p,spec in PAIR.items()),
            'old F pair pin drift')
    expected={path:('100644',spec[phase][0]) for path,spec in PAIR.items()}
    working={path:(working_mode(path),git('hash-object','--no-filters','--',path).decode().strip())
             for path in PAIR}
    require(tree_entries(pin,PAIR)==tree_entries('HEAD',PAIR)==index_entries(PAIR)==working==expected,
            'F dependency pair working, tracked or snapshot mode/object drift')
    return dict(pin=pin,tree=tree,base=BASE,pair={p:spec[phase][1] for p,spec in PAIR.items()})


_loaded_pin = paired_pin()  # Reject an unadmitted E module before loading it.
_spec = spec_from_file_location('pack_e_provenance',HERE.parent/'spells_pack_e/provenance.py')
e = module_from_spec(_spec)
sys.modules[_spec.name] = e
_spec.loader.exec_module(e)
MODES, MEDIA = e.MODES, e.MEDIA
filehash, canonical, runtime, check_runtime = e.filehash, e.canonical, e.runtime, e.check_runtime

def bindings(rows):
    pin = paired_pin()
    require(pin==_loaded_pin,'F provenance dependency changed after import')
    jobs = {}
    for mode, flags in MODES.items():
        common = ['cc','-std=c11','-Wall','-Wextra','-Wpedantic','-Werror','-O2',*flags,'-fPIC']
        jobs['typed-'+mode] = common+sorted(str(p.relative_to(ROOT)) for p in SRC.glob('*.c'))
        jobs['retained-'+mode] = common+['-DDOS16_SHIFT_AF=0','-Iinclude','-Isrc/recovered',
                                         *(r['source'] for r in rows)]
    files=e.dependencies(jobs)
    files.update(p for d in (SRC,HERE) for p in d.iterdir() if p.is_file())
    files.update(ROOT/'tests/recovered/dos16_cases'/(r['id']+'.json') for r in rows)
    files.update((ROOT/'tests/recovered').glob('dos16*.json'))
    files.add(ROOT/'.github/workflows/spells-packs-plain.yml')
    for module in tuple(sys.modules.values()):
        path=getattr(module,'__file__',None)
        if path and path!='<stdin>' and Path(path).resolve().is_relative_to(ROOT):
            files.add(Path(path).resolve(strict=True))
    local, inherited, system = {}, [], []
    for path in sorted(files):
        if path.is_relative_to(ROOT):
            key=str(path.relative_to(ROOT))
            local[key]=filehash(path)
            if not any(path.is_relative_to(p) for p in (SRC,HERE)):
                inherited.append(key)
        else:
            system.append([path.name,filehash(path)])
    prior_path, prior_fixture, prior_source = {}, {}, {}
    if pin['pin']==MOVE220:
        for old,new in move220_rows():
            require(old['path']!=new['path'] and
                    dict(old,path=new['path'],symbol=new['symbol'],sha256=new['sha256'],
                         fixture_sha256=new['fixture_sha256'])==new,
                    'F locator tuple changes nonlocator material')
            require(local.get(new['path'])==new['sha256'] and
                    local.get(new['fixture'])==new['fixture_sha256'],
                    'F successor source or fixture drift')
            prior_path[new['path']]=old['path']
            prior_source[new['path']]=old['sha256']
            prior_fixture[new['fixture']]=old['fixture_sha256']
        require(len(prior_path)==len(prior_fixture)==28,'F incomplete successor locators')
    normalized = sorted(prior_path.get(p,p) for p in inherited)
    require(canonical(normalized)==INHERITED_SET,'F inherited dependency list drift')
    require(all(local[p]==sha for p,sha in pin['pair'].items()),'F inherited pair drift after dependency capture')
    original={prior_path.get(p,p):PAIR[p][0][1] if p in PAIR else prior_fixture.get(p,prior_source.get(p,local[p]))
              for p in inherited}
    require(canonical(original)==ORIGINAL_INHERITED,'F inherited content outside exact pair drifted')
    expected=tree_entries(pin['pin'],inherited)
    require(tree_entries('HEAD',inherited)==index_entries(inherited)==expected,
            'F inherited tracked object or mode drift')
    modes={p:working_mode(p) for p in inherited}
    original_modes = {prior_path.get(p,p): mode for p,mode in modes.items()}
    require(canonical(original_modes)==INHERITED_MODES and all(modes[p]==expected[p][0] for p in inherited),
            'F inherited working mode drift')
    require(not git('-c','core.filemode=true','diff','--no-ext-diff',pin['pin'],'--',*inherited),
            'F inherited inputs differ from the admitted tree')
    media={name:filehash(Path(os.environ['POOLRAD_DOS_DIR'])/name) for name in MEDIA}
    require(media==MEDIA,'unrecognized existing original inputs')
    return dict(files=local,inherited=inherited,inheritance=pin,system_headers=sorted(system),
                commands=jobs,media=media,tools=e.toolchain())
