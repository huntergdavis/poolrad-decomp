"""Reconcile an immutable Pack F receipt without an emulator or second proof."""
import argparse
import json
from pathlib import Path
import re

from sample import BASE, ROOT, SELECTION, TREE, require, selected
from f_bridge import row_key
from projection import FRAMES
from provenance import MODES, check_runtime, filehash
from replay import call_contract


def audit(folder):
    _, rows=selected()
    receipt=json.loads((folder/'receipt.json').read_bytes())
    require((receipt['base'],receipt['tree'],receipt['sample'])==(BASE,TREE,SELECTION),'F receipt identity')
    witness=folder/'witness.jsonl'
    require(filehash(witness)==receipt['witness'],'F witness digest')
    for path,digest in receipt['inputs']['files'].items():
        require(filehash(ROOT/path)==digest,'F tested input drift: '+path)
    products={f'{layer}-{mode}.so' for layer in ('retained','typed') for mode in MODES}
    require(products==set(receipt['products']),'F product coverage')
    for path,digest in receipt['products'].items():
        require(filehash(folder/path)==digest,'F tested product drift: '+path)
        require([path,digest] in receipt['runtime_before']['mapped'],'F product not mapped')
    check_runtime(receipt['runtime_before'],receipt['runtime_after'])
    totals=dict(cases=0,returns=0,stops=0,helpers=0,pending=0)
    passes={m:dict(returns=0,stops=0,refusals=0) for m in MODES}
    with witness.open() as f:
        for row,summary in zip(rows,receipt['rows'],strict=True):
            require(row['id']==summary['id'],'F row order')
            frame=FRAMES[row_key(row['id'])][0]
            calls=call_contract(row)
            hits=dict.fromkeys(totals,0)
            modes={m:dict.fromkeys(passes[m],0) for m in MODES}
            problems=[]
            for i,case in enumerate(row['cases'],1):
                record=json.loads(next(f))
                stop=case['stop']
                require((record['id'],record['index'],record['seed'],record['stop'])==
                        (row['id'],i,case['seed'],stop),'F witness key')
                error=record.get('error')
                if error and error.startswith('original:'):
                    problems.append([i,error]); continue
                group='stops' if stop is not None else 'returns'
                hits['cases']+=1
                hits[group]+=1
                helpers=record['helpers']
                require(stop is None or len(helpers)==stop,'F witness stop ordinal')
                intervals=[]
                for h in helpers:
                    require(calls.get((h['seg'],h['off']))==h['pop'],'F witness cleanup')
                    require(0<=h['sp']<=65535 and h['pop']<=h['words']*2<=512 and
                            re.fullmatch('[a-f0-9]{64}',h['word_sha256']),'F witness pending shape')
                    intervals.append((h['sp']+4+h['words']*2+frame)&65535)
                    hits['helpers']+=1
                    hits['pending']+=h['words']
                require(len(set(intervals))<=1,'F witness frame not invariant')
                if error:
                    problems.append([i,error]); continue
                comparisons=record['comparisons']
                require(set(comparisons)==set(MODES),'F witness mode keys')
                for m,result in comparisons.items():
                    if result==dict(retained_original=True,typed_status=2 if stop else 0,
                                    typed_original=None,typed_retained=None):
                        modes[m][group]+=1
                    else:
                        problems.append([i,m,result])
                        modes[m]['refusals']+=int(result['typed_status']==1)
            require(all(summary[k]==hits[k] for k in totals) and problems==summary['issues'] and
                    modes==summary['pass_counts'],'F witness summary mismatch')
            for k in totals:
                totals[k]+=hits[k]
            for m in MODES:
                for k in passes[m]:
                    passes[m][k]+=modes[m][k]
        require(next(f,None) is None,'extra F witness case')
    require((totals,passes)==(receipt['totals'],receipt['pass_counts']),'F receipt totals')
    print('F witness keys, comparisons, discrepancy records and products read back',totals,passes)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder',type=Path)
    folder=parser.parse_args().folder.resolve()
    require(folder.is_relative_to((ROOT/'resources').resolve()),'private F receipt required')
    audit(folder)
