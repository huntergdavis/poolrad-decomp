#!/usr/bin/env python3
"""Inventory of the C interfaces of the strict-credited routines and of the calls they make (docs/integration/CALLS.md).

Reads only tracked text: docs/re/strict_full_c_addresses.csv (the credited IDs), docs/re/credit_evidence_kind.csv (which
checker credits each ID), docs/re/overlay_function_ledger.csv (overlay stub slots and per-function call counts measured from
the original by an earlier tool), the backlog/census CSVs (the 771 named routines), and the headers and sources under
include/ and src/recovered. It needs no game media and prints counts only. It changes nothing.

Interfaces, per credited ID:
  DOS16  pr_dos16_handler in include/poolrad/recovered/dos16_handlers.h (machine = 1 MiB RAM + 14-word cpu + call callback)
  VM     pr_vm_body_* (pr_vm with pr_bus; calls go through pr_vm_call_far/near/far_ptr and the pr_vm registry)
  RAW    any other declared pr_* entry whose parameters include a pointer to a *_cpu struct (private register struct)
  SEM    any other declared pr_* entry (typed C arguments, no register state)

The "credited interface" is the one the crediting checker exercises: check_dos16_handlers.py -> DOS16, batch*_vm_* -> VM,
anything else -> the RAW or SEM entry found for the ID.

Usage: tools/integration/calls_inventory.py [--tsv OUT] [--json]"""
import argparse
import collections
import csv
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RE_DIR = ROOT / 'docs/re'
CANON = ['ax', 'bx', 'cx', 'dx', 'si', 'di', 'bp', 'sp', 'cs', 'ip', 'ds', 'es', 'ss', 'flags']
# Library segments the 771 exclude (docs/re/FUNCTION_CEILING_CENSUS.md, "The library tier is excluded at segment level")
LIBRARY_SEGS = {0x0AF8: 'SYSTEM_0AF8', 0x0A40: 'CRT_0A40', 0x0AA2: 'OVLMGR_0AA2', 0x0A32: 'DOS_0A32'}


def read_csv(name):
    with open(RE_DIR / name, newline='') as f:
        return list(csv.DictReader(f))


def parse_id(ident):
    kind, seg, off = ident.split('_')
    return kind, int(seg, 16), int(off, 16)


def universe():
    """The 771 named routines: callable backlog rows without the empty unit inits, plus census-only rows.
    Returns (set of ids, alias -> canonical id)."""
    empty = {r['id'] for r in read_csv('empty_unit_init.csv')}
    alias = {}
    names = set()
    for r in read_csv('function_backlog_reconciliation.csv'):
        if r['kind'] != 'callable' or r['id'] in empty:
            continue
        names.add(r['id'])
        alias[r['id']] = r['id']
        for a in filter(None, r['aliases'].split(';')):
            alias[a] = r['id']
    for r in read_csv('function_backlog_census_only.csv'):
        names.add(r['id'])
        alias[r['id']] = r['id']
    return names, alias


def stub_map():
    """Overlay stubs: entry j of a unit is called at memory_segment:(0x20 + 5*j) (tools/overlay/callgraph.py)."""
    stubs, ledger = {}, {}
    for r in read_csv('overlay_function_ledger.csv'):
        oid = f"OVL_{int(r['unit'], 16):04X}_{int(r['offset'], 16):04X}"
        ledger[oid] = r
        if r['entry_slot']:
            stubs[(int(r['memory_segment'], 16), 0x20 + 5 * int(r['entry_slot']))] = oid
    return stubs, ledger


def headers():
    out = {}
    for h in sorted(ROOT.glob('include/poolrad/**/*.h')) + sorted(ROOT.glob('src/recovered/**/*.h')):
        out[h] = h.read_text(errors='replace')
    return out


def sources():
    return {p: p.read_text(errors='replace') for p in sorted(ROOT.glob('src/recovered/**/*.c'))}


def prototypes(hdrs):
    """name -> (header, parameter text) for every declared pr_* function."""
    protos = {}
    for h, text in hdrs.items():
        flat = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
        flat = re.sub(r'//[^\n]*', ' ', flat)
        for m in re.finditer(r'\b(pr_[A-Za-z0-9_]+)\s*\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*;', flat):
            protos.setdefault(m.group(1), (h, ' '.join(m.group(2).split())))
        for m in re.finditer(r'\bpr_dos16_handler\s+(pr_[A-Za-z0-9_]+)\s*;', flat):
            protos.setdefault(m.group(1), (h, 'DOS16'))
    return protos


def structs(hdrs):
    """typedef struct { ... } NAME; -> list of field names (uint16_t only; None when another type appears)."""
    out = {}
    for text in hdrs.values():
        flat = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
        for m in re.finditer(r'typedef\s+struct\s*\w*\s*\{([^{}]*)\}\s*(\w+)\s*;', flat):
            fields, ok = [], True
            for decl in m.group(1).split(';'):
                decl = decl.strip()
                if not decl:
                    continue
                dm = re.match(r'uint16_t\s+(.*)$', decl)
                if not dm:
                    ok = False
                    break
                fields += [x.strip() for x in dm.group(1).split(',')]
            out[m.group(2)] = fields if ok else None
    return out


def name_candidates(ident, names):
    kind, seg, off = parse_id(ident)
    s, o, u = f'{seg:04x}', f'{off:04x}', (f'{seg:x}')
    pat = re.compile(rf'(?<![0-9a-f]){s}_(?:[a-z]\w*?_)?{o}(?![0-9a-f])|_u{u}_(?:\w+_)?{o}(?:_|$)|_r{s}_(?:\w+_)?{o}(?:_|$)'
                     rf'|_{kind.lower()}{u}_(?:\w+_)?{o}(?:_|$)')
    return {n for n in names if o in n and pat.search(n)}


def checker_symbols():
    """Rows an audit registers (CHECKER_ROWS) -> pr_* symbols it binds (as tools/hybrid/hybrid_registry.py reads them)."""
    out = collections.defaultdict(set)
    for path in sorted((ROOT / 'tools/overlay').glob('*.py')) + sorted((ROOT / 'tests/recovered').glob('*.py')):
        text = path.read_text(errors='replace')
        rows = re.search(r'CHECKER_ROWS\s*=\s*\(([^)]*)\)', text)
        if not rows:
            continue
        syms = set(re.findall(r'\.(pr_[A-Za-z0-9_]+)', text)) | set(re.findall(r"'(pr_[A-Za-z0-9_]+)'", text))
        for row in re.findall(r"'([A-Z]+_[0-9A-F]{4}_[0-9A-F]{4})'", rows.group(1)):
            out[row] |= syms
    return out


def classify_proto(params, structs_):
    if params == 'DOS16':
        return 'DOS16', None
    if re.search(r'\bpr_vm\s*\*', params) and not re.search(r'\bpr_cpu\s*\*', params):
        return 'VM', None
    m = re.search(r'\b(\w+_cpu|pr_cpu)\s*\*', params)
    if m:
        return 'RAW', m.group(1)
    return 'SEM', None


def definition_index(srcs, multi=None):
    """pr_* name -> the source that defines it (a function definition at line start, or DOS16_HANDLER(name, ...)).
    multi, when given, collects every defining source (non-static definitions only)."""
    index = {}
    for p, t in srcs.items():
        for m in re.finditer(r'^([A-Za-z_][\w \*]*?)\b(pr_\w+)\s*\([^;]*?\)\s*\{', t, re.M):
            index.setdefault(m.group(2), p)
            if multi is not None and 'static' not in m.group(1):
                multi[m.group(2)].add(p)
        for m in re.finditer(r'DOS16_HANDLER\(\s*(pr_\w+)\s*,', t):
            index.setdefault(m.group(1), p)
            if multi is not None:
                multi[m.group(1)].add(p)
    return index


def call_targets_dos16(text):
    far = [(int(a, 16), int(b, 16)) for a, b in re.findall(r'DOS16_CALL_FAR\(\s*([0-9A-Fa-f]{4})\s*,\s*([0-9A-Fa-f]{4})\s*\)', text)]
    near = [int(a, 16) for a in re.findall(r'DOS16_CALL_NEAR\(\s*([0-9A-Fa-f]{4})\s*\)', text)]
    sites = collections.Counter()
    for a, b in far:
        sites[('far', a, b)] = len(re.findall(rf'\bcall_{a:04X}_{b:04X}\s*\(', text))
    for a in near:
        sites[('near', 0, a)] = len(re.findall(rf'\bcall_near_{a:04X}\s*\(', text))
    body = re.sub(r'static inline bool dos16_enter.*?\n}\n', '', text, flags=re.S)
    direct = len(re.findall(r'\bdos16_enter\s*\(', body)) + len(re.findall(r'\bm->call\s*\(', body))
    return sites, direct


def call_targets_vm(text):
    sites = collections.Counter()
    for a, b in re.findall(r'pr_vm_call_far\(\s*vm\s*,\s*0x[0-9A-Fa-f]+u?\s*,\s*0x([0-9A-Fa-f]+)u?\s*,\s*0x([0-9A-Fa-f]+)u?\s*\)', text):
        sites[('far', int(a, 16), int(b, 16))] += 1
    for b in re.findall(r'pr_vm_call_near\(\s*vm\s*,\s*0x[0-9A-Fa-f]+u?\s*,\s*0x([0-9A-Fa-f]+)u?\s*\)', text):
        sites[('near', 0, int(b, 16))] += 1
    other = {
        'far_ptr': len(re.findall(r'\bpr_vm_call_far_ptr\s*\(', text)),
        'near_unparsed': len(re.findall(r'\bpr_vm_call_near\s*\(', text)) - sum(v for k, v in sites.items() if k[0] == 'near'),
        'far_unparsed': len(re.findall(r'\bpr_vm_call_far\s*\(', text)) - sum(v for k, v in sites.items() if k[0] == 'far'),
        'int': len(re.findall(r'\bpr_vm_int\s*\(', text)),
        'port': len(re.findall(r'\bpr_vm_(?:in|out)\s*\(', text)),
    }
    return sites, other


def cs_reads(text, kind):
    """Reads of memory relative to the running CS (constants kept in the code segment)."""
    if kind == 'DOS16':
        return len(re.findall(r'\b(?:rd8|rd16|les)\s*\(\s*m\s*,\s*(?:c\s*,\s*)?c->cs\b', text)) + \
            len(re.findall(r'push16\(\s*m\s*,\s*c\s*,\s*c->cs\s*\)', text))
    return len(re.findall(r'pr_vm_(?:rd8|rd16|les|lds)\(\s*vm\s*,\s*vm->cpu\.cs\b', text)) + \
        len(re.findall(r'pr_vm_push16\(\s*vm\s*,\s*vm->cpu\.cs\s*\)', text))


def canonical(tid, alias):
    """The 771 row a target address names: through an alias, or a resident's image offset."""
    canon = alias.get(tid, tid)
    if canon == tid and tid.startswith('RES_') and not tid.startswith('RES_IMAGE'):
        _, rs, ro = parse_id(tid)
        canon = alias.get(f'RES_IMAGE_{rs * 16 + ro:05X}', canon)
    return canon


def analyse(details=False):
    """Everything the inventory measures. Returns a dict (summary, rows, graph, entries, ...) for the other tools."""
    credited = [r['id'] for r in read_csv('strict_full_c_addresses.csv')]
    cred_set = set(credited)
    checkers = {r['id']: r['detail'].split(';') for r in read_csv('credit_evidence_kind.csv')}
    names771, alias = universe()
    stubs, ledger = stub_map()
    for a, target in alias.items():   # the backlog's STUB_ aliases add the 5 +0x800 alias routes the slots lack
        if a.startswith('STUB_'):
            _, s, o = a.split('_')
            stubs.setdefault((int(s, 16), int(o, 16)), target)
    stub_segs = {s for s, _ in stubs}
    cred_by_canon = {canonical(i, alias): i for i in credited}   # e.g. RES_IMAGE_02D39 -> RES_00BA_2199
    hdrs, srcs = headers(), sources()
    protos, structs_ = prototypes(hdrs), structs(hdrs)
    chk_syms = checker_symbols()
    multi_defs = collections.defaultdict(set)
    defs = definition_index(srcs, multi_defs)
    evidence = {r['id']: r['evidence_doc'] for r in read_csv('strict_full_c_addresses.csv')}

    vm_reg = collections.defaultdict(list)       # id -> [(reg file, body symbol)]
    for p, t in srcs.items():
        for ident, pop, fn in re.findall(r'\{\s*"([A-Z]+_[0-9A-F]{4}_[0-9A-F]{4})"\s*,\s*0x[0-9A-Fa-f]+u?\s*,\s*0x[0-9A-Fa-f]+u?\s*,'
                                         r'\s*\d+u?\s*,\s*(\d+)u?\s*,\s*(pr_vm_body_\w+)\s*\}', t):
            vm_reg[ident].append((p.relative_to(ROOT).as_posix(), fn, int(pop)))
    for ident in vm_reg:
        vm_reg[ident].sort()

    S = collections.Counter()
    raw_structs = collections.Counter()
    raw_shapes = collections.Counter()
    tgt = collections.Counter()           # (class) -> call sites, credited interface sources
    tgt_funcs = collections.defaultdict(set)
    uncovered_targets = collections.Counter()
    rows = []
    entries = {}                              # id -> shared-machine entry facts (for gen_entry_table.py)
    graph = collections.defaultdict(set)      # id -> {(status, target)} from the shared-machine source
    has_source = set()
    lib_targets = collections.Counter()
    fnptrs = set()
    only_other = {}
    sym_owner = collections.defaultdict(set)   # entry symbol -> credited IDs it was found for
    for text in hdrs.values():
        fnptrs |= set(re.findall(r'typedef[^;()]*\(\s*\*\s*(\w+)\s*\)\s*\(', text))
    for ident in credited:
        kind, seg, off = parse_id(ident)
        dos16 = f'pr_{kind.lower()}_{seg:04x}_{off:04x}'
        has_dos16 = protos.get(dos16, (None, ''))[1] == 'DOS16'
        vm_body = f'pr_vm_body_{kind.lower()}_{seg:04x}_{off:04x}'
        has_vm = vm_body in protos or bool(vm_reg.get(ident))
        # other entries: by name, by the crediting audit, by the evidence doc
        cands = name_candidates(ident, protos) | (chk_syms.get(ident, set()) & set(protos))
        doc = ROOT / evidence[ident]
        from_doc = False
        if not cands and doc.exists():   # last resort: entries the evidence doc names
            cands |= set(re.findall(r'\b(pr_[A-Za-z0-9_]+)', doc.read_text(errors='replace'))) & set(protos)
            from_doc = True
        others = {}
        sym_owner[dos16].add(ident)
        sym_owner[vm_body].add(ident)
        for c in sorted(cands):
            if c == dos16 or c.startswith(('pr_vm_body_', 'pr_vm_run_', 'pr_vm_register')):
                continue
            k, st = classify_proto(protos[c][1], structs_)
            if k in ('RAW', 'SEM'):
                others[c] = (k, st)
                if not from_doc:
                    sym_owner[c].add(ident)
        det = checkers.get(ident, [])
        if any('check_dos16_handlers' in d for d in det):
            credited_if = 'DOS16'
        elif any(re.search(r'batch\d+[a-z]_vm_', d) for d in det):
            credited_if = 'VM'
        elif any(k == 'RAW' for k, _ in others.values()):
            credited_if = 'RAW'
        elif others:
            credited_if = 'SEM'
        else:
            credited_if = 'NONE_FOUND'
        S['credited_via_' + credited_if] += 1
        avail = [n for n, ok in (('DOS16', has_dos16), ('VM', has_vm)) if ok]
        if any(k == 'RAW' for k, _ in others.values()):
            avail.append('RAW')
        if any(k == 'SEM' for k, _ in others.values()):
            avail.append('SEM')
        for a in avail:
            S['available_' + a] += 1
        S['shared_machine_available' if (has_dos16 or has_vm) else 'no_shared_machine_entry'] += 1
        if not (has_dos16 or has_vm):
            S['only_' + ('RAW' if 'RAW' in avail else 'SEM' if 'SEM' in avail else 'NONE_FOUND')] += 1
        canon_raw = False
        for c, (k, st) in others.items():
            if k == 'RAW':
                raw_structs[st] += 1
                fields = structs_.get(st)
                if st == 'pr_cpu' or fields == CANON:
                    canon_raw = True
                params = protos[c][1]
                extra = re.sub(r'\b(?:const\s+)?uint8_t\s*\*\s*\w+\s*,\s*size_t\s+\w+\s*,\s*', '', params)
                extra = re.sub(r'\b\w+_cpu\s*\*\s*\w+', 'CPU', extra)
                extra = re.sub(r'\b(\w+)\s+\**\s*\w+\s*(,|$)', r'\1\2', extra)
                raw_shapes[' '.join(extra.split())] += 1
        if not (has_dos16 or has_vm) and canon_raw:
            S['only_RAW_with_canonical_14_word_layout'] += 1
        if not (has_dos16 or has_vm) and others:
            cb = any(set(re.findall(r'\w+', protos[c][1])) & fnptrs for c in others)
            S['only_RAW_or_SEM_with_callback_param' if cb else 'only_RAW_or_SEM_without_callback_param'] += 1
            only_other[ident] = others

        if has_dos16 or has_vm:
            vbody = vm_reg[ident][0][1] if vm_reg.get(ident) else (vm_body if vm_body in protos else None)
            entries[ident] = {
                'credited_if': credited_if,
                'dos16': dos16 if has_dos16 else None,
                'dos16_src': defs.get(dos16) if has_dos16 else None,
                'vm': vbody,
                'vm_src': defs.get(vbody) if vbody else None,
                'vm_retf_pop': vm_reg[ident][0][2] if vm_reg.get(ident) else None,
            }
        # calls, from the source of the credited interface (DOS16 and VM only: the others hide calls in callbacks)
        src_kind, src_path = None, None
        if credited_if == 'DOS16' or (credited_if != 'VM' and has_dos16):
            src_kind, src_path = 'DOS16', defs.get(dos16)
        elif has_vm:
            body = vm_reg[ident][0][1] if vm_reg.get(ident) else vm_body
            src_kind, src_path = 'VM', defs.get(body)
        callees = collections.Counter()
        extra_counts = {}
        csr = 0
        if src_path:
            has_source.add(ident)
            text = srcs[src_path]
            if src_kind == 'DOS16':
                callees, direct = call_targets_dos16(text)
                extra_counts = {'direct_enter': direct}
            else:
                callees, extra_counts = call_targets_vm(text)
            csr = cs_reads(text, src_kind)
            S['census_' + src_kind] += 1
            if csr:
                S['cs_relative_reads_' + src_kind] += 1
        else:
            S['census_no_shared_machine_source'] += 1
        for k, v in extra_counts.items():
            if v:
                tgt['special:' + k] += v
                tgt_funcs['special:' + k].add(ident)
        classes = collections.Counter()
        for (form, cseg, coff), n in callees.items():
            if form == 'near':
                tid = f'{kind}_{seg:04X}_{coff:04X}'
                cls = 'near'
            elif cseg in LIBRARY_SEGS:
                tid, cls = f'RES_{cseg:04X}_{coff:04X}', 'library_' + LIBRARY_SEGS[cseg]
            elif cseg in stub_segs:
                tid = stubs.get((cseg, coff))
                cls = 'overlay_stub' if tid else 'overlay_stub_unresolved'
                tid = tid or f'STUB_{cseg:04X}_{coff:04X}'
            else:
                tid, cls = f'RES_{cseg:04X}_{coff:04X}', 'far_resident'
            canon = canonical(tid, alias)
            if cls.startswith('library_'):
                status = 'library'
            elif tid in cred_set or canon in cred_set:
                status = 'credited'
            elif canon in names771:
                status = 'counted_not_credited'
            else:
                status = 'outside_771'
                uncovered_targets[tid] += n
            tgt[cls + ':' + status] += n
            tgt_funcs[cls + ':' + status].add(ident)
            classes[status] += n
            node = tid if status == 'library' else (tid if tid in cred_set else cred_by_canon.get(canon, canon))
            graph[ident].add((status, node))
            if status == 'library':
                lib_targets[tid] += n
        all_credited = bool(callees) and set(classes) == {'credited'}
        leaf = src_path is not None and not callees and not any(extra_counts.values())
        S['callees_none' if leaf else 'callees_all_credited' if all_credited else
          'callees_some_uncredited' if src_path else 'callees_unknown'] += 1
        led = ledger.get(ident)
        if led:
            S['ledger_rows'] += 1
            for col in ('far_runtime', 'far_overlay', 'far_resident', 'near', 'indirect'):
                v = int(led[col] or 0)
                S['ledger_' + col + '_sites'] += v
                if v:
                    S['ledger_' + col + '_funcs'] += 1
        rows.append((ident, credited_if, '+'.join(avail) or '-', src_kind or '-', str(sum(callees.values())),
                     str(classes['credited']), str(classes['counted_not_credited']), str(classes['library']),
                     str(classes['outside_771']), str(csr)))

    # RAW/SEM-only routines whose source calls the C entry of ANOTHER credited routine (composition wired at compile time)
    for ident, others in only_other.items():
        hard = set()
        for c in others:
            sp = defs.get(c)
            if sp:
                for n in set(re.findall(r'\b(pr_\w+)\s*\(', srcs[sp])):
                    owners = sym_owner.get(n, set())
                    if len(owners) == 1 and ident not in owners:   # unambiguous entry of another credited ID
                        hard |= owners
        if hard:
            S['only_RAW_or_SEM_calling_other_credited_entries_directly'] += 1
            S['only_RAW_or_SEM_direct_edges'] += len(hard)

    # Closure: a credited routine whose every callee (transitively) is credited and has a shared-machine source.
    closed = {}

    def is_closed(i, seen=()):
        if i in closed:
            return closed[i]
        if i not in has_source or i in seen:
            return i in seen and i in has_source
        ok = all(st == 'credited' and is_closed(tg, seen + (i,)) for st, tg in graph[i])
        closed[i] = ok
        return ok
    n_closed = sum(1 for i in credited if is_closed(i))
    direct_all_credited_any_interface = sum(1 for i in has_source if graph[i] and all(st == 'credited' for st, _ in graph[i]))
    n_closed_nonleaf = sum(1 for i in credited if is_closed(i) and graph[i])
    rtl = {f'RES_{s.upper()}_{o.upper()}' for s, o in re.findall(
        r'pr_vm_body_res_([0-9a-f]{4})_([0-9a-f]{4})\s*\(', (ROOT / 'include/poolrad/borland_rtl.h').read_text())}
    closed2 = {}

    def is_closed_rtl(i, seen=()):
        """As is_closed, but a library callee with a pr_vm runtime body (src/vm/pr_borland_rtl.c) also counts."""
        if i in closed2:
            return closed2[i]
        if i not in has_source or i in seen:
            return i in seen and i in has_source
        ok = all((st == 'library' and tg in rtl) or (st == 'credited' and is_closed_rtl(tg, seen + (i,)))
                 for st, tg in graph[i])
        closed2[i] = ok
        return ok
    n_closed_rtl = sum(1 for i in credited if is_closed_rtl(i))
    lib_only = sum(1 for i in has_source if graph[i] and all(st in ('credited', 'library') for st, _ in graph[i])
                   and any(st == 'library' for st, _ in graph[i]))

    entry_syms = {s for s, owners in sym_owner.items() if owners}
    dup_syms = {s for s in entry_syms if len(multi_defs.get(s, ())) > 1}
    dup_ids = {i for s in dup_syms for i in sym_owner[s]}
    multi_reg = sum(1 for i in credited if len(vm_reg.get(i, [])) > 1)

    summary = {
        'credited': len(credited),
        'named_routines': len(names771),
        'interfaces': {k: v for k, v in sorted(S.items()) if k.startswith(('credited_via_', 'available_', 'shared_', 'no_shared', 'only_'))},
        'call_census': {k: v for k, v in sorted(S.items()) if k.startswith(('census_', 'callees_', 'cs_relative'))},
        'call_sites': dict(sorted(tgt.items())),
        'call_site_funcs': {k: len(v) for k, v in sorted(tgt_funcs.items())},
        'ledger_original_calls_credited_overlay': {k: v for k, v in sorted(S.items()) if k.startswith('ledger_')},
        'closure': {'shared_machine_sources': len(has_source), 'closed_call_tree': n_closed,
                    'closed_call_tree_with_calls': n_closed_nonleaf,
                    'direct_callees_all_credited_any_interface': direct_all_credited_any_interface,
                    'direct_callees_only_credited_or_library': lib_only,
                    'closed_call_tree_if_runtime_bodies_registered': n_closed_rtl},
        'library_call_sites_with_runtime_body': sum(n for tg, n in lib_targets.items() if tg in rtl),
        'library_targets_with_runtime_body': sum(1 for tg in lib_targets if tg in rtl),
        'runtime_bodies_in_pr_borland_rtl': len(rtl),
        'link_conflicts': {'entry_symbols_defined_in_several_sources': len(dup_syms),
                           'credited_ids_affected': len(dup_ids),
                           'credited_ids_registered_by_several_vm_batches': multi_reg},
        'library_targets_top': lib_targets.most_common(12),
        'library_targets_distinct': len(lib_targets),
        'raw_struct_types': len(raw_structs),
        'raw_struct_types_canonical_layout': sum(1 for s in raw_structs if s == 'pr_cpu' or structs_.get(s) == CANON),
        'raw_call_shapes': len(raw_shapes),
        'raw_call_shapes_top': raw_shapes.most_common(8),
        'targets_outside_771_top': [(t, n) for t, n in uncovered_targets.most_common(12)],
        'targets_outside_771_distinct': len(uncovered_targets),
    }
    if details:
        summary['details'] = {
            'closed_with_calls': {i: sorted(tg for _, tg in graph[i]) for i in credited if is_closed(i) and graph[i]},
            'closed_with_runtime_bodies_only': sorted(i for i in credited if is_closed_rtl(i) and not is_closed(i)),
            'library_targets_without_runtime_body': sorted((tg, n) for tg, n in lib_targets.items() if tg not in rtl),
        }
    return {'summary': summary, 'rows': rows, 'graph': graph, 'has_source': has_source, 'entries': entries,
            'credited': credited, 'cred_set': cred_set, 'names771': names771, 'alias': alias, 'ledger': ledger,
            'rtl': rtl, 'is_closed': is_closed, 'is_closed_rtl': is_closed_rtl, 'srcs': srcs, 'defs': defs}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tsv', type=Path, help='write one row per credited ID (addresses and counts only)')
    ap.add_argument('--json', action='store_true', help='print the summary as JSON')
    ap.add_argument('--details', action='store_true', help='also list closed call trees and uncovered library targets')
    args = ap.parse_args()
    res = analyse(args.details)
    summary, rows = res['summary'], res['rows']
    if args.tsv:
        args.tsv.parent.mkdir(parents=True, exist_ok=True)
        with args.tsv.open('w') as f:
            f.write('# id\tcredited_interface\tavailable\tcensus_source\tcall_sites\tto_credited\tto_counted_uncredited'
                    '\tto_library\tto_outside_771\tcs_relative_reads\n')
            for r in rows:
                f.write('\t'.join(r) + '\n')
    if args.json:
        print(json.dumps(summary, indent=1))
    else:
        for k, v in summary.items():
            print(f'{k}: {v}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
