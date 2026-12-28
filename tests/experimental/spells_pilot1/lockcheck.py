"""Fail-closed result gates for the ten registered #2476 pilot rows."""
import json
import re

from mutations import ROWS as MUTATION_ROWS

# Locked case count, explicit stops, exact returning-only start count, helper events.
EXPECTED = {
    'OVL_0038_0400':(38,1,59,11), 'OVL_0038_0775':(44,4,40,150),
    'OVL_0038_0C4B':(43,2,37,37), 'OVL_0038_12FB':(43,3,29,104),
    'OVL_0038_1490':(11,1,36,5), 'OVL_0038_28BF':(43,3,27,126),
    'OVL_0086_14C7':(44,4,37,170), 'OVL_0086_2892':(42,2,20,83),
    'OVL_0086_2E02':(43,3,32,62), 'OVL_0086_2EE5':(45,5,46,201),
}
PASS=('typed_retained_pass','typed_original_pass','retained_original_exact_pass','projection_pass')
STOP=('locked_stops','typed_stops','retained_stops','original_stops')
ZERO=('unresolved','typed_fail','original_fail')


def require_fields(row, want):
    for key,value in want.items():
        if key not in row or type(row[key]) is not type(value) or row[key]!=value:
            raise ValueError(f'{want["id"]}: lock check failed for {key}')


def reference_fields(rid):
    cases,stops,starts,_=EXPECTED[rid]
    return dict(id=rid,checked=cases,original='available',retained_original_exact_pass=cases,
                locked_stops=stops,original_stops=stops,retained_stops=stops,original_fail=0,
                expected_starts=starts,returning_starts=starts,returning_starts_exact=True,stopped_starts_in_body=True)


def check_row(row,rid):
    cases,stops,_,events=EXPECTED[rid]
    want=reference_fields(rid)
    want.update(dict(helper_events=events,details=[],all_helpers_seen=True,mutation=None,predicted_rejections=[]))
    want.update(dict.fromkeys(PASS,cases))
    want.update(dict.fromkeys(STOP,stops))
    want.update(dict.fromkeys(ZERO,0))
    require_fields(row,want)
    if row['projection']['boundaries']!=cases+events:
        raise ValueError(f'{rid}: missing projection boundaries')


def check_mutation(row, mutation):
    rid=MUTATION_ROWS[mutation]
    want=reference_fields(rid)
    require_fields(row,want)
    if row['mutation']!=mutation:
        raise ValueError('wrong mutation result')
    cases=want['checked']
    predicted=row['predicted_rejections']
    if not predicted or predicted!=sorted(set(predicted)) or any(type(i) is not int or not 0<=i<cases for i in predicted):
        raise ValueError('invalid or missing mutation witnesses')
    rejects={i:set() for i in predicted}
    for i,reason in row['details']:
        if i not in rejects:
            raise ValueError('mutation failed an unpredicted case')
        rejects[i].add(reason)
    reasons={'subject':{'attachment subject differs from staged typed binding'},
             'dirty':{'dirty byte outside declared write lease'}}
    if mutation=='late':
        for v in rejects.values():
            if not (len(v)==3 and any(s.startswith('original:logical helper or pending argument ') for s in v)
                    and any(s.startswith('retained:logical helper or pending argument ') for s in v)
                    and any(s.startswith('projection:helper ') and s.endswith(': pending value differs') for s in v)):
                raise ValueError('late-byte mutation lacks both backend and projection witnesses')
    elif any(v!=reasons[mutation] for v in rejects.values()):
        raise ValueError('unexpected or missing adapter refusal')
    n=len(predicted)
    for key,value in dict(typed_retained_pass=cases-n,typed_original_pass=cases-n,projection_pass=cases-n,
                          unresolved=0 if mutation=='late' else n,typed_fail=n if mutation=='late' else 0).items():
        if row[key]!=value:
            raise ValueError(f'mutation {key} differs from predicted witnesses')
    return n


def worker_record(path, name, exit_code):
    stem=path/name
    if stem.with_suffix('.exit').read_text().strip()!=str(exit_code):
        raise ValueError(f'{name}: unexpected worker exit')
    pattern=rf'wall_seconds=\d+\.\d+ exit={exit_code}'
    if not re.fullmatch(pattern,stem.with_suffix('.time').read_text().strip()):
        raise ValueError(f'{name}: no matching worker timing')
    if stem.with_suffix('.stderr').stat().st_size:
        raise ValueError(f'{name}: unexpected worker stderr')
    raw=stem.with_suffix('.jsonl').read_bytes()
    if stem.with_suffix('.stdout').read_bytes()!=raw:
        raise ValueError(f'{name}: result and stdout differ')
    return json.loads(raw)


def check_matrix(path):
    if {p.name for p in path.glob('*.jsonl')}!={rid+'.jsonl' for rid in EXPECTED}:
        raise ValueError('matrix worker IDs differ from locked selection')
    rows=[]
    for rid in sorted(EXPECTED):
        row=worker_record(path,rid,0)
        check_row(row,rid)
        rows.append(row)
    keys=('checked','returning_starts','helper_events','ds_eq_ss',*PASS,*STOP,*ZERO)
    stats=('boundaries','words','bytes','high_diff','private_diff','read_abi')
    audit={k:sum(r['projection'][k] for r in rows) for k in stats}
    audit['max_mask']=max(r['projection']['max_mask'] for r in rows)
    if audit!=dict(boundaries=1345,words=3128,bytes=1914,high_diff=2377,private_diff=24,read_abi=84,max_mask=24):
        raise ValueError('aggregate ABI projection audit differs from the locked contract')
    return {'rows':rows,'totals':{k:sum(r[k] for r in rows) for k in keys},'projection':audit}
