"""Check the selected linked door route, not a source-built model.

Usage: PYTHONPATH=tools/overlay python3 -B tests/game/map/door_liveness.py
       {controls,compare} OFF-exe ON-exe evidence-directory
Run 'controls' first. No RAM or original bytes are saved.
"""
import csv
from hashlib import sha256
from pathlib import Path
import random
import struct
import subprocess
import sys
from typing import NamedTuple

import boundary_liveness as live

ROOT = Path(__file__).resolve().parents[3]
WORDS = 'ax bx cx dx si di bp sp cs ip ds es ss flags'.split()
TABLE = ROOT/'docs/re/MAP_BOUNDARY_LIVENESS.csv'
SIZE = 1 << 20
HEADER = struct.Struct('<I14H')
PROMPT = ('0AF8:0B0B', 'U0068:09B7')


def check(ok, msg):
    if not ok:
        raise ValueError(msg)


def sha(data):
    return sha256(data).hexdigest()


class Frame(NamedTuple):
    tag: int
    regs: dict
    ram: memoryview

    def edge(self):
        s = self.regs['ss'] * 16 + self.regs['sp']
        ip, cs = struct.unpack_from('<HH', self.ram, s)
        unit = {0x3800:'U001C', 0x4000:'U0068'}[cs]
        return f'{self.tag >> 16:04X}:{self.tag & 65535:04X}', f'{unit}:{ip:04X}'

    def differences(self, other):
        check(self.tag == other.tag, ('different events', self.tag, other.tag))
        return {k: a ^ other.regs[k] for k, a in self.regs.items() if a != other.regs[k]}


def load_table():
    with TABLE.open() as f:
        rows = list(csv.DictReader(f))
    table = {}
    for r in rows:
        if r['kind'] != 'out':
            continue
        key = (r['binding'].zfill(9) if ':' in r['binding'] else '0000:'+r['binding'],
               r['continuation'])
        check(key not in table, key)
        bits = {k: sum(live.BITS[n] for n in r[k].split('.') if n != '-')
                for k in ('dead_in','dead_out','dead_both')}
        check(bits['dead_both'] == bits['dead_in'] & bits['dead_out'], key)
        table[key] = {k:live.masks(v) for k,v in bits.items()}
    return table


def capture(exe, dest, name, poison=None):
    args = [str(exe), '--edges']
    if poison:
        event, change = poison
        args += [str(event), *(f'{change[k]:x}' for k in 'ax bx cx dx si di es flags'.split())]
    with (dest/(name+'.log')).open('xb') as f:
        p = subprocess.run(args, stdout=subprocess.PIPE, stderr=f)
    check(p.returncode == 0, (name, 'linked assertion', p.returncode))
    stream = memoryview(p.stdout)
    stride = HEADER.size+SIZE
    check(len(stream) % stride == 0, 'short stream')
    frames = []
    with (dest/(name+'.hashes')).open('x') as out:
        for start in range(0, len(stream), stride):
            tag, *words = HEADER.unpack_from(stream, start)
            ram = stream[start+HEADER.size:start+stride]
            item = Frame(tag, dict(zip(WORDS, words)), ram)
            frames.append(item)
            print(len(frames), f'{tag:08X}', sha(stream[start+4:start+HEADER.size]), sha(ram), file=out)
    check([f.tag for f in frames if f.tag>>16 == 65535] ==
          [0xffffff00,0xfffffe00,0xffffff01,0xfffffe01], 'missing route')
    return frames


def record(frames, key):
    return [n for n,f in enumerate(frames) if f.tag>>16 < 0xfffd and f.edge() == key]


def log_delta(label, a, b, dead, *, required=True):
    """Raw values are always reported. Only exact eligible bits may differ."""
    delta = a.differences(b)
    fail = False
    for k,d in delta.items():
        protected = d & ~dead.get(k,0)
        fail |= bool(protected)
        print(label, k, f'{a.regs[k]:04X}->{b.regs[k]:04X}',
              f'xor={d:04X}', f'protected={protected:04X}',
              'live/unknown' if protected else 'dead by table')
    if a.ram != b.ram:
        # This first gate grants no unproved frame-death interval.
        diff = [i for i,(x,y) in enumerate(zip(a.ram,b.ram)) if x != y]
        print(label, 'RAM', len(diff), [(f'{i:05X}',a.ram[i],b.ram[i]) for i in diff[:12]])
        fail = True
    if required:
        check(not fail, ('STOP',label))
    return fail


def original(frame, image, poison):
    """Execute the real first service under Unicorn, including its RETF.
    Install the verified leaf only in a private copy of the synthetic input.
    """
    import unicorn as u
    import unicorn.x86_const as x
    cpu = u.Uc(u.UC_ARCH_X86, u.UC_MODE_16)
    cpu.mem_map(0,SIZE)
    cpu.mem_write(0,bytes(frame.ram))
    system = 0x0af8
    start = system*16 + 0xb0b
    code = image[start:start+26]
    check(sha(code) == '4681f1935f55d71f05afab0b13fff0505aa17e9a04fb372ff559ef28ed88058f',
          'SYSTEM listing mismatch')
    cpu.mem_write(start,code)
    ids = {k:getattr(x,'UC_X86_REG_'+('EFLAGS' if k=='flags' else k.upper())) for k in WORDS}
    for k,reg in ids.items():
        cpu.reg_write(reg, frame.regs[k] ^ poison.get(k,0))
    # No synthetic relocation words in the route: select the original body.
    cpu.reg_write(ids['cs'],system)
    check(cpu.reg_read(ids['ip']) == 0xb0b, 'unexpected service')
    cpu.emu_start(start,0x409b7,count=1024)
    result = {k:cpu.reg_read(reg) for k,reg in ids.items()}
    check((result['cs'],result['ip'],result['sp']) ==
          (0x4000,0x09b7,frame.regs['sp']+8), 'original did not return')
    return Frame(0,result,memoryview(cpu.mem_read(0,SIZE)))


def controls(off, on, directory, table):
    ref = capture(off,directory,'OFF')
    base = capture(on,directory,'ON')
    rows = record(base,PROMPT)
    check(len(rows)==2 and rows==record(ref,PROMPT), 'prompt count')
    n = rows[0]
    policy = table[PROMPT]
    allowed = policy['dead_both']
    check(base[n+1].tag == 0xfffd0005, 'unexpected event order')
    check(allowed['ax']==255 and allowed['es']==65535 and allowed['flags'] & 0x50 == 0x50,
          ('prompt proof failed',allowed))
    print('table',sha(TABLE.read_bytes()), 'prompt',policy)
    for j in rows:
        log_delta('prompt entry',ref[j],base[j],allowed)
        log_delta('prompt return',ref[j+1],base[j+1],policy['dead_out'])
    rng = random.Random(0x9b7)
    changes = {k:(rng.randrange(65536) & m) or m for k,m in allowed.items()}
    print('poison masks',changes)
    poisoned = capture(on,directory,'ON-poison',(5,changes))
    check((directory/'ON.log').read_bytes() == (directory/'ON-poison.log').read_bytes(),
          'poison changed final assertions')
    check([f.tag for f in base]==[f.tag for f in poisoned], 'poison changed service order')
    for j in rows:
        check(base[j].differences(poisoned[j]) == changes, 'not poisoned')
        log_delta('ON entry',base[j],poisoned[j],allowed)
        log_delta('ON return',base[j+1],poisoned[j+1],policy['dead_out'])
        check(base[j+2].ram == poisoned[j+2].ram, 'changed next argument')
    # A dead input can be live after the service. The provider must replace
    # ES from the out-flag argument, not transmit the poisoned input.
    key = ('03C5:002A','U0068:09D5')
    check(table[key]['dead_in']['es']==65535 and table[key]['dead_out']['es']==0,
          'service entry and return policies conflated')
    key_change = dict.fromkeys(allowed,0)
    key_change['es'] = rng.randrange(1,65536)
    experiment = capture(on,directory,'ON-key-poison',(6,key_change))
    for j in rows:
        k = j+2
        check(base[k].edge()==key and experiment[k].edge()==key, 'input order')
        check(base[k].differences(experiment[k])=={'es':key_change['es']}, 'key poison')
        log_delta('key poison entry',base[k],experiment[k],table[key]['dead_in'])
        s = base[k].regs['ss']*16 + base[k].regs['sp']
        expected_es, = struct.unpack_from('<H',base[k].ram,s+6)
        for frames in (ref,base,experiment):
            check(frames[k+1].regs['es']==expected_es, 'wrong output pointer segment')
        log_delta('key poison return',base[k+1],experiment[k+1],{})
        print('key ES restored from pointer',f'{expected_es:04X}')
    del experiment
    # Negative control: corrupt the table to permit AH, then perturb just AH.
    wrong = dict(allowed,ax=allowed['ax'] | 0xff00)
    mutant = {k:(m ^ allowed[k]) & 0x5a00 for k,m in wrong.items()}
    broken = capture(on,directory,'bad-AH',(5,mutant))
    for j in rows:
        next_arg = base[j+2]
        check(next_arg.edge()==('03C5:002A','U0068:09D5'), 'missing input')
        s = base[j+1].regs['ss']*16 + base[j+1].regs['sp']
        check(next_arg.ram[s-5] ^ broken[j+2].ram[s-5] == 0x5a,
              'corrupt table not caught at first PUSH AX')
        check(log_delta('wrong table',next_arg,broken[j+2],table[next_arg.edge()]['dead_in'],
                        required=False), 'bad table accepted')
    image = live.Listings().im
    for j in rows:
        expected = original(base[j],image,{})
        for trial in range(8):
            delta = {k:rng.randrange(65536)&v for k,v in allowed.items()}
            actual = original(base[j],image,delta)
            log_delta('original '+str(trial),expected,actual,policy['dead_out'])
    print('prompt controls OK: two linked routes, wrong AH detected twice, 16 original poison trials')


def compare(off,on,directory,table):
    left = capture(off,directory,'OFF')
    right = capture(on,directory,'ON')
    check(len(left)==len(right), 'length mismatch')
    edge, count = None, 0
    for i,(a,b) in enumerate(zip(left,right),1):
        high = a.tag>>16
        if high == 65535:
            count += 1
            edge, mask = None, {}
            name = 'start/stop'
        elif high == 65533:
            check(edge is not None, 'unpaired return')
            mask = table.get(edge,{}).get('dead_out',{})
            name = 'return '+str(edge)
            edge = None
        else:
            count += 1
            edge = a.edge()
            check(edge == b.edge(), ('target or return site',edge,b.edge()))
            mask = table.get(edge,{}).get('dead_in',{})
            name = 'call '+str(edge)
        print('edge',i,'record',count,name,flush=True)
        log_delta(name,a,b,mask)
    print('full linked comparison complete')


if __name__ == '__main__':
    action, off, on, dest = sys.argv[1:]
    {'controls':controls,'compare':compare}[action](Path(off),Path(on),Path(dest),load_table())
