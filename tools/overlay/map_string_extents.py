"""Static buffer-width evidence. Do not infer ownership from a stale string length."""
from functools import lru_cache
from collections import defaultdict
from boundary_liveness import Listings,label
from boundary_locals import Flow
from capstone.x86 import X86_OP_IMM, X86_OP_MEM
import json

def windows(listing):
    get=lru_cache(None)(lambda key:Flow(listing,key))
    sizes=defaultdict(dict)
    evidence=[]
    def bind(flow,offset,n,ip,why):
        assert 0<n<=offset<=flow.size
        key=f'{flow.start[2]:04X}'
        sizes[key][offset]=max(n,sizes[key].get(offset,0))
        evidence.append((flow.key(ip),label(flow.start),offset,n,why))
    for unit,entry in [(0x68,0x818),(0x68,0x989),(0x68,0xd6d),(0x3bd,0x10c7)]:
        f=get(('U',unit,entry))
        for site,callee in sorted(f.call.items()):
            if callee not in [('R',0xaf8,ip) for ip in (0xb0b,0xb25,0x1366)]:continue
            seq=f.chain(site,10)
            addresses=[i for i in seq if i.op_str.startswith('di, ') and i.mnemonic in ('lea','mov')]
            def local(ins):
                op=ins.operands[1]
                assert op.type==X86_OP_MEM and ins.reg_name(op.mem.base)=='bp' and not op.mem.index
                return -op.mem.disp
            if callee[2]==0xb0b:
                dst,src=addresses[-2:]
                start=local(dst)
                if src.mnemonic=='mov':
                    assert src.operands[1].type==X86_OP_IMM
                    literal=src.operands[1].imm
                    bind(f,start,1+listing.code[unit][literal],site,'literal')
                else:
                    # Pascal work buffer is also the destination retained
                    # across the following append. Confirm the call pair.
                    local(src)
                    assert f.call[site+10]==('R',0xaf8,0xb98)
                    bind(f,start,256,site,'append workspace')
            else:
                assert seq[-1].op_str=='ax' and seq[-1].mnemonic=='push'
                assert seq[-2].mnemonic=='mov' and seq[-2].op_str.startswith('ax, ')
                n=seq[-2].operands[1].imm
                bind(f,local(addresses[-1]),n+1,site,'declared capacity')
            if callee[2]==0xb0b and f.call.get(site+10)==('R',0xaf8,0xb98):
                bind(f,start,256,site,'append workspace')
    # Retrieve the widths passed to StrAssign by direct string consumers.
    caps=defaultdict(list)
    for target in [('U',0x3b0,0x3bd),('R',0x709,0xd68),('R',0x802,0x716),('U',0x3ce,0x1c8)]:
        f=get(target)
        for ip,callee in sorted(f.call.items()):
            if callee!=('R',0xaf8,0xb25):continue
            seq=f.chain(ip,8)
            if len(seq)!=8 or seq[0].mnemonic!='les' or not seq[0].op_str.startswith('di, ptr [bp + '):continue
            assert seq[-1].mnemonic=='push' and seq[-1].op_str=='ax'
            assert seq[-2].op_str.startswith('ax, ')
            caps[label(target)].append([seq[0].operands[1].mem.disp,seq[-2].operands[1].imm])
    return {'sizes':sizes,'consumer_assignments':caps,'sites':evidence}

if __name__=='__main__':print(json.dumps(windows(Listings()),sort_keys=True))
