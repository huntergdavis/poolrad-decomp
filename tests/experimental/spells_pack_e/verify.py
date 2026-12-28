#!/usr/bin/env python3
"""One original trace per case; independent retained and typed starts per build."""
import argparse
import ctypes as C
import gc
import json
from pathlib import Path
import subprocess
import sys
import time

from sample import HERE, ROOT, selected, show, require
from e_bridge import Bridge, configure, row_key, ROUTINES
import e_services  # bind before input capture
from projection import FIELDS, FRAMES
from replay import decoded_frame, pending_witness
from provenance import MODES, bindings, canonical, check_runtime, filehash, runtime

def retained(runner, row, image, case, model, contracts):
    ram, regs, _ = runner.entry(row, image, case)
    memory = (C.c_uint8 * runner.RAM_SIZE).from_buffer(ram)
    cpu = runner.Cpu(**regs)
    events, errors = [], []

    @runner.CALLBACK
    def reply(_context, seg, off, _memory, state):
        try:
            regs = {name: getattr(state[0], name) for name in runner.REGS}
            pop = contracts[seg,off]
            require(len(events) < 4096, 'retained helper bound')
            events.append((seg, off, regs, bytes(ram), 'far', pop, 0))
            n = len(events)
            if n == case['stop']:
                return 0
            updated = dict(regs)
            runner.stub(case, n, ram, updated, pop, 'far')
            for k, v in updated.items():
                setattr(state[0], k, v)
            return 1
        except Exception as exc:
            errors.append(type(exc).__name__)
            return 0

    status = model(memory, len(ram), C.byref(cpu), reply, None)
    require(not errors, 'retained callback failed: ' + ','.join(errors))
    return status, events, {name: getattr(cpu, name) for name in runner.REGS}, bytes(ram)



def build(folder, jobs, runner, rows):
    products = {}
    libraries = {}
    for key, cmd in jobs.items():
        path = folder/(key+'.so')
        subprocess.run([*cmd,'-shared','-o',str(path)],cwd=ROOT,check=True)
        products[path.name] = filehash(path)
        lib = C.CDLL(str(path))
        if key.startswith('typed'):
            configure(lib)
        else:
            for row in rows:
                model = getattr(lib,row['symbol'])
                model.argtypes = [runner.RAM_PTR,C.c_size_t,C.POINTER(runner.Cpu),runner.CALLBACK,C.c_void_p]
                model.restype = C.c_int
        libraries[key] = lib
    return products, libraries


def compare_modes(runner, row, image, case, calls, libraries, original, slots):
    results = {}
    for mode in MODES:
        model = getattr(libraries['retained-'+mode],row['symbol'])
        machine = retained(runner,row,image,case,model,calls)
        bridge = Bridge(runner,row,image,case,calls)
        status = bridge.run(libraries['typed-'+mode])
        error = bridge.error or ('unexpected refusal' if status not in (0,2) else '')
        results[mode] = dict(retained_original=machine==original, typed_status=status,
                             typed_original=error or bridge.compare(status,original,slots),
                             typed_retained=error or bridge.compare(status,machine,slots))
        del bridge, machine
        gc.collect()
    return results


def trace(runner, row, program, case, index, frame, calls, libraries):
    image, stubs = program
    reached = set()
    events, regs, ram = runner.run_original(row,image,stubs,case,reached)
    stop = case['stop']
    require(stop is None or stop==len(events), 'bad stop ordinal')
    slots, helpers = pending_witness(runner,case,frame,events)
    original = (2 if stop else 0,events,regs,ram)
    outcomes = compare_modes(runner,row,image,case,calls,libraries,original,slots)
    return dict(id=row['id'],index=index,seed=case['seed'],stop=stop,reached=sorted(reached),
                helpers=helpers, comparisons=outcomes)


def main():
    require(__debug__, 'original checker requires ordinary Python')
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory',type=Path)
    folder = parser.parse_args().directory.resolve()
    require(folder.is_relative_to((ROOT/'resources').resolve()), 'private scratch output required')
    folder.mkdir()
    sys.path.insert(0,str(ROOT/'tests/recovered'))
    import check_dos16_handlers as runner
    started = time.monotonic()
    lock = selected()
    require(lock==json.loads((HERE/'sample_lock.json').read_bytes()),'altered sample')
    require(tuple(row_key(r['id']) for r in lock['rows'])==ROUTINES and
            set(ROUTINES)==set(FRAMES)==set(FIELDS), 'wrong typed projection')
    rows = []
    for entry in lock['rows']:
        for key,seal in (('fixture','fixture_sha256'),('path','sha256')):
            require(filehash(ROOT/entry[key])==entry[seal],'unbound row input')
        rows.append(json.loads(show(entry['fixture'])))
    programs = [runner.original(r) for r in rows]
    never = runner.dos16_unreachable.load_list(runner.CHECKER_ROWS)
    unrun = runner.load_batch_unrun(runner.CHECKER_ROWS)
    inputs = bindings(rows)
    products, libs = build(folder,inputs['commands'],runner,rows)
    initial = runtime()
    witness = folder/'witness.jsonl'
    summaries = []
    with witness.open('x',buffering=1) as log:
        for row,program in zip(rows,programs,strict=True):
            key = row['id']
            start = time.monotonic()
            calls = {(c['seg'],c['off']):c['args'] for c in row['calls']}
            require(len(calls)==len(row['calls']) and not any('indirect' in c or 'near_true' in c for c in row['calls']),
                    'unsupported helper binding')
            frame = decoded_frame(runner,row,program[0])
            require(frame==FRAMES[row_key(key)][0], 'wrong typed frame')
            starts = runner.instruction_starts(row,program[0])
            excluded = set(runner.never_run(row,never.get(key)))
            gap = unrun.get(key,set())
            summary = dict(id=key,starts=sorted(starts),never=sorted(excluded),unrun=sorted(gap),
                           cases=0,stops=0,helpers=0,pending=0,issues=[])
            for i,case in enumerate(row['cases'],1):
                event = trace(runner,row,program,case,i,frame,calls,libs)
                print(json.dumps(event,sort_keys=True),file=log)
                summary['cases']+=1
                summary['stops']+=int(bool(case['stop']))
                summary['helpers']+=len(event['helpers'])
                summary['pending']+=sum(h['words'] for h in event['helpers'])
                for mode,verdict in event['comparisons'].items():
                    if (not verdict['retained_original'] or verdict['typed_original'] or
                            verdict['typed_retained'] or verdict['typed_status']!=(2 if case['stop'] else 0)):
                        summary['issues'].append([i,mode,verdict])
                gc.collect()
            summary['seconds']=round(time.monotonic()-start,3)
            summaries.append(summary)
            print(key,summary['cases'],summary['helpers'],summary['pending'],'issues',len(summary['issues']),
                  summary['issues'][:1],flush=True)
    require(inputs==bindings(rows),'input drift')
    require(products=={name:filehash(folder/name) for name in products},'product drift')
    end = runtime()
    check_runtime(initial,end)
    totals = {key:sum(r[key] for r in summaries) for key in ('cases','stops','helpers','pending')}
    receipt = dict(base=lock['base'],tree=lock['tree'],sample=lock['selection_sha256'],inputs=inputs,
                   products=products,runtime_before=initial,runtime_after=end,totals=totals,
                   seconds=round(time.monotonic()-started,3),rows=summaries,witness=filehash(witness))
    (folder/'receipt.json').write_text(json.dumps(receipt,indent=2,sort_keys=True)+'\n')
    print(totals,receipt['seconds'],canonical(receipt),flush=True)
    require(not any(row['issues'] for row in summaries),'fixed sample mismatch')
    from audit import audit
    audit(folder,receipt,lock,rows)
    print('verified receipt and original witness')


if __name__=='__main__':
    main()
