"""Read back sealed evidence without running the handlers or typed bodies."""
from copy import deepcopy
import json
from pathlib import Path
import re
import sys

from sample import ROOT, HERE, require, selected, show
from projection import FRAMES
from provenance import MODES, filehash, canonical, check_runtime
from e_bridge import row_key
from replay import decoded_frame


def validate(receipt, lock, rows, events, runner, coverage):
    require((receipt['base'],receipt['tree'],receipt['sample'])==
            (lock['base'],lock['tree'],lock['selection_sha256']), 'incorrect base or roster')
    require(len(rows)==len(receipt['rows'])==21, 'missing or extra row')
    totals = dict(cases=0,stops=0,helpers=0,pending=0)
    records = iter(events)
    for meta, row, summary in zip(lock['rows'],rows,receipt['rows'],strict=True):
        key = row['id']
        require(summary['id']==key==meta['id'] and not summary['issues'], 'row identity or failure')
        counts = dict.fromkeys(totals,0)
        starts, never, gap, frame = coverage[key]
        require([sorted(s) for s in (starts,never,gap)]==
                [summary['starts'],summary['never'],summary['unrun']], 'coverage source')
        require(frame==FRAMES[row_key(key)][0], 'frame mismatch')
        seen = [set(),set()]
        calls = {(c['seg'],c['off']):c['args'] for c in row['calls']}
        used = set()
        for n,case in enumerate(row['cases'],1):
            event = next(records,None)
            stop = case['stop']
            require(event is not None and (event['id'],event['index'],event['seed'],event['stop'])==
                    (key,n,case['seed'],stop), 'case identity or stop')
            require(event['reached']==sorted(set(event['reached'])) and event['reached'] and
                    set(event['reached'])<=starts-never,'invalid observed starts')
            seen[bool(stop)].update(event['reached'])
            counts['cases']+=1
            counts['stops']+=int(bool(stop))
            require(set(event['comparisons'])==set(MODES),'missing build')
            for result in event['comparisons'].values():
                require(result==dict(retained_original=True,typed_status=2 if stop else 0,
                                     typed_original=None,typed_retained=None),'case disagreement')
            helpers = event['helpers']
            require(stop is None or stop==len(helpers), 'wrong stop ordinal')
            floor = (runner.LAYOUTS[case['layout']][2] - 2 - frame) & 65535
            for h in helpers:
                target = (h['seg'],h['off'])
                require(target in calls and h['pop']==calls[target], 'helper identity/cleanup')
                require(type(h['sp']) is int and 0<=h['sp']<=65535 and type(h['words']) is int,
                        'helper extent representation')
                active = (floor-h['sp']-4)&65535
                require(h['pop']<=active<=512 and active==2*h['words'] and
                        re.fullmatch('[0-9a-f]{64}',h['word_sha256']), 'pending word extent')
                used.add(target)
                counts['helpers']+=1
                counts['pending']+=h['words']
        require(used==set(calls), 'incomplete helper set')
        require(seen[0]==starts-never-gap and seen[0] and not (never & seen[1]),'return/stop coverage')
        require((counts['cases'],counts['stops'])==(meta['cases'],meta['stops']), 'wrong sample dimensions')
        for k,value in counts.items():
            require(summary[k]==value, 'row count mismatch')
            totals[k]+=value
    require(next(records,None) is None,'extra case')
    require(totals==receipt['totals'] and totals['cases']==628 and totals['stops']==74,'wrong totals')


def audit(folder, receipt, lock, rows):
    import check_dos16_handlers as runner
    require(receipt==json.loads((folder/'receipt.json').read_bytes()), 'receipt serialization')
    require(receipt['witness']==filehash(folder/'witness.jsonl'), 'witness digest')
    for path,seal in receipt['inputs']['files'].items():
        require(filehash(ROOT/path)==seal, 'tested source drift')
    require(set(receipt['products'])=={f'{layer}-{mode}.so' for layer in ('retained','typed') for mode in MODES},
            'missing build product')
    for file,seal in receipt['products'].items():
        require(filehash(folder/file)==seal, 'product drift')
    check_runtime(receipt['runtime_before'],receipt['runtime_after'])
    for mode in MODES:
        for layer in ('retained','typed'):
            name = f'{layer}-{mode}.so'
            require([name,receipt['products'][name]] in receipt['runtime_before']['mapped'],
                    'product not observed in runtime')
    events = [json.loads(s) for s in (folder/'witness.jsonl').read_text().splitlines()]
    unreachable = runner.dos16_unreachable.load_list(runner.CHECKER_ROWS)
    unrun = runner.load_batch_unrun(runner.CHECKER_ROWS)
    coverage = {}
    for row in rows:
        body = runner.original(row)[0]
        key = row['id']
        coverage[key] = (runner.instruction_starts(row,body),set(runner.never_run(row,unreachable.get(key))),
                         unrun.get(key,set()),decoded_frame(runner,row,body))
    validate(receipt,lock,rows,events,runner,coverage)
    def reject(name, edit):
        r = deepcopy(receipt)
        e = deepcopy(events)
        edit(r,e)
        try:
            validate(r,lock,rows,e,runner,coverage)
        except RuntimeError:
            print('rejected',name)
            return
        raise RuntimeError('missed mutation: '+name)
    reject('missing case',lambda r,e:e.pop())
    reject('duplicate case',lambda r,e:e.append(e[0]))
    reject('wrong stop',lambda r,e:next(x for x in e if x['stop']).update(stop=None))
    reject('pending span',lambda r,e:next(x for x in e if x['helpers'])['helpers'][0].update(words=777))
    reject('stopped coverage',lambda r,e:next(x for x in e if x['stop'])['reached'].append(-1))
    reject('false aggregate',lambda r,e:r['totals'].update(helpers=0))
    reject('typed result',lambda r,e:e[0]['comparisons']['O2-NDEBUG'].update(typed_retained='error'))
    reject('changed cleanup',lambda r,e:next(x for x in e if x['helpers'])['helpers'][0].update(pop=513))
    reject('wrong helper',lambda r,e:next(x for x in e if x['helpers'])['helpers'][0].update(seg=65536))
    print('receipt',canonical(receipt),'witness',receipt['witness'],receipt['totals'])


if __name__=='__main__':
    sys.path.insert(0,str(ROOT/'tests/recovered'))
    path = Path(sys.argv[1]).resolve()
    require(path.is_relative_to((ROOT/'resources').resolve()),'not a private receipt')
    lock = selected()
    require(lock==json.loads((HERE/'sample_lock.json').read_bytes()),'altered lock')
    audit(path,json.loads((path/'receipt.json').read_bytes()),lock,
          [json.loads(show(r['fixture'])) for r in lock['rows']])
