#!/usr/bin/env python3
"""List direct map service frame dependencies; unknowns are not proofs of absence."""
import csv,sys
from functools import lru_cache
from pathlib import Path
from boundary_locals import (Flow, Listings, fixed_bp, incoming_links, label, nested_index,
                             parent_parameters, width)

def key(text):
    return (text[0],int(text[1:5],16),int(text[6:],16))

def inspect(flow):
    yield from incoming_links(flow)
    if flow.open or len(flow.exits)!=1:
        yield 'open-control'
        return
    cleanup,=flow.exits
    for ip,i in flow.ins.items():
        for op in i.operands:
            if fixed_bp(i,op) and op.mem.disp>=2 and op.mem.disp+width(i,op)>cleanup+2:
                yield 'beyond-args@'+flow.key(ip)

def generate(rows,listing):
    get=lru_cache(None)(lambda start:Flow(listing,start))
    for target in sorted({r['target'] for r in rows if r['kind']=='out'}):
        f=get(key(target))
        yield target,'service',';'.join(map(str,sorted(f.exits))),';'.join(sorted(set(inspect(f))))
        for site,callee in sorted(f.call.items()):
            slots=parent_parameters(f,site)
            if not slots:continue
            if not callee:
                yield target,f.key(site),'unknown','unresolved BP argument'
                continue
            child=get(callee)
            accesses={child.key(ip) for ip in child.ins if list(nested_index(child,ip,slots))}
            notes=['parent-index@'+ip for ip in sorted(accesses)]
            if not accesses:notes.append('extent unresolved')
            yield target,f.key(site),label(callee),';'.join(notes)

if __name__=='__main__':
    src=Path(__file__).resolve().parents[2]/'docs/re/MAP_BOUNDARY_LIVENESS.csv'
    with src.open() as stream:
        rows=list(csv.DictReader(stream))
    out=csv.writer(sys.stdout,lineterminator='\n')
    out.writerow(('service','site','cleanup_or_callee','frame_review'))
    out.writerows(generate(rows,Listings()))
