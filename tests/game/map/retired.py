"""Check measured stack ownership. No address-based exemptions.

The trace is from the linked test executable. At each edge prove only
retired area storage. A current SP, lifetime or pointer that cannot be
validated is not permission to ignore any RAM.
"""
from dataclasses import dataclass
import csv
import numpy as np

from door_liveness import check, SIZE, TABLE


@dataclass(frozen=True)
class Interval:
    ss: int
    low: int
    high: int
    owner: str
    activation: int

    def physical(self):
        check(0 < self.low < self.high <= 0xffff and
              0 <= self.ss*16 < SIZE-self.high+1, 'wrapped interval')
        return self.ss*16+self.low, self.ss*16+self.high


def intervals(trace, layout):
    """Only this bounded ABI: same SS, downward nonwrapping stack,
    caller-pushed four-byte far return and no incoming parameter cleanup.
    Keep all active frames protected. Track each outer invocation anew.
    """
    with open(layout) as f:
        frames = {r['owner']:int(r['size']) for r in csv.DictReader(f)
                  if r['status']=='frame'}
    with TABLE.open() as f:
        edges = [r for r in csv.DictReader(f) if r['kind'] in ('in','internal')]
    stack, result = [], []
    ss = top = floor = prior = owner = None
    serial = 0
    outside = False
    for event in trace:
        kind, sp = event['kind'], event['sp']
        if kind=='edge' and (event['tag'] & 0xffffff00)==0xffffff00:
            check(ss is None and not stack and not outside, 'missed release')
            ss, prior = event['ss'], sp
            top = floor = owner = None
        check(ss is not None and ss==event['ss'] and 0x200<=sp<=0x4000
              and not sp%2 and ss*16+0x4000<=SIZE, 'invalid stack domain')
        if kind=='sp':
            check(event['outside']==outside, 'wrong stack owner')
            if stack and not outside:
                frame = stack[-1]
                size = frames[frame['owner']]
                if not frame['moves']:
                    check(sp==frame['entry']-2, 'missing saved BP')
                elif len(frame['moves'])==1 and size:
                    check(sp==frame['entry']-2-size and event['bp']==prior,
                          'layout differs from listing')
                elif sp<prior:
                    check(prior-sp==2, 'unclassified downward transition')
                frame['moves'].append(sp)
                floor = min(floor,sp)
            elif outside:
                # A provider cannot allocate a new low-water mark for the
                # caller. Do not certify an unsupported stack adjustment.
                check(sp>=prior, 'unverified external stack use')
            prior = sp
            continue
        check(sp==prior, 'missed SP transition')
        if kind=='outside':
            check(not outside, 'outside reentry')
            outside=True
        elif kind=='back':
            check(outside, 'orphan provider return')
            outside=False
        elif kind=='enter':
            check(not outside, 'area reentry')
            target='U'+event['owner'].removeprefix('pr_ovl_').replace('_',':').upper()
            check(target in frames and int(target[-4:],16)==event['ip'],'unlisted owner')
            callers=[r for r in edges if r['target']==target and
                     r['kind']==('internal' if stack else 'in') and
                     int(r['continuation'][-4:],16)==event['ret']]
            check(len(callers)==1,'unknown or ambiguous continuation')
            if not stack:
                serial+=1
                owner,top,floor=target,sp+4,sp
            stack.append(dict(entry=sp,owner=target,bp=event['bp'],
                              ret=event['ret'],moves=[]))
        elif kind=='leave':
            check(stack and not outside,'missing handler')
            f=stack.pop()
            e=f['entry']
            check(event['status']==0 and sp==e+4 and event['bp']==f['bp']
                  and event['ip']==f['ret'] and f['moves'][-3:]==[e,e+2,e+4],
                  'unverified exit')
            if not stack:
                check(sp==top and floor<top,'unbalanced area')
                result.append((0xfffc0000|int(owner[-4:],16),event,
                               Interval(ss,floor,sp,owner,serial)))
        elif kind=='edge':
            span=None
            if not stack and floor is not None and sp>floor:
                check(sp<=top,'handoff crosses caller-owned storage')
                span=Interval(ss,floor,sp,owner,serial)
            result.append((event['tag'],event,span))
            if (event['tag'] & 0xffffff00)==0xfffffe00:
                check(not stack and not outside,'active frame at host return')
                ss=None
        else:
            raise ValueError('unrecognized trace event')
    check(ss is None and not stack and not outside,'incomplete route')
    return result


def bind(frame, point):
    tag,event,span=point
    check(frame.tag==tag and all(frame.regs[k]==event[k] for k in ('ss','bp','sp','ip')),
          'unbound observation')
    if span:
        check((span.ss,span.high)==(frame.regs['ss'],frame.regs['sp']),'moved handoff')
    return span


def pointers(frame, span, dead=()):
    """Conservative DOS16 representation check for the bound driver.
    No external context retains guest addresses. Treat every live packed
    word as a potential segment-relative offset and every packed dword as
    a far pointer (unaligned and 20-bit wrap included). Register pairs are
    also candidates. Do not infer liveness merely from an ES:DI spelling.
    """
    lo,hi=span.physical()
    regs=frame.regs
    check(len(frame.ram)==SIZE and span.ss==regs['ss'] and span.high==regs['sp'],
          'memory domain')
    raw=np.frombuffer(frame.ram,dtype=np.uint8)
    # All nonzero words can be found from the nonzero byte and predecessor.
    # Also retain zero offsets in far pointers with nonzero segment words.
    nonzero=np.flatnonzero(raw)
    starts=np.unique(np.concatenate([(nonzero-i) % SIZE for i in range(4)]))
    def word(pos):
        return raw[pos%SIZE].astype(np.int64)+256*raw[(pos+1)%SIZE].astype(np.int64)
    def hit(address):
        return (lo<=address)&(address<hi)
    off=word(starts)
    seg=word(starts+2)
    live4=(starts<lo)|(starts+4>hi)
    live2=(starts<lo)|(starts+2>hi)
    def require_clear(mask,what):
        matches=starts[mask]
        if len(matches):
            raise ValueError((what,hex(int(matches[0]))))
    require_clear(live4 & hit((16*seg+off)%SIZE),'far pointer in memory')
    names={'ax','bx','cx','dx','si','di','bp','sp','cs','ip','ds','es','ss'}-set(dead)
    for n in sorted(names):
        base=regs[n]*16
        check(not hit(base%SIZE),('implicit zero offset',n))
        require_clear(live2 & hit((base+off)%SIZE),'memory offset via '+n)
        require_clear(live2 & hit((16*off+regs[n])%SIZE),'memory segment via '+n)
    for a in sorted(names):
        for b in sorted(names):
            check(not hit((regs[a]*16+regs[b])%SIZE),('register pointer',a,b))
