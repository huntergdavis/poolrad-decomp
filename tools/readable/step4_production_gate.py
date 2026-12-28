#!/usr/bin/env python3
"""Verify production-only object equivalence for exact Git + approved edit pins.

No repository-specific paths, game files, test compilation, or linking. Use
trusted pinned Git objects, independent exported source roots, and reviewed
JSON/TSV inputs. Both production roots are read-only to this program. Use -j4
under a single admitted resource scope when authorized by the operator.
"""
import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor, wait, FIRST_COMPLETED
import csv
from hashlib import sha1,sha256
import importlib.util
import io
import json
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys
import tempfile
import time


def need(x,why):
    if not x: raise ValueError(why)
def sha(x): return sha256(x).hexdigest()
def source(p): return p.startswith('src/') and p.endswith('.c')
def emit(event,**details): print(json.dumps(dict(event=event,**details)),flush=True)
def git(repo,*args): return subprocess.check_output(['git','-C',str(repo),*args])
def read_pin(path,digest):
    raw=path.read_bytes(); need(sha(raw)==digest,f'wrong pin for {path.name}'); return raw

def tracked(tree):
    for p in tree.rglob('*'):
        if p.is_file() or p.is_symlink(): yield p.relative_to(tree).as_posix()

def raw(path, mode):
    if mode==b'120000':
        need(path.is_symlink(),f'expected link at {path}'); return os.fsencode(os.readlink(path))
    need(path.is_file() and not path.is_symlink(),f'expected regular file at {path}')
    need(bool(path.stat().st_mode&0o111)==(mode==b'100755'),f'wrong executable mode at {path}')
    return path.read_bytes()

def archive_check(repo,base,tree,before,after,edits):
    need(git(repo,'rev-parse','--verify',base+'^{tree}').decode().strip()==tree,'previous Git tree mismatch')
    people={}
    for rawentry in git(repo,'ls-tree','-r','-z',base).split(b'\0'):
        if not rawentry: continue
        desc,name=rawentry.split(b'\t',1); mode,kind,oid=desc.split(); p=os.fsdecode(name)
        need(kind==b'blob' and mode in (b'100644',b'100755',b'120000') and p not in people,'unexpected Git entry')
        people[p]=(mode,oid)
    changed={r['before']:r for r in edits if r['before']}
    added={r['after']:r for r in edits if not r['before']}
    need(len(changed)+len(added)==len(edits) and len({r['after'] for r in edits})==len(edits),'nonbijective edit receipt')
    for p,r in added.items():
        need(p not in people and not Path(p).is_absolute() and '..' not in Path(p).parts and
             p.startswith(('tools/readable/step4_', 'docs/re/move_proofs/', '.github/workflows/step4-')) and
             r.get('new_mode') in ('100644','100755') and not r.get('old_sha256'),f'not an approved non-production tool/receipt addition: {p}')
    need(set(changed)<=people.keys() and set(people)==set(tracked(before)),'baseline archive membership mismatch')
    need(set(tracked(after))==(set(people)-set(changed))|{r['after'] for r in edits},'candidate archive membership mismatch')
    remaining=set(); digest=sha256(); original=sha256()
    for p,(m,oid) in sorted(people.items()):
        b=raw(before/p,m)
        packed=b'blob '+str(len(b)).encode()+b'\0'; git_oid=sha1(packed+b).hexdigest().encode()
        need(git_oid==oid,f'baseline blob mismatch: {p}')
        a=changed.get(p); q=a['after'] if a else p; x=raw(after/q,m)
        if a:
            need(sha(b)==a['old_sha256'] and sha(x)==a['new_sha256'],f'candidate receipt mismatch: {q}')
        else: need(x==b,f'unrecorded candidate change: {p}')
        original.update(p.encode()+b'\0'+m+b'\0'+sha(b).encode()+b'\0')
        digest.update(q.encode()+b'\0'+m+b'\0'+sha(x).encode()+b'\0'); remaining.add(q)
    for p,r in sorted(added.items()):
        m=r['new_mode'].encode(); x=raw(after/p,m)
        need(sha(x)==r['new_sha256'],f'tooling addition differs from receipt: {p}')
        digest.update(p.encode()+b'\0'+m+b'\0'+sha(x).encode()+b'\0'); remaining.add(p)
    need(len(remaining)==len(people)+len(added),'nonbijective candidate projection')
    return dict(files=len(people),paired_edit_records=len(changed),tooling_additions=len(added),baseline_content_pin=original.hexdigest(),candidate_content_pin=digest.hexdigest())

def section_model(sc,obj):
    elf=sc.Elf(obj); seen=set()
    for s in elf.sections:
        if s['type'] not in (4,9,19): continue
        need(s['info']<len(elf.sections),'invalid relocation target'); x=elf.sections[s['info']]
        if x['flags']&sc.SHF_ALLOC:
            need(s['type']==sc.SHT_RELA and s['entsize']==24 and s['size']%24==0 and s['info'] not in seen,'unsupported or duplicate relocations')
            seen.add(s['info'])
        else: need(s['type']!=19,'unsupported RELR section')
    return sc.normalise(obj)

def compare(sc,a,b,inverse,old,new):
    def names(x):
        z={s.name for k in ('exports','undefined') for s in x[k]}
        z.update(t[2][4:] for rr in x['relocations'].values() for t in rr if t[2].startswith('sym:'))
        return z
    need(not (names(a)&set(inverse) or names(b)&set(inverse.values())),'old/new symbol namespace collision')
    mapped=dict(b)
    for k in ('exports','undefined'):
        mapped[k]=sorted(s._replace(name=inverse.get(s.name,s.name)) for s in b[k])
    def key(t): return 'sym:'+inverse[t[4:]] if t.startswith('sym:') and t[4:] in inverse else t
    mapped['relocations']={k:[(o,t,key(n),add) for o,t,n,add in rr] for k,rr in b['relocations'].items()}
    return sc.first_difference(a,mapped,str(old),str(new))

def normal_args(cmd,root,p):
    args=list(cmd); f=str(root/p); need(f in args and Path(args[0]).is_absolute(),'profile did not explicitly bind an absolute source and compiler')
    o=args.index('-o')+1; args[o]='$OBJECT'
    return '$CC',*[x.replace(str(root),'$ROOT') if x!=f else '$SOURCE' for x in args[1:]]

def dispatch_plan(plan,cache,before,after,cc):
    expected=set(plan['expected_production_tus']); moves=plan['source_moves']; source_profiles=plan['expected_cmake_routes']
    need(len(expected)==len(plan['expected_production_tus']) and all(map(source,expected)),'invalid expected production TUs')
    syms=plan['symbol_names']; inverse={v:k for k,v in syms.items()}
    need(len(syms)==len(inverse)>0 and not set(inverse)&syms.keys() and all(re.fullmatch(r'[A-Za-z_][A-Za-z0-9_]*',x) for x in (*syms,*inverse)),'invalid exact symbol bijection')
    need(len(set(moves.values()))==len(moves) and set(moves)<=expected and all(source(v) for v in moves.values()),'invalid TU moves')
    rows=[r for r in cache['profiles'] if r['before'] in expected]; routes=sorted([r['before'],r['target'],r['profile']] for r in rows)
    need(routes==source_profiles and len(set(map(tuple,routes)))==len(routes),'missing/extra or repeated CMake production profile')
    schedule=[]; seen=set(); standalone=set()
    for r in rows:
        p,q,k=r['before'],r['after'],r['target']; need(q==moves.get(p,p),f'CMake path mapping changed: {p}')
        left,right=(r['cmd_before'],r['cmd_after']); need(normal_args(left,before,p)==normal_args(right,after,q),f'CMake command profile differs: {p}/{k}')
        need(os.path.samefile(left[0],cc) and os.path.samefile(right[0],cc),'CMake compiler pin differs')
        for opt in ('-O0','-O2'): schedule.append(dict(p=p,q=q,route=k,profile=r['profile'],opt=opt,left=left,right=right))
        seen.add(p)
    for r in plan['standalone_profiles']:
        p=r['source']; q=moves.get(p,p); k=r['route']; need(p in expected and (p,k) not in standalone,'unexpected/duplicate standalone profile'); standalone.add((p,k))
        for root,f,side in [(before,p,'before'),(after,q,'after')]:
            raw=(root/r['script']).read_bytes(); need(sha(raw)==r['script_sha_'+side],f'drift in standalone recipe {k}')
            if r.get('fixture'): need(json.loads((root/r['fixture']).read_bytes())['source']==f,'checker route no longer names source')
            else: need(f.encode() in raw,f'source absent from declared standalone route {k}')
        flags=[x for x in r['flags'] if not re.fullmatch(r'-O(?:[0-3]|[sgz]|fast)?',x)]
        oldopts=[x for x in r['flags'] if x not in flags]
        need(len(oldopts)==1,f'ambiguous optimization in standalone route {k}')
        def command(root,f):
            return [cc,*[('-I'+str(root/x[2:])) if x.startswith('-I') and not x.startswith('-I/') else x for x in flags],'-c',str(root/f),'-o','OUTPUT']
        for opt in dict.fromkeys(('-O0','-O2',oldopts[0])):
            schedule.append(dict(p=p,q=q,route=k,profile=0,opt=opt,left=command(before,p),right=command(after,q)))
        seen.add(p)
    need(seen==expected,'uncovered production source: '+','.join(sorted(expected-seen)))
    count=Counter((v['p'],v['opt']) for v in schedule)
    need(all(count[p,opt] for p in expected for opt in ('-O0','-O2')),'uncovered source/optimization pair')
    # Schedule largest TUs first; deterministic ordering within equal workloads.
    schedule.sort(key=lambda x:(-(before/x['p']).stat().st_size,x['p'],x['route'],x['profile'],x['opt']))
    return schedule,inverse,len(routes),len(standalone)

def comp(cmd,root,p,out,tag,opt):
    need(source(p),'test object schedule forbidden'); obj=out/f'{tag}.o'; dep=out/f'{tag}.d'; args=list(cmd)
    args[args.index('-o')+1]=str(obj); args+=[opt,f'-ffile-prefix-map={root}=.','-MMD','-MF',str(dep)]
    log=out/f'{tag}.log'
    with log.open('x') as f:
        rc=subprocess.run(args,cwd=out,stdout=f,stderr=subprocess.STDOUT,timeout=240).returncode
    need(rc==0 and obj.is_file(),f'compiler exit {rc} in {log}')
    tokens=shlex.split(dep.read_text().replace('\\\n',' ').partition(':')[2]); paths={Path(x).relative_to(root).as_posix() for x in tokens if Path(x).is_relative_to(root)}
    need(p in paths,f'dependency receipt lacks primary source {p}')
    return obj,paths,args

def task(job,sc,out,before,after,inv,moves):
    i,r=job; start=time.monotonic(); keep=False
    with tempfile.TemporaryDirectory(prefix=f'work-{i:04d}-',dir=out) as directory:
        wd=Path(directory)
        x=dict(pair=i,source=r['p'],candidate_source=r['q'],route=r['route'],profile=r['profile'],optimization=r['opt'])
        try:
            a,ad,ac=comp(r['left'],before,r['p'],wd,'before',r['opt']); b,bd,bc=comp(r['right'],after,r['q'],wd,'after',r['opt'])
            left=section_model(sc,a); right=section_model(sc,b); diff=compare(sc,left,right,inv,a,b)
            deps=sorted({moves.get(p,p) for p in ad}^bd)
            if diff is None and deps: diff=f'mapped dependency paths differ: {deps}'
            x.update(result='SAME' if diff is None else 'DIFFERENT',first_difference=diff,
                     object_sha_before=sha(a.read_bytes()),object_sha_after=sha(b.read_bytes()),
                     allocated_section_count=len(left['sections']),relocation_count=sum(map(len,left['relocations'].values())),
                     exports_before=[e.name for e in left['exports']],exports_after=[e.name for e in right['exports']],
                     imports_before=[e.name for e in left['undefined']],imports_after=[e.name for e in right['undefined']],
                     deps_before=sorted(ad),deps_after=sorted(bd),dep_delta=deps)
            # Keep one reproducible successful object pair plus the exact failed pairs.
            keep=diff is not None or i==1
        except (OSError,ValueError,subprocess.TimeoutExpired,sc.ToolError) as e:
            x.update(result='ERROR',first_difference=str(e)); keep=True
        if keep:
            from shutil import copy2
            folder=out/f'proof-{i:04d}'; folder.mkdir()
            for f in sorted(wd.iterdir()): copy2(f,folder/f.name)
            x['objects_and_logs']=folder.name
            if 'ac' in locals() and 'bc' in locals(): x['commands']=[ac,bc]
        x['wall_s']=round(time.monotonic()-start,3)
        return x

def main(a):
    start=time.monotonic(); need(1<=a.jobs<=4,'this runner accepts at most four compiler workers')
    for p in (a.out,a.before,a.after): need(p.is_absolute(),'absolute independent source and output paths required')
    need(a.before!=a.after and not a.out.is_relative_to(a.before) and not a.out.is_relative_to(a.after),'output inside frozen inputs')
    p=json.loads(read_pin(a.plan,a.plan_sha256)); cache=json.loads(read_pin(a.profiles,a.profiles_sha256)); edits=list(csv.DictReader(io.StringIO(read_pin(a.edits,a.edits_sha256).decode(),newline=''),delimiter='\t'))
    a.out.mkdir(mode=0o700); emit('archive_verification_started',base=p['base'],tree=p['base_tree'])
    pin=archive_check(a.repo,p['base'],p['base_tree'],a.before,a.after,edits); emit('archive_verification_passed',**pin)
    schedule,inv,cmake,stand=dispatch_plan(p,cache,a.before,a.after,a.cc); need(len(schedule)==a.expect_pairs,'explicit production pair count mismatch')
    spec=importlib.util.spec_from_file_location('pinned_same_code',a.before/'tools/readable/same_code.py'); sc=importlib.util.module_from_spec(spec); spec.loader.exec_module(sc)
    tool=sc.compiler_identity(a.cc); tool['driver_sha256']=sha(Path(a.cc).read_bytes())
    tool['cc1_sha256']=sha(Path(subprocess.check_output([a.cc,'-print-prog-name=cc1'],text=True).strip()).read_bytes())
    result=dict(files=len(p['expected_production_tus']),pairs=len(schedule),cmake_profiles=cmake,standalone_profiles=stand,threads=a.jobs,base=p['base'],tree=p['base_tree'],compiler=tool,expected_input_sha256=dict(plan=a.plan_sha256,profiles=a.profiles_sha256,edits=a.edits_sha256),**{k:v for k,v in pin.items() if k!='files'}, frozen_tracked_paths=pin['files'])
    (a.out/'inputs.json').write_text(json.dumps(result,indent=2)+'\n')
    emit('scheduled',**result,elapsed_s=round(time.monotonic()-start,3))
    finished=set(); outcomes=Counter(); each=defaultdict(Counter)
    queue=iter(enumerate(schedule,1)); log=a.out/'objects.jsonl'
    with log.open('x',buffering=1) as f, ThreadPoolExecutor(max_workers=a.jobs) as pool:
        def submit():
            item=next(queue,None)
            return pool.submit(task,item,sc,a.out,a.before,a.after,inv,p['source_moves']) if item else None
        futures={q for _ in range(a.jobs) if (q:=submit()) is not None}
        while futures:
            done,futures=wait(futures,return_when=FIRST_COMPLETED)
            for q in done:
                r=q.result(); need(r['pair'] not in finished,'duplicate pair receipt'); finished.add(r['pair']); outcomes[r['result']]+=1; each[r['source']][r['optimization']]+=1
                f.write(json.dumps(r)+'\n'); f.flush()
                if len(finished)%20==0 or r['result']!='SAME' or len(finished)==len(schedule):
                    emit('progress',done=len(finished),total=len(schedule),counts=dict(outcomes),serial=r['pair'],source=r['source'],note=r['first_difference'],elapsed_s=round(time.monotonic()-start,3))
                queued=submit()
                if queued is not None: futures.add(queued)
    need(finished==set(range(1,len(schedule)+1)) and set(each)==set(p['expected_production_tus']),'missing completed production pair records')
    need(all(x['-O0'] and x['-O2'] for x in each.values()),'missing finished optimization profile')
    result.update(results=dict(outcomes),objects_compared=2*(outcomes['SAME']+outcomes['DIFFERENT']),elapsed_s=round(time.monotonic()-start,3),receipt_sha256=sha(log.read_bytes()))
    (a.out/'summary.json').write_text(json.dumps(result,indent=2)+'\n'); emit('finished',**result)
    return int(outcomes['SAME']!=len(schedule))

if __name__=='__main__':
    c=argparse.ArgumentParser(description=__doc__)
    for k in ('repo','before','after','edits','plan','profiles','out'): c.add_argument('--'+k,type=Path,required=True)
    for k in ('edits-sha256','plan-sha256','profiles-sha256'): c.add_argument('--'+k,required=True)
    c.add_argument('--cc',default='/usr/bin/cc'); c.add_argument('-j','--jobs',type=int,required=True); c.add_argument('--expect-pairs',type=int,required=True)
    sys.exit(main(c.parse_args()))
