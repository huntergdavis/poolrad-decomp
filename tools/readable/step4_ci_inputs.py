#!/usr/bin/env python3
"""Prepare and optionally run one production move proof for explicitly approved Git pins.

Intended to be committed WITH the first move batch. This tool never runs game
media or compares test object files. Run on a trusted CI ref with a reviewed
production coverage plan, exact candidate tree, and allowlisted artifact paths.
"""
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
import argparse
import csv
import json
import re
import shlex
import subprocess
import sys

INC=re.compile(rb'^[ \t]*#[ \t]*include[ \t]*[<"]([^">\n]+)[">]',re.M)
MACRO=re.compile(rb'^[ \t]*#[ \t]*include[ \t]+[^<" \t\r\n]',re.M)


def h(x): return sha256(x).hexdigest()
def need(ok,m):
    if not ok: raise ValueError(m)
def source(f): return f.startswith('src/') and f.endswith('.c')
def git(repo,*args): return subprocess.check_output(['git','-C',str(repo),*args])
def mode_entries(repo,ref):
    out={}
    for e in git(repo,'ls-tree','-r','-z',ref).split(b'\0'):
        if not e: continue
        a,p=e.split(b'\t',1); mode,kind,oid=a.decode('ascii').split()
        need(kind=='blob','unexpected non-blob Git entry'); out[p.decode()]=(mode,oid)
    return out

def export(repo,ref,root):
    root.mkdir()
    with subprocess.Popen(['git','-C',str(repo),'archive','--format=tar',ref],stdout=subprocess.PIPE) as p:
        try: subprocess.run(['tar','-x','-C',str(root)],stdin=p.stdout,check=True)
        finally: p.stdout.close()
        need(p.wait()==0,f'git archive failed: {ref}')

def graph(root,paths,headers,direct):
    eligible={p for p in paths if p.endswith(('.c','.h','.inc','.inl','.hpp'))}; units=defaultdict(set); reverse=defaultdict(set)
    for p in eligible:
        if p.endswith('.c'): continue
        units[Path(p).name].add(p)
        for prefix in ('include/','src/recovered/','src/game/'):
            if p.startswith(prefix): units[p.removeprefix(prefix)].add(p)
    for p in sorted(eligible):
        b=(root/p).read_bytes(); need(not MACRO.search(b),f'computed include needs reviewed source closure: {p}')
        for m in INC.finditer(b):
            alias=m[1].decode('ascii'); local=(Path(p).parent/alias).as_posix()
            for k in ({local} if local in eligible else units.get(alias,())): reverse[k].add(p)
    pending=list(headers); seen=set(pending)
    while pending:
        for p in reverse.get(pending.pop(),()):
            if p not in seen: seen.add(p); pending.append(p)
    return {p for p in seen|direct if source(p)}

def build_profiles(root,out,cc):
    with out.with_suffix('.configure.log').open('x') as f:
        subprocess.run(['cmake','-S',str(root),'-B',str(out),f'-DCMAKE_C_COMPILER={cc}','-DBUILD_TESTING=ON','-DCMAKE_EXPORT_COMPILE_COMMANDS=ON'],stdout=f,stderr=subprocess.STDOUT,check=True)
    raw=(out/'compile_commands.json').read_bytes(); entries=defaultdict(list)
    for row in json.loads(raw):
        rel=Path(row['file']).relative_to(root).as_posix()
        if not source(rel): continue
        cmd=list(row.get('arguments') or shlex.split(row['command'])); target=Path(cmd[cmd.index('-o')+1]).parts[1]
        entries[(rel,target)].append(cmd)
    return h(raw),entries

def blob(root,p,mode):
    if mode=='120000': return str((root/p).readlink()).encode()
    return (root/p).read_bytes()

def main(a):
    for v in (a.base,a.base_tree,a.head,a.head_tree): need(re.fullmatch('[0-9a-f]{40}',v),'exact SHA inputs required')
    need(a.base!=a.head,'same previous and candidate commit')
    for x,t in [(a.base,a.base_tree),(a.head,a.head_tree)]: need(git(a.repo,'rev-parse','--verify',x+'^{tree}').decode().strip()==t,f'wrong tree for {x}')
    need(subprocess.run(['git','-C',str(a.repo),'merge-base','--is-ancestor',a.base,a.head]).returncode==0,'previous pin is not ancestor of candidate')
    raw=a.plan.read_bytes(); need(h(raw)==a.plan_sha256,'approval plan hash mismatch'); plan=json.loads(raw)
    need((plan['base'],plan['base_tree'])==(a.base,a.base_tree),'wrong previous pin in approved declared plan')
    out=a.out.resolve(); out.mkdir(); before=out/'before'; after=out/'after'; export(a.repo,a.base,before); export(a.repo,a.head,after)
    old_paths=mode_entries(a.repo,a.base); new_paths=mode_entries(a.repo,a.head); moves=plan['source_moves']; inv={v:k for k,v in moves.items()}
    need(len(inv)==len(moves) and all(source(x) and source(y) for x,y in moves.items()),'invalid production source moves')
    direct=set(plan['expected_changed_src']); headers=set(plan['changed_headers']); expected=set(plan['expected_production_tus'])
    diff=set(git(a.repo,'diff','--no-renames','--name-only','-z',a.base,a.head).decode().strip('\0').split('\0'))
    need({p for p in diff if source(p)}==direct|set(moves.values()),'candidate changes production sources outside reviewed manifest')
    need({p for p in diff if p.endswith(('.h','.inc','.inl','.hpp'))}==headers,'candidate changes headers outside reviewed manifest')
    left=graph(before,old_paths,headers,direct); right=graph(after,new_paths,headers,{moves.get(p,p) for p in direct})
    need(left==expected and {inv.get(p,p) for p in right}==expected,'actual production include closure differs from expected')
    forbidden=set(old_paths)-set(new_paths)-set(moves)
    need(not forbidden,f'extra unpaired deletions: {sorted(forbidden)}')
    added=set(new_paths)-set(old_paths)-set(inv)
    need(all(p.startswith(('tools/readable/step4_', 'docs/re/move_proofs/', '.github/workflows/step4-')) for p in added),'unexpected non-move additions')
    edits=out/'edits.tsv'
    with edits.open('x',newline='') as f:
        w=csv.writer(f,delimiter='\t',lineterminator='\n'); w.writerow(('before','after','old_sha256','new_sha256','new_mode'))
        for p in sorted(old_paths):
            q=moves.get(p,p); m,oid=old_paths[p]; n,nid=new_paths[q]
            need(m==n,f'changed file mode: {p}')
            if (p,oid)!=(q,nid): w.writerow((p,q,h(blob(before,p,m)),h(blob(after,q,n)),n))
        for p in sorted(added):
            m,_=new_paths[p]; w.writerow(('',p,'',h(blob(after,p,m)),m))
    pleft,l=build_profiles(before,out/'before-build',a.cc); pright,r=build_profiles(after,out/'after-build',a.cc)
    profiles=[]; keys=sorted([p,target,i] for (p,target),rr in l.items() if p in expected for i in range(len(rr)))
    need(keys==plan['expected_cmake_routes'],'actual CMake production profile set differs from plan')
    need({(inv.get(q,q),target,len(v)) for (q,target),v in r.items() if inv.get(q,q) in expected}==
         {(p,target,len(v)) for (p,target),v in l.items() if p in expected},'candidate CMake profile set differs')
    for p,target,i in keys:
        q=moves.get(p,p)
        profiles.append(dict(before=p,after=q,target=target,profile=i,cmd_before=l[p,target][i],cmd_after=r[q,target][i]))
    cache=out/'profiles.json'; cache.write_text(json.dumps(dict(input_db_sha256=[pleft,pright],profiles=profiles),indent=2)+'\n')
    meta=dict(base=a.base,base_tree=a.base_tree,head=a.head,head_tree=a.head_tree,sha_plan=a.plan_sha256,
              sha_edits=h(edits.read_bytes()),sha_profiles=h(cache.read_bytes()),production_tus=len(expected),cmake_profiles=len(keys),
              reviewed_standalone_profiles=len(plan['standalone_profiles']),objects_tested=0)
    (out/'prepared.json').write_text(json.dumps(meta,indent=2)+'\n'); print(json.dumps(meta),flush=True)
    if a.run:
        gate=Path(__file__).with_name('step4_production_gate.py')
        subprocess.run([sys.executable,'-Bu',str(gate),'--repo',str(a.repo),'--before',str(before),'--after',str(after),
                        '--edits',str(edits),'--edits-sha256',meta['sha_edits'],'--plan',str(a.plan),'--plan-sha256',a.plan_sha256,
                        '--profiles',str(cache),'--profiles-sha256',meta['sha_profiles'],'--out',str(out/'receipt'),
                        '--expect-pairs',str(a.expect_pairs),'--cc',a.cc,'-j',str(a.jobs)],check=True)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('repo','plan','out'): p.add_argument('--'+k,type=Path,required=True)
    for k in ('base','base-tree','head','head-tree','plan-sha256'): p.add_argument('--'+k,required=True)
    p.add_argument('--cc',default='/usr/bin/cc'); p.add_argument('-j','--jobs',type=int,default=4); p.add_argument('--expect-pairs',type=int,required=True)
    p.add_argument('--run',action='store_true'); main(p.parse_args())
