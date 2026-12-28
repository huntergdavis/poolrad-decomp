"""Independent audit of the ten scoped frame projections.

Widths are in push order, including arguments carried across helpers. 'w'
means a full word (including each far half), 'b' a low-byte argument in a
word slot. These are ABI bindings from the registered retained C, not a
candidate-provided pop count or special cases of fixture reply data.
"""

CONTRACT = {
    'OVL_0038_0400': (0, {(0x00ba,0x23db):''}),
    'OVL_0038_0775': (22,{(0x00ba,0x2199):'wwbww',(0x0af8,0x0b0b):'wwbwwww',
                         (0,0x0058):'wwbww',(0x00b0,0x002a):'wwbww'}),
    'OVL_0038_0C4B': (6, {(0x0af8,0x0b0b):'wwwwww',(0x00ba,0x16ec):'wwwwbb'}),
    'OVL_0038_12FB': (0, {(0,0x001f):'wwbbw',(0x00b0,0x0089):'wwbb',(0x00ba,0x234a):'ww'}),
    'OVL_0038_1490': (2, {(0,0):'b'}),
    'OVL_0038_28BF': (26,{(0x03e0,0x007f):'wwbb',(0x0af8,0x0b0b):'wwbwwww',(0x00b0,0x0057):'wwbww'}),
    'OVL_0086_14C7': (2, {(0x00ba,0x26c2):'bbbb',(0x00b0,0x004d):'bbbwbb',
                         (0x0af8,0x0b0b):'bbbwbwwww',(0,0x08c3):'bbbwbww'}),
    'OVL_0086_2892': (10,{(0x0af8,0x0b0b):'bbwwww',(0,0x2764):'bbww'}),
    'OVL_0086_2E02': (10,{(0x00b0,0x006b):'wwb',(0x0af8,0x0b0b):'bbbbbwwww',(0,0x08c3):'bbbbbww'}),
    'OVL_0086_2EE5': (14,{(0x00b0,0x007a):'wwbbww',(0x0af8,0x0b0b):'wwwwww',
                         (0x00ba,0x16ec):'wwwwbb',(0,0x07d6):'wwbb',(0x00b0,0x0052):'wwbwbb'}),
}


class ProjectionError(ValueError):
    pass


def require(ok, message):
    if not ok:
        raise ProjectionError(message)


def physical(seg, off):
    return (16*seg+(off%65536))%1048576


def differing(a, b):
    if a==b:
        return set()
    try:
        import numpy as np
        return set(map(int,np.flatnonzero(np.frombuffer(a,np.uint8)!=np.frombuffer(b,np.uint8))))
    except ImportError:
        return {i for i,(x,y) in enumerate(zip(a,b,strict=True)) if x!=y}


def audit(row, case, adapter, entry, events, original_ram):
    rid=row['id']; local,schema=CONTRACT[rid]; ss,ds=adapter.ss,adapter.ds
    bp=(adapter.initial['sp']-2)&0xffff
    def stack(off):
        return physical(ss,off)
    mask={stack(bp),stack(bp+1)}
    private=set(); high=set(); seen=set()
    counts=dict(boundaries=0,words=0,bytes=0,high_diff=0,private_diff=0,max_mask=0,read_abi=0)
    if rid=='OVL_0038_1490' and entry[physical(ds,0x6819)]&1:
        private.add(stack(bp-2))
        if entry[physical(ds,0x681c)]:
            private.add(stack(bp-1))
    mask.update(private)

    def boundary(got, want, reported, where):
        require(reported==mask,f'{where}: exclusion set differs from ABI contract')
        delta=differing(got,want)
        require(not delta-(high|private),f'{where}: difference outside incidental high/loop bytes')
        counts['high_diff']+=len(delta&high)
        counts['private_diff']+=len(delta&private)
        counts['boundaries']+=1
        counts['max_mask']=max(counts['max_mask'],len(mask))

    require(len(events)==len(adapter.steps),'helper count differs')
    if case['stop'] is not None:
        require(len(events)==case['stop'] and adapter.stopped and adapter.ram==adapter.steps[-1][4],
                'stop boundary was not left in place')
    for j,(got,want) in enumerate(zip(adapter.steps,events,strict=True),1):
        seg,off,sp,pending,ram,reported=got
        sg,ip,regs,reference,kind,pop,_=want
        key=(sg,ip); seen.add(key)
        require(key in schema,f'helper {j}: target outside projection contract')
        widths=schema[key]
        require((seg,off,sp,ss,ds,'far')==(sg,ip,regs['sp'],regs['ss'],regs['ds'],kind),
                f'helper {j}: target or frame differs')
        require(pop==next(x['args'] for x in row['calls'] if (x['seg'],x['off'])==key),f'helper {j}: cleanup differs')
        require(sp==(bp-local-2*len(widths)-4)&0xffff,f'helper {j}: frame depth differs')
        slots=tuple(((sp+4+2*(len(widths)-1-i))&0xffff,w=='w') for i,w in enumerate(widths))
        require(slots==pending,f'helper {j}: pending slots/widths differ')
        for i in range(4):
            loc=stack(sp+i); mask.add(loc); high.discard(loc)
        for slot,full in slots:
            lo,hi=stack(slot),stack(slot+1)
            mask.update((lo,hi)); high.discard(lo)
            if full:
                high.discard(hi)
            else:
                high.add(hi)
            require(ram[lo]==reference[lo] and (not full or ram[hi]==reference[hi]),f'helper {j}: pending value differs')
            counts['words' if full else 'bytes']+=1
        boundary(ram,reference,reported,f'helper {j}')
    boundary(adapter.ram,original_ram,adapter.abi-adapter.external,'exit')
    require(not adapter.external&mask,'locked case aliases an external write with ABI storage')
    touches=adapter.live_reads&mask
    expected_live={stack(bp-10),stack(bp-9)} if rid=='OVL_0086_14C7' else set()
    require(not touches-expected_live,'unexpected live ABI-origin byte was read')
    counts['read_abi']=len(touches)
    return counts,seen
