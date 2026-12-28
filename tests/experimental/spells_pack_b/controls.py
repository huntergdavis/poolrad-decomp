#!/usr/bin/env python3
"""Independent negative controls; no protected input data or RAM dumps."""
import argparse
from copy import deepcopy
import ctypes as C
from pathlib import Path
import tempfile

from bridge import Bridge, Cell, FIELD, Place, Ref, Refused, Request, encode
from gate import check_summary, digest, need, read_json, row_file, verify_authority, witness_manifest
from services import accept


class Synthetic:
    @staticmethod
    def linear(seg,off):
        return seg*16+(off&65535)

    @staticmethod
    def entry(*args):
        return bytearray(1<<20),dict(ds=0x1000,ss=0x1000,cs=0xf000,sp=0x1000,bp=0x10f0,ax=0xa56a),0


def bridge():
    return Bridge(Synthetic,dict(id='OVL_0038_3134',calls=[]),b'',{},{})


def reject(run,token):
    try:
        run()
    except (ValueError,Refused,FileNotFoundError) as e:
        need(token in str(e),'negative rejected for wrong reason: '+str(e))
        return
    raise RuntimeError('negative unexpectedly accepted: '+token)


def write(b,ref,cell):
    return b._access(None,Place(ref,0,FIELD.index('BYTE_34')),C.pointer(cell),True)


def synthetic():
    b=bridge()
    p=b.sp-2
    raw=encode(0x2345,0x6789)
    b.store(b.ds,p,4,raw)
    need(b.pair_from(b.ds,p,raw)==encode(0x2345,0x2345),'ordered same-location push failed')

    b=bridge()
    raw=encode(0x2345,0x4567)
    wrong=b.mint(raw,'member')
    before=bytes(b.ram)
    need(not write(b,wrong,Cell(byte=42)) and b.error and b.ram==before,'wrong role did not fail closed')

    b=bridge()
    old=b.mint(raw,'saved-item')
    b.generation+=1
    before=bytes(b.ram)
    need(not write(b,old,Cell(byte=42)) and b.error and b.ram==before,'stale generation did not fail closed')

    b=bridge()
    b.store(b.ss,b.bp-4,4,raw)
    ref=b.typed_value('SAVED')
    b.store(b.ss,b.bp-4,4,encode(0x2345,0x4568))
    before=bytes(b.ram)
    need(not write(b,ref,Cell(byte=42)) and b.error and b.ram==before,'live rebinding did not fail closed')

    b=bridge()
    b.store(0x2345,0x4567+0x34,2,0x2d00)
    ref=b.mint(raw,'saved-item')
    need(write(b,ref,Cell(byte=42)) and b.fetch(0x2345,0x4567+0x34,2)==0x2d2a,'valid one-byte write or neighbor')
    before=bytes(b.ram)
    need(not write(b,ref,Cell(byte=5,word=9)) and b.error and b.ram==before,'dirty width did not fail closed')

    b=bridge()
    correct=b.mint(raw,'carried:notice')
    wrong=b.mint(encode(0x2346,0x4557),'carried:notice')
    b.ticket=('notice',Request(subject=correct),(),b.generation)
    reject(lambda: accept(b,'notice',Request(subject=wrong)),'wrong typed carried operands')
    accept(b,'notice',Request(subject=correct))
    print('bridge controls: ordered aliases; wrong role, stale epoch, rebound source, dirty width, wrong carry; unchanged positive')


def receipt_controls(work,attempt,scratch):
    lock=read_json((work/'replay-lock.json').read_bytes())
    pin=lock['rows'][0]
    d=attempt/pin['id']
    r,_,_=row_file(d)
    identity={k:r[k] for k in ('id','attempt','nonce','input_seal','lock_sha256','base','fixture','binary')}
    verify_authority(attempt,[p['id'] for p in lock['rows']],digest((attempt/'original-witnesses.SHA256').read_bytes()))
    w=(d/'original-witness.json').read_bytes()
    anchored=digest(w)
    original=read_json(w)
    returning=sorted({n for c in original['cases'] if c['stop'] is None for n in c['starts']})
    stopping=sorted({n for c in original['cases'] if c['stop'] is not None for n in c['starts']})
    helpers=[h for c in original['cases'] for h in c['helpers']]
    expected=dict(decoded=original['decoded'],never=original['never'],returning=returning,stopping=stopping,
                  targets=[list(x) for x in sorted({(h['seg'],h['off']) for h in helpers})],
                  helper_boundaries=len(helpers),pending_words=sum(h['words'] for h in helpers),
                  projection_boundaries=len(helpers)+pin['cases'])
    check_summary(r,identity,pin,expected,anchored)
    bogus=next(i for i in range(65536) if i not in expected['decoded'])
    need(len(stopping)>1 and expected['pending_words']>0,'negative control row lacks required coverage')
    for patch,message in (
        ({'stopping':stopping[:-1]},'stopping'),
        ({'pending_words':0},'pending_words'),
        ({'decoded':sorted([*r['decoded'],bogus]),'returning':sorted([*r['returning'],bogus])},'decoded'),
        ({'masks':1},'mask failure'),
        ({'typed_original':r['cases']-1},'count'),
        ({'nonce':'0'*32},'stale'),
        ({'input_seal':'0'*64},'stale'),
        ({'witness_sha256':'0'*64},'witness')):
        wrong=deepcopy(r)
        wrong.update(patch)
        reject(lambda: check_summary(wrong,identity,pin,expected,anchored),message)

    with tempfile.TemporaryDirectory(prefix='receipt-controls-',dir=scratch) as tmp:
        p=Path(tmp)
        f=p/pin['id']
        f.mkdir()
        names=('exit','time','stdout','stderr','summary.json','original-witness.json')
        old={k:(d/k).read_bytes() for k in names}
        for k,v in old.items():
            (f/k).write_bytes(v)
        row_file(f)
        for name,bad,token in (
            ('exit',b'1\n','worker failure'),('time',b'','timing'),('stderr',b'worker error\n','stderr'),
            ('stdout',b'','stdout'),('summary.json',None,'summary.json')):
            if bad is None:
                (f/name).unlink()
            else:
                (f/name).write_bytes(bad)
            reject(lambda: row_file(f),token)
            (f/name).write_bytes(old[name])
        ids=[pin['id']]
        manifest=witness_manifest(p,ids)
        (p/'original-witnesses.SHA256').write_bytes(manifest)
        verify_authority(p,ids,digest(manifest))
        (f/'original-witness.json').write_bytes(w+b' ')
        (p/'original-witnesses.SHA256').write_bytes(witness_manifest(p,ids))
        reject(lambda: verify_authority(p,ids,digest(manifest)),'authority changed')
    print('receipt controls: truncated stopped set, zero words, fabricated decoded+returning start, mask, stale seal, missing/failed worker, and resealed witness rejected')


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--work',type=Path)
    p.add_argument('--attempt',type=Path)
    p.add_argument('--scratch',type=Path)
    a=p.parse_args()
    synthetic()
    if a.attempt:
        need(a.work is not None and a.scratch is not None,'missing receipt control arguments')
        receipt_controls(a.work,a.attempt,a.scratch)
