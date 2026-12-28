#!/usr/bin/env python3
"""Apply an approved Step 4 rename-only manifest in a fresh private source export.

Public-safe: project-relative locators, no private workflow paths or oracle data.
The caller must supply independent roots exported from the pinned tree and retain
before/after hash receipts. Never run this tool in a Git checkout.
"""
import argparse
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time

REG='docs/re/readable_c.csv'; NAMES='docs/readable/names.csv'; UNKNOWN='docs/re/unknown_names.csv'; AP='docs/re/aperture_observability.csv'
TOKEN=re.compile(rb'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|([A-Za-z_][A-Za-z0-9_]*)',re.S)
MD=re.compile(r'docs/re/READABLE_BATCH_[0-9]+\.md\Z')


def need(value,why):
    if not value: raise ValueError(why)
def sha(b): return sha256(b).hexdigest()
def csvrows(b,sep=','): return list(csv.DictReader(io.StringIO(b.decode(),newline=''),delimiter=sep,strict=True))
def by_id(rows):
    d={r['id']:r for r in rows}; need(len(d)==len(rows),'duplicated IDs'); return d

def tsv(p,rr):
    if rr:
        with p.open('x',newline='') as f:
            w=csv.DictWriter(f,list(rr[0]),delimiter='\t',lineterminator='\n'); w.writeheader(); w.writerows(rr)

def csvcells(raw, conversions):
    # Preserve the exact bytes of all CSV fields except declared matching cells.
    # csv.reader line_num handles quoted multi-line witnesses without modification.
    text=raw.decode(); lines=io.StringIO(text,newline='').readlines(); rd=csv.reader(io.StringIO(text,newline=''),strict=True)
    hdr=next(rd); pos=rd.line_num; out=lines[:pos]; index={hdr.index(k):v for k,v in conversions.items()}
    fld=re.compile(r'"(?:[^"]|"")*"|[^,\r\n]*'); n=Counter()
    for row in rd:
        block=''.join(lines[pos:rd.line_num]); pos=rd.line_num
        need(len(row)==len(hdr),'invalid CSV row width')
        if not any(row[i] in m for i,m in index.items()): out.append(block); continue
        cursor=0; words=[]
        for i,old in enumerate(row):
            t=fld.match(block,cursor); need(t is not None,'CSV field boundary'); token=t[0]; cursor=t.end()
            if i in index and old in index[i]:
                need(token in (old,f'"{old}"'),'not an exact typed locator cell'); new=index[i][old]; n[hdr[i]]+=1
                token=f'"{new}"' if token.startswith('"') else new
            words.append(token)
            if i!=len(row)-1:
                need(block[cursor:cursor+1]==',','incorrect CSV separator'); words.append(','); cursor+=1
        need(block[cursor:] in ('','\r\n','\n','\r'),'incorrect CSV record tail'); words.append(block[cursor:]); out.append(''.join(words))
    need(pos==len(lines),'unconsumed CSV records'); result=''.join(out).encode()
    old,new=csvrows(raw),csvrows(result)
    need(len(old)==len(new) and all(dict(x,**{k:m.get(x[k],x[k]) for k,m in conversions.items()})==y for x,y in zip(old,new)), 'unrelated CSV data changed')
    return result,n

def regexp(values,pre=b'',post=b''):
    return re.compile(pre+b'(?:'+b'|'.join(re.escape(x.encode()) for x in sorted(values,key=lambda x:(-len(x),x)))+b')'+post)

def actual_paths(root): return {p.relative_to(root).as_posix() for p in root.rglob('*') if p.is_file() or p.is_symlink()}

def make_plan(a):
    cohort=csvrows(a.selection.read_bytes(),'\t'); before=a.before.resolve(); pin=a.pin
    v=json.loads(pin.read_text()); need(v['selected']==len(cohort) and v['commit']==a.base and v['tree']==a.tree,'selection does not bind the supplied exact pin')
    result=[]
    for r in cohort:
        need(r['eligibility']=='selected' and r['disposition'] in ('outside-older-queue','SUPPORT'),'uncleared row in apply input')
        result.append(dict(id=r['id'],old=r['old_path'],new=r['draft_path'],old_symbol=r['old_symbol'],new_symbol=r['draft_symbol'],old_sha256=r['source_sha256'],fixture=r['fixture'],proof=r['proof_document'],whole_tu_rows=int(r['whole_tu_rows'])))
    plan=dict(schema=1,base=a.base,base_tree=a.tree,catalogue_sha256=v['catalogue_sha256'],ledger_sha256=v['ledger_sha256'],map_header_sha256=v['current_map_header_sha256'],expected_cases=v['planned_cases'],moves=result,selection_sha256=sha(a.selection.read_bytes()),disposition_sha256=v['disposition_sha256'])
    approval=a.selection.with_name('approval.json')
    if approval.is_file():
        gate=json.loads(approval.read_bytes()); observed=sha(''.join(r['id']+'\n' for r in result).encode())
        need((gate['ordered_id_lf_sha256'],gate['approved_ids'],gate['approved_tus'])==(observed,len(result),len({r['old'] for r in result})),'approved order or counts disagree with plan')
        plan.update(approval=gate)
    need(sha((before/NAMES).read_bytes())==plan['catalogue_sha256'],'candidate uses another catalogue')
    with a.out.open('x') as f: json.dump(plan,f,indent=2); f.write('\n')


def apply(a):
    t=time.monotonic(); b=a.before.resolve(); after=a.after.resolve(); receipts=a.receipts.resolve()
    need(b!=after and not (b/'.git').exists() and not (after/'.git').exists() and not receipts.is_relative_to(b) and not receipts.is_relative_to(after),'independent non-Git live roots required')
    blob=a.plan.read_bytes(); need(sha(blob)==a.plan_sha256,'approved move manifest digest mismatch'); p=json.loads(blob)
    expected=by_id(p['moves']); files={r['old']:r['new'] for r in expected.values()}; syms={r['old_symbol']:r['new_symbol'] for r in expected.values()}; case={r['fixture']:r for r in expected.values() if r['fixture']}; aliases={Path(x).name:Path(y).name for x,y in files.items()}
    need(p['schema']==1 and len(syms)==len(expected)>0 and len(case)==sum(bool(r['fixture']) for r in expected.values()),'malformed batch move plan')
    by_file=defaultdict(list)
    for rid,r in expected.items():
        need(files[r['old']]==r['new'],'attempt to split one original TU')
        by_file[r['old']].append(r)
    membership=defaultdict(set)
    for r in csvrows((b/REG).read_bytes()): membership[r['credited_file']].add(r['id'])
    for f,group in by_file.items():
        need(membership[f]=={r['id'] for r in group} and all(r.get('whole_tu_rows',1)==len(group) for r in group),'TU is missing a cleared co-entry: '+f)
    need(len({x.casefold() for x in files.values()})==len(files) and len(set(syms.values()))==len(syms) and not set(syms)&set(syms.values()),'nonbijective file/symbol mapping')
    for r in expected.values():
        need(r['old'].startswith('src/recovered/') and r['new'].startswith('src/game/spells/') and '..' not in Path(r['new']).parts,'invalid spells source path')
        need(re.fullmatch(r'[A-Za-z_]\w*',r['old_symbol']) and re.fullmatch(r'[A-Za-z_]\w*',r['new_symbol']),'invalid C symbol')
        need(sha((b/r['old']).read_bytes())==r['old_sha256'],'source blob changed: '+r['id'])
        need((b/r['proof']).is_file(),'missing proof document: '+r['id'])
    known=actual_paths(b); need(actual_paths(after)==known,'candidate archive not pristine')
    need(not known&set(files.values()),'destination already exists')
    need(sha((b/NAMES).read_bytes())==p['catalogue_sha256'] and sha((b/REG).read_bytes())==p['ledger_sha256'] and sha((b/'src/game/map/internal.h').read_bytes())==p['map_header_sha256'],'pinned project source metadata drift')
    pp=regexp(files); sp=regexp(syms,rb'(?<![A-Za-z0-9_])',rb'(?![A-Za-z0-9_])')
    changed_basenames={old for old,new in aliases.items() if old!=new}
    basem=regexp(changed_basenames,rb'(?<![A-Za-z0-9_./-])',rb'(?![A-Za-z0-9_.-])') if changed_basenames else re.compile(rb'(?!)')
    needle=tuple(x.encode() for x in (*aliases,*syms)); wanted=tuple(x.encode() for x in syms.values())
    newnames=set(wanted); definitions=Counter(); adr=[]; hist=[]; prepared={}; audit=[]; case_count=0; quote_locs=0
    for f in sorted(known):
        if (b/f).is_symlink():
            need((after/f).is_symlink() and (b/f).readlink()==(after/f).readlink(),'unrelated symlink drift: '+f); continue
        old=(b/f).read_bytes(); need(old==(after/f).read_bytes(),'candidate must start from exact baseline: '+f)
        if b'\0' in old: continue
        new=old; why=''; dest=files.get(f,f); c=f.endswith(('.c','.h','.inc','.S','.cpp','.hpp'))
        if c and any(s in old for s in wanted):
            need(not any(x[1] in newnames for x in TOKEN.finditer(old)),f'existing C namespace collision in {f}')
        if f not in (REG,NAMES,UNKNOWN,AP) and not any(h in old for h in needle): continue
        if f in case:
            r=case[f]; x=json.loads(old); need((x['id'],x['source'],x['symbol'])==(r['id'],r['old'],r['old_symbol']),'wrong manifest binding: '+f)
            new=old
            for key,s in [('source',r['new']),('symbol',r['new_symbol'])]:
                before=json.dumps(x[key]).encode(); need(new.count(before)==1,f'non-unique manifest {key}: {f}'); new=new.replace(before,json.dumps(s).encode())
            case_count+=len(x['cases']); x.update(source=r['new'],symbol=r['new_symbol']); need(json.loads(new)==x,f'fixture payload changed: {f}'); why='two exact manifest binding fields'
        elif f==REG:
            new,n=csvcells(old,{'credited_file':files,'credited_symbol':syms})
            x=by_id(csvrows(old)); y=by_id(csvrows(new)); need(len(x)==len(y)==771 and sum('A-LIMITED' in r['basis'] for r in x.values())==33,'ledger identity/limits drift')
            need(y=={k:dict(r,credited_file=expected[k]['new'],credited_symbol=expected[k]['new_symbol']) if k in expected else r for k,r in x.items()},'changed non-selected ledger fields')
            need(n['credited_file']==n['credited_symbol']==len(expected),'ledger changed too few bindings'); why='exact selected stable ledger bindings'
        elif f==NAMES:
            new,n=csvcells(old,{'source':files,'source2':files}); quote_locs=sum(n.values()); why='catalogue source cells only; witness quotes and notes unchanged'
        elif f==AP:
            new,n=csvcells(old,{'model':aliases}); need(n['model']==len(files),'observability model registry mismatch'); why='model basenames only'
        elif f==UNKNOWN: continue
        elif f=='CMakeLists.txt':
            new,n=pp.subn(lambda m:files[m[0].decode()].encode(),old); need(n==len(files),'not exactly one production build locator for each move'); why='CMake source binding'
        elif MD.fullmatch(f):
            new=pp.sub(lambda m:files[m[0].decode()].encode(),old); why='current linked source locations'
        elif c:
            def replace(m):
                q=m[0]
                if m[1] is not None and m[1].decode() in syms:
                    z=m[1].decode(); definitions[f,z]+=1; return syms[z].encode()
                if q.startswith((b'/*',b'//')) and q.startswith(b'/* SUPERSEDED'):
                    return basem.sub(lambda hit:files[next(k for k in files if Path(k).name==hit[0].decode())].encode(),q)
                return q
            new=TOKEN.sub(replace,old); why='exact C identifier or supersession locator only'
            if f in by_file:
                group=by_file[f]; stable=[r['id'].encode() for r in sorted(group,key=lambda r:r['id'])]; head=b' '.join(new.splitlines()[:8]); missing=[x for x in stable if x not in head]
                if missing:
                    need(new.startswith(b'/* ') and b'\n' in new,'missing safe original address-comment anchor '+f)
                    if len(group)>1: new=b'/* Stable Step 4 IDs: '+b', '.join(stable)+b'. */ '+new
                    else:
                        start,rest=new.split(b'\n',1); new=start.replace(b'/* ',b'/* '+stable[0]+b': ',1)+b'\n'+rest
                    adr.extend(x.decode() for x in missing)
                need(len(re.findall(rb'\n',new))==len(re.findall(rb'\n',old)),'C source line positions changed')
                for r in group: need(definitions[f,r['old_symbol']]>=1,'missing exact selected binding in body source: '+r['id'])
        if new!=old or dest!=f:
            need(not(f.startswith(('src/game/map/','tests/game/map/')) or f=='docs/re/MAP_LOADER_BASH.md'),'protected #2474 map companion edited')
            prepared[dest]=new; audit.append(dict(before=f,after=dest,why=why,old_sha256=sha(old),new_sha256=sha(new),new_mode='100755' if (b/f).stat().st_mode&0o111 else '100644'))
        rs=sp.findall(new); rp=pp.findall(new); rb=basem.findall(new)
        if rs or rp or rb:
            allowed=(f==NAMES and not rs) or (f.startswith('docs/re/') and f.endswith('.md') and new==old and not any(re.search(rb'\]\([^\n)]*'+re.escape(z)+rb'[^\n)]*\)',new) for z in (*rp,*rb)))
            need(allowed,f'unclassified remaining binding {f}: {rs} {rp} {rb}')
            hist.append(dict(file=f,old_symbols=';'.join(sorted(set(x.decode() for x in rs))),old_sources=';'.join(sorted(set(x.decode() for x in rp))),old_basenames=';'.join(sorted(set(x.decode() for x in rb))),original_blob_sha256=sha(old)))
    need(case_count==p['expected_cases'],'case membership changed')
    for old,new in files.items(): need(new in prepared,'missing prepared source '+new)
    if a.tooling:
        for fp in sorted(a.tooling.resolve().rglob('*')):
            if not fp.is_file(): continue
            f=fp.relative_to(a.tooling.resolve()).as_posix()
            need(f not in known and f not in prepared and f.startswith(('tools/readable/step4_', 'docs/re/move_proofs/')),f'tooling not whitelisted: {f}')
            q=fp.read_bytes(); prepared[f]=q; audit.append(dict(before='',after=f,why='public-safe in-batch proof tooling',old_sha256='',new_sha256=sha(q),new_mode='100644'))
    receipts.mkdir(mode=0o700)
    for f,x in prepared.items():
        (after/f).parent.mkdir(parents=True,exist_ok=True); (after/f).write_bytes(x)
    for f in files: (after/f).unlink()
    sc=[sys.executable,'-B',str(after/'tools/readable/unknown_names.py')]
    subprocess.run(sc+['--check','--root',str(b)],check=True); subprocess.run(sc+['--write','--root',str(after)],check=True)
    x=(b/UNKNOWN).read_bytes(); y=(after/UNKNOWN).read_bytes()
    def cc(rows): return Counter(tuple(r.items()) for r in rows)
    need(cc(dict(r,file=files.get(r['file'],r['file'])) for r in csvrows(x))==cc(csvrows(y)),'UNKNOWN addresses, units, lines, observations, guesses or limits changed')
    audit.append(dict(before=UNKNOWN,after=UNKNOWN,why='regenerated UNKNOWN locators only',old_sha256=sha(x),new_sha256=sha(y),new_mode='100644'))
    changed={f for f in known if not (b/f).is_symlink() and (not (after/f).is_file() or (after/f).read_bytes()!=(b/f).read_bytes())}
    need(changed=={r['before'] for r in audit if r['before']},'unplanned tracked changes')
    need(actual_paths(after)==(known-set(files))|set(files.values())|{r['after'] for r in audit if not r['before']},'unexpected inserted paths')
    tsv(receipts/'edits.tsv',audit); tsv(receipts/'historical-bindings.tsv',hist)
    s=dict(base=p['base'],tree=p['base_tree'],plan_sha256=sha(blob),moved=len(files),renamed=len(syms),baseline_paths=len(known),paired_edits=sum(bool(r['before']) for r in audit),audit_rows=len(audit),
           changed_c=sum(r['before'].endswith('.c') for r in audit),changed_headers=sum(r['before'].endswith('.h') for r in audit),
           c_test_rebindings=sum(n for (path,_),n in definitions.items() if path.startswith('tests/')),case_manifests=len(case),case_payloads=case_count,
           catalogue_locations=quote_locs,unknown_observations=len(csvrows(y)),unknown_locations=sum(r['file'] in files for r in csvrows(x)),
           explicit_address_comment_added=adr,retained_history_files=len(hist),tooling_additions=sum(not r['before'] for r in audit),full_compile='NOT RUN awaiting final selection',wall_s=round(time.monotonic()-t,3))
    (receipts/'summary.json').write_text(json.dumps(s,indent=2)+'\n'); print(json.dumps(s,indent=2),flush=True)

if __name__=='__main__':
    q=argparse.ArgumentParser(description=__doc__); modes=q.add_subparsers(dest='mode',required=True)
    x=modes.add_parser('plan')
    for k in ('selection','pin','before','out'): x.add_argument('--'+k,type=Path,required=True)
    x.add_argument('--base',required=True); x.add_argument('--tree',required=True)
    y=modes.add_parser('apply')
    for k in ('before','after','plan','receipts'): y.add_argument('--'+k,type=Path,required=True)
    y.add_argument('--plan-sha256',required=True); y.add_argument('--tooling',type=Path)
    a=q.parse_args(); (make_plan if a.mode=='plan' else apply)(a)
