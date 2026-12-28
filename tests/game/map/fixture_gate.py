"""Fail closed on the first semantic difference. Only named exceptions skip ON."""
from pathlib import Path
import csv,gc,sys,time,ctypes as C,hashlib
import check_dos16_handlers as h
from semantic_cases import Fixture,Unproved,raw,match,check_state
from fixture_steps import grid,party,tile,wrapped
from fixture_dispatch import dispatch,loader
import fixture_strings as strings

TYPED={'0294':party,'04DF':party,'073B':wrapped,'0818':tile,'0989':dispatch,
       '0D6D':dispatch,'031F':grid,'10C7':loader}
REFERENCE={('OVL_0068_0989',138):'REFERENCE_WINDOW_OVERLAP',
           ('OVL_03BD_10C7',35):'HOLD_RELEASE_EXTENT_NOT_A_BYTE_HIT'}

def controls():
    for what,fn in [('scalar',lambda:match(1,(0,),(256,))),
                    ('pointee',lambda:match(2,(b'ab',),(b'ac',))),
                    ('below',lambda:check_state(b'aBc',b'abc',2,3)),
                    ('above',lambda:check_state(b'aBc',b'abc',0,1))]:
        try:fn()
        except ValueError:print('rejected',what)
        else:raise AssertionError(what)
    check_state(b'aBc',b'abc',1,2)

def run(links,proof,counts,output,certificate,subset=None,deadline=None,pending=None):
    off,on=[C.CDLL(str(links/(m+'.so'))) for m in ('OFF','ON')]
    with (proof/'classification.csv').open() as stream:
        screen={(r['id'],int(r['number'])):r for r in csv.DictReader(stream)}
    assert len(screen)==624
    controls()
    strings.controls(strings.signature(certificate),match)
    with output.open('x',buffering=1) as log, output.with_suffix('.audit').open('x',buffering=1) as audit:
        writer=csv.writer(log)
        writer.writerow(('entry','number','seed','calls','refused','OFF','ON','scope'))
        for line in counts.read_text().splitlines()[:8]:
            name,n,sym,digest=line.split()
            suffix=name[-4:]
            if subset and suffix not in subset:continue
            assert hashlib.sha256((Path(h.__file__).parent/'dos16_cases'/(name+'.json')).read_bytes()).hexdigest()==digest
            row=h.load(name)
            assert len(row['cases'])==int(n) and row['symbol']==sym
            image,stubs=h.original(row)
            print('start',name,len(row['cases']),flush=True)
            for number,case in enumerate(row['cases'],1):
                if deadline and time.time()>=deadline:raise SystemExit('deadline reserve')
                key=(name,number)
                if pending is not None and key not in pending:continue
                review=screen[key]
                assert int(review['seed'])==case['seed']
                assert review['outcome']==REFERENCE.get(key,'CLEAR_IN_SCREEN')
                lo,last=[int(x,16) for x in review['observed_frame'].split('-')]
                assert 0<=lo<=last<h.RAM_SIZE
                try:
                    events,r,final=h.run_original(row,image,stubs,case,set())
                    span=(lo,last+1)
                    if pending is None:
                        raw(getattr(off,sym),suffix,row,image,case,events,final,r,span)
                    else:
                        before=pending[key]
                        assert (case['seed'],len(events),case['stop'] or 0)==tuple(int(before[c]) for c in ('seed','calls','refused'))
                    scope=review['outcome']
                    status='REFERENCE_ONLY'
                    if key not in REFERENCE:
                        f=Fixture(row,image,case,events,span,certificate)
                        try:
                            answer=TYPED[suffix](f,on)
                            f.finish(answer,final,r)
                            status='PASS'
                        except Unproved as exc:
                            status='UNPROVED'
                            scope=str((f.n,exc.args))
                        finally:
                            print(name,number,f.n,f.writes,f.outputs,f.consumption,file=audit)
                            f.keep.clear()
                            f.events=None
                            del f
                    writer.writerow((*key,case['seed'],len(events),case['stop'] or 0,'PRIOR' if pending is not None else 'PASS',status,scope))
                    del events,final
                    gc.collect()
                except Exception as exc:
                    print('STOP',key,type(exc).__name__,str(exc)[:240],flush=True)
                    raise
            print('finished group',name,flush=True)
