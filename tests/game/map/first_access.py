"""Bounded first-touch evidence for a retired local; never a RAM mask.

Feed a non-PIE linked driver's Lackey stream, with test snapshots OFF.
The caller must independently bind a verified prior activation, listing
layout and physical address to the run. A missing write never proves death.
"""
import re
import subprocess


def symbol(exe, name):
    rows = subprocess.check_output(['nm','-S',exe],text=True).splitlines()
    row, = (s.split() for s in rows if s.split()[-1] == name)
    return int(row[0],16),int(row[1],16)


def sole_return(exe, name):
    obj = subprocess.check_output(['objdump','-d','--no-show-raw-insn',
                                  '--disassemble='+name,exe],text=True)
    address, = re.findall(r'^\s*([0-9a-f]+):\s+ret[q]?\s*$',obj,re.M)
    return int(address,16)


def touches(address, start, size, kind):
    if kind not in ('L','M','S') or size <= 0:
        raise ValueError('unclassified access')
    if start <= address < start+size:
        return 'write' if kind=='S' else 'read'
    return None


def first_access(exe, owner, next_owner, caller, physical, argument):
    """Monitor the first activation through return to the test driver.
    Count argument loads independently as a positive instrumentation check.
    Never extend the observation to a test reset or later invocation.
    """
    base,size = symbol(exe,'mem')
    if not (size==1<<20 and 0<=physical<size and 0<=argument<size):
        raise ValueError('invalid RAM binding')
    entry = symbol(exe,owner)[0]
    retired = sole_return(exe,owner)
    resumed = symbol(exe,next_owner)[0]
    exit_ip = sole_return(exe,caller)
    service = symbol(exe,'outside')[0]
    phase = 'before'
    calls = loads = 0
    first = None
    cmd = ['valgrind','--tool=lackey','--trace-mem=yes','--basic-counts=no',
           '--log-fd=1',str(exe)]
    rx = re.compile(rb'\s*([ILMS])\s+([0-9a-fA-F]+),(\d+)\s*')
    with subprocess.Popen(cmd,stdout=subprocess.PIPE) as proc:
        ip = None
        for line in proc.stdout:
            if phase=='returned' or line.startswith(b'==') or not line.strip():
                continue
            match = rx.fullmatch(line)
            if not match:
                raise ValueError(('unknown event',line[:32]))
            op,addr,n = match.groups()
            kind = op.decode()
            addr = int(addr,16)
            if kind == 'I':
                ip = addr
                if ip == entry:
                    if phase!='before':
                        raise ValueError('unexpected re-entry')
                    phase='active'
                elif ip == retired:
                    if phase!='active':
                        raise ValueError('unmatched return')
                    phase='retired'
                elif phase in ('retired','reused'):
                    if ip == service:
                        calls += 1
                    elif ip == resumed:
                        if phase!='retired':
                            raise ValueError('unexpected reuse')
                        phase='reused'
                    elif ip == exit_ip:
                        if phase!='reused':
                            raise ValueError('missing next activation')
                        phase='returned'
                continue
            if phase not in ('retired','reused'):
                continue
            if touches(base+argument,addr,int(n),kind)=='read' and phase=='retired':
                loads+=1
            role=touches(base+physical,addr,int(n),kind)
            if role and first is None:
                first=(role,phase,calls,kind,int(n),hex(ip))
        if proc.wait() or phase!='returned' or not loads:
            raise ValueError(('incomplete observation',phase,loads))
    return first,loads
