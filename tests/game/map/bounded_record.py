"""Record original service observations first. No ON library is loaded here."""
import json
from pathlib import Path

import check_dos16_handlers as h
from bounded_strings import (Buffer, COMPARE, MEDIA, PROMPT, digest, installed,
                             observe_write, observed_pokes, repack, require,
                             seal, service, state, visible)
from fixture_strings import signature
from map_string_extents import Listings, windows
from semantic_cases import decode, ptr, result

HERE = Path(__file__).resolve().parent
ROSTER = 'b41039b04822565b662d0a12939edd88069ae91e5d346e6c5fd486e4943c0fe4'
EXCLUSIONS = '76fb11b072e8a8bedcf81de1ce55292174f5e1fea37189efaed37c42e24df98c'


def sources():
    for name, expected in MEDIA.items():
        require(digest((h.DOS/name).read_bytes()) == expected, 'input media hash', name)
    listing = Listings()
    certificate = json.loads(json.dumps(windows(listing)))
    raw = (HERE/'bounded_parents.json').read_bytes()
    require(digest(raw) == ROSTER, 'selection drift')
    plan = json.loads(raw)
    require(sum(len(r['parents']) for r in plan.values()) == 201, 'sample count')
    for ident, binding in plan.items():
        path = Path(h.__file__).parent/'dos16_cases'/(ident+'.json')
        require(digest(path.read_bytes()) == binding['source'], 'fixture drift', ident)
        row = h.load(ident)
        image, stubs = h.original(row)
        yield row, image, stubs, installed(listing, row), certificate, binding['parents']


def cases(proof):
    exclusion_data = proof.read_bytes()
    require(digest(exclusion_data) == EXCLUSIONS, 'changed owner screen')
    occupied = json.loads(exclusion_data)
    for row, image, stubs, src, cert, parents in sources():
        for n, lo, hi, count in parents:
            ident = row['id']
            key = f'{ident}:{n}'
            parent = row['cases'][n-1]
            case = repack(row, parent, (lo, hi), src, occupied.pop(key))
            require((ident, n) not in (('OVL_0068_0989', 138), ('OVL_03BD_10C7', 35)),
                    'reference-only case')
            meta = dict(id='bounded-v1:'+key, parent=seal(parent), input=seal(case),
                        image=digest(image), owners=seal(cert), span=[lo, hi], calls=count,
                        seed=parent['seed'], stop=parent['stop'] or 0,
                        sources=[[kind, off, len(data), digest(data)]
                                 for (kind, off), data in src.items()])
            yield meta, row, image, stubs, case, src, cert
    require(not occupied, 'extra alias screen entries')


def borrow(name, sizes, store, offset, read):
    def fetch(n):
        # The menu is initialized to empty by the routine before any offers.
        # All other string reads require an explicit service producer.
        data = store.get(offset)
        if data is None and name == '0D6D' and offset == 43:
            data = bytes(1)
        require(data is not None and n <= len(data), 'unpopulated local', name, offset, n)
        actual = read(n)
        require(actual == data[:n], 'changed produced string', name, offset, n)
        return actual
    return Buffer(('local', offset), sizes[offset], fetch)


def publish(store, offset, data):
    # 0989 reuses the tail of a temporary. Invalidate superseded definitions;
    # never promote an adjacent local to part of the current owner.
    for old, previous in tuple(store.items()):
        if -offset < -old+len(previous) and -old < -offset+len(data):
            del store[old]
    store[offset] = data


def reply_values(tag, after):
    # Preserve the frozen script, including the menu comparison. These are
    # observations of the supplied service, NOT inferred callee semantics.
    if tag == COMPARE:
        return {'equal': bool(after['flags'] & 64)}
    if tag == 0x5ee:
        return {'nonnull': bool(after['ax'] or after['dx'])}
    if tag in (PROMPT, 0x03d5002a, 0x03d5002f, 0x236, 0x294, 0x4df, 0x648, 0x08990059):
        return {'answer': after['ax'] & 255}
    return {}


def record(meta, row, image, stubs, case, sources, cert):
    name = row['id'][-4:]
    ds, ss, sp = h.LAYOUTS[case['layout']]
    fields = ptr(ss, sp-2)
    sizes = {int(k): v for k, v in cert['sizes'][name].items()}
    caps = signature(cert)
    span = lo, hi = meta['span']
    store = {}
    observations = []
    original_stub = h.stub

    def buffer(memory, where):
        seg, off = where
        delta = fields - ptr(seg, off)
        if delta in sizes:
            require(seg == ss and lo <= fields-delta and fields-delta+sizes[delta] <= fields,
                    'local owner mismatch', name, delta)
            return borrow(name, sizes, store, delta,
                          lambda n: bytes(memory[fields-delta:fields-delta+n]))
        require(seg in (h.CODE_SEG, ds), 'unknown external source')
        label = ('code' if seg == h.CODE_SEG else 'data', off)
        grant = sources[label]
        at = ptr(seg, off)
        require(memory[at:at+len(grant)] == grant, 'source drift', label)
        return Buffer(label, len(grant), lambda n: bytes(memory[at:at+n]))

    def boundary(ordinal, memory, regs, pop, kind, stop):
        seg, off, width = stubs[h.linear(regs['cs'], regs['ip'])]
        tag = seg << 16 | off
        require(ordinal == len(observations)+1 and width == pop and kind == 'far',
                'unexpected reference service')
        require(lo <= ptr(ss, regs['sp']) < fields and regs['ss'] == ss, 'frame screen drift')
        args = decode(tag, regs, memory, buffer)
        values, write = service(tag, args, caps, stop)
        nested = lambda: visible(name, tag, lambda d: memory[fields-d])
        event = dict(tag=tag, ordinal=ordinal, args=values, before=state(memory, span),
                     nested=nested(), stopped=stop)
        if not stop:
            original_stub(case, ordinal, memory, regs, pop, kind)
            if write:
                dst, data, changes = write
                for start, chunk in changes:
                    a = fields-dst+start
                    require(lo <= a and a+len(chunk) <= fields-dst+sizes[dst] <= fields,
                            'write outside owner')
                    memory[a:a+len(chunk)] = chunk
                publish(store, dst, data)
            effect = observe_write(write, lambda d, i, n: bytes(memory[fields-d+i:fields-d+i+n]))
            event.update(reply=reply_values(tag, regs), output=effect, after=state(memory, span),
                         writes=observed_pokes(case, ordinal, memory.__getitem__), updated=nested())
        observations.append(event)

    def provide(active, ordinal, memory, regs, pop, kind):
        require(active is case and ordinal != case['stop'], 'unauthorized reply')
        boundary(ordinal, memory, regs, pop, kind, False)

    # The checker has no callback parameter. Scope the replacement to this
    # one single-threaded original execution, always restoring its provider.
    h.stub = provide
    try:
        events, regs, final = h.run_original(row, image, stubs, case, set())
    finally:
        h.stub = original_stub
    if case['stop']:
        _, _, r, mem, kind, pop, _ = events[-1]
        boundary(len(events), mem, r, pop, kind, True)
    require(len(events) == len(observations) == meta['calls'], 'event count drift')
    for event, actual in zip(events, observations, strict=True):
        seg, off, _, mem, _, _, _ = event
        require(seg << 16 | off == actual['tag'] and state(mem, span) == actual['before'],
                'reference trace mismatch')
    exposed = [visible(name, tag, lambda d: final[fields-d])
               for tag in (PROMPT, 0x08020716) if any(e['tag'] == tag for e in observations)]
    return dict(meta=meta, events=observations, final=state(final, span), exposed=exposed,
                result=None if case['stop'] else result(name, regs))
