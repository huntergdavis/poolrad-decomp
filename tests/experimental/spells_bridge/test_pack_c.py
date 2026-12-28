#!/usr/bin/env python3
"""Every declared Pack C site and grant against the historical comparator's own code at the pin.

Synthetic state only: no compiler, no game media, no fixture replay. This
finds transcription errors in the table; it is not DOS evidence.
"""
import ctypes as C
import json
from pathlib import Path
import random
import sys
import tempfile

sys.dont_write_bytecode = True
import replay
import rows as table
import snapshot
import wire
import wrong

ROOT = replay.ROOT
(ROOT / 'resources').mkdir(exist_ok=True)
counts = dict(sites=0, fields=0, refusals=0)


def check(ok, name):
    if not ok:
        raise SystemExit('failed: ' + name)


def attempt(fn):
    try:
        return 'ok', fn()
    except Exception as exc:
        return 'refused', type(exc).__name__


with tempfile.TemporaryDirectory(dir=ROOT / 'resources') as box:
    data, rows, abi, lock, fixtures, tree, *_ = replay.bind_pack((replay.HERE / 'packs/spells_c.json').read_bytes())
    pin = Path(box) / 'pin'
    snapshot.materialize(ROOT, {p: v for p, v in tree.items() if p.startswith(('tests/', 'src/experimental/', 'tools/overlay/'))}, pin)
    runner = replay.load_runner(pin)
    runner.live_target = lambda *_: None
    sys.path.insert(0, str(pin / 'tests/experimental/spells_pack_c'))
    import c_bridge
    import c_services
    import projection
    check(Path(c_bridge.__file__).is_relative_to(pin) and set(rows) == set(projection.FIELDS) == set(projection.FRAMES), 'pinned reference')
    check((c_bridge.ROLES, c_bridge.FIELDS_ENUM, c_bridge.SERVICES, c_bridge.LABELS, c_bridge.ROUTINES) ==
          (abi.roles, abi.fields, abi.services, abi.labels, abi.routines), 'enums read alike')
    rng = random.Random(2495)

    def pair(row, stop):
        """The same entry state in the historical bridge and in this one."""
        fixture = fixtures[row.key]
        case = dict(fixture['cases'][0], stop=stop, pokes=[], al={})
        case.pop('int', None)
        image = b'\0' * (fixture['end'] - fixture['start'])
        old = c_bridge.Bridge(runner, fixture, image, case, {(c['seg'], c['off']): c['args'] for c in fixture['calls']})
        new = wire.Projection(abi, row, runner, fixture, image, case, *table.check_calls(row, fixture))
        return old, new

    def same(old, new, name):
        check((old.ram, old.sp, old.bp, old.high, old.pending, old.generation, old.stop, old.last_result) ==
              (new.ram, new.sp, new.bp, new.ah, new.pending, new.generation, new.stopped, new.reply), name + ' state')
        check([(b.seg, b.off, b.pop, b.target_cs, b.off, b.sp, b.ss, b.ds, b.bp, b.return_ip, b.return_cs, b.pending, b.ram) for b in old.steps] ==
              [tuple(getattr(b, k) for k in b.__dataclass_fields__) for b in new.steps], name + ' boundary')

    def poke(both, seg, off, width, value):
        for b in both:
            for i, byte in enumerate(value.to_bytes(width, 'little')):
                b.ram[runner.linear(seg, off + i)] = byte

    def drive(row, service, label, site, trial):
        both = old, new = pair(row, 1 if trial == 2 else None)
        name = f'{row.id} {service} {label} {site.when}'
        ah, ax = rng.randrange(256), rng.randrange(65536)
        old.high = new.ah = ah
        old.last_result = dict(ax=ax)
        new.reply = dict(ax=ax)
        if site.call and site.call[0]:
            load = next(c['load'] for c in fixtures[row.key]['calls'] if (c['seg'], c['off']) == site.call[:2])
            poke(both, new.cs, site.call[3] - 2, 2, load)
        values = {n: S for n, S in ((n, rng.randrange(m + 1)) for n, m in site.scalars.items())}
        if site.when:
            values[site.when[0]] = site.when[1]
        if site.carried:
            words = [values[n] for n in site.carried]
            for w in words[:-1]:
                old.push(w)
                new.push(w)
            old.last_result, new.reply = dict(ax=words[-1]), dict(ax=words[-1])
        elif site.call or site.indirect:                  # words staged by earlier services
            for _ in range(max(0, (site.call or (0, 0, *site.indirect[3:4]))[2] // 2)):
                w = rng.randrange(65536)
                old.push(w)
                new.push(w)
        refs = []
        for k, role in enumerate(site.refs):
            raw, source = rng.randrange(1 << 32), None
            if trial:                                     # a reference with a live source cell, once nil
                raw = 0 if trial == 3 else raw
                source = new.ds, 0x7000 + 8 * k
                poke(both, *source, 4, raw)
            a, b = old.mint(raw, role, source), new.mint(raw, role, source)
            check((a.token, a.role) == (b.token, b.role), name + ' token')
            refs.append((a.token, a.role))
        members = dict(zip(('object', 'other'), refs))
        q = abi.Request(label=abi.labels.index(label), **{k: wire.Ref(*v) for k, v in members.items()},
                        **{k: wire.Scalar(v, 1) for k, v in values.items()})
        check(C.sizeof(q) == C.sizeof(c_bridge.Request), 'request layout')
        p = c_bridge.Request.from_buffer_copy(q)
        out = wire.Value()
        a = attempt(lambda: c_services.service(old, service, label, p))
        b = attempt(lambda: new.service(service, label, q, out))
        check(a[0] == b[0] == 'ok', f'{name}: {a} {b}')
        reply = c_bridge.Value() if old.stop else a[1]
        check(bytes(reply) == bytes(out), name + ' reply')
        same(old, new, name)
        counts['sites'] += 1
        # Absent, oversized and undeclared members are refused on both sides.
        for n in abi.scalars:
            limit = site.scalars.get(n)
            wrong = wire.Scalar(0, 1) if limit is None else wire.Scalar(values[n], 0) if limit == 65535 else wire.Scalar(limit + 1, 1)
            if trial or limit is None and service == 'MENU_COMMAND':
                continue
            old2, new2 = pair(row, None)
            q2 = abi.Request.from_buffer_copy(q)
            setattr(q2, n, wrong)
            for i, role in enumerate(site.refs):
                for x in (old2, new2):
                    x.mint(rng.randrange(1, 1 << 32), role)
            check(attempt(lambda: c_services.service(old2, service, label, c_bridge.Request.from_buffer_copy(q2)))[0] ==
                  attempt(lambda: new2.service(service, label, q2, wire.Value()))[0] == 'refused' and not new2.steps, name + ' refusal ' + n)
            counts['refusals'] += 1

    def grants(row, name, g):
        for index in {0, 1, 127, 128, 255}:
            for raw in (rng.randrange(1 << 32), 0, 0x00FF4400):
                for access in 'rw':
                    both = old, new = pair(row, None)
                    old.high = new.ah = 0xEE
                    if g.absent_when_nil is not None and raw == 0:
                        poke(both, new.ss, new.bp + g.absent_when_nil, 4, 0)
                    owner = wire.Ref()
                    if g.owners:
                        role = g.owners[index % len(g.owners)]
                        base = rng.randrange(1, 0xE0000000)   # below the 1 MiB end
                        a, owner = old.mint(base, role), new.mint(base, role)
                        check(a.token == owner.token, 'owner token')
                    value = wire.Value()
                    if access == 'w':
                        if g.width == 4:
                            old.mint(raw, g.kind)
                            value.ref = new.mint(raw, g.kind)
                        else:
                            value.scalar = wire.Scalar(raw & (1 << 8 * g.width) - 1, 1)
                    else:
                        found = attempt(lambda: new.place(name, owner, index, 'r'))
                        if found[0] == 'ok':
                            poke(both, *found[1][1:], g.width, raw & (1 << 8 * g.width) - 1)
                    f = abi.fields.index(name)
                    theirs = c_bridge.Value.from_buffer_copy(value)
                    their_owner = c_bridge.Ref(owner.token, owner.role)
                    a = (old._write if access == 'w' else old._read)(None, f, their_owner, index, C.pointer(theirs))
                    b = attempt(lambda: (new.write if access == 'w' else new.read)(name, owner, index, value))
                    check((a == 0) == (b[0] == 'ok'), f'{row.id} {name}[{index}] {access}: {a} {b}')
                    if a == 0:
                        check(bytes(theirs) == bytes(value), f'{row.id} {name} value')
                        same(old, new, f'{row.id} {name} {access}')
                        if access == 'r' and g.width == 4 and value.ref.token:
                            seg, off = new.place(name, owner, index, 'r')[1:]
                            poke((new,), seg, off, 4, raw ^ 1)
                            check(attempt(lambda: new.lease(value.ref, (g.kind,)))[0] == 'refused', 'rebound reference')
                            counts['refusals'] += 1
                    counts['fields'] += 1

    for row in rows.values():
        frame, pops, width = projection.FRAMES[row.key]
        check((row.frame, row.pops, row.result) == (frame, pops, width), row.id + ' frame')
        check(set(row.fields) == set(projection.FIELDS[row.key]), row.id + ' field names')
        for (service, label), variants in row.sites.items():
            for site in variants:
                for trial in range(4):
                    drive(row, service, label, site, trial)
        for name, g in row.fields.items():
            grants(row, name, g)
    # Each entry the real cases cannot see: altered, it must disagree with the pinned comparator here.
    known = dict(counts)
    for entry in data['unseen']:
        key, name = entry.split(' ', 1)
        row, bad = rows[key], dict(wrong.wrong_rows(rows[key]))[name]
        try:
            for field in row.fields:
                if row.fields[field] != bad.fields[field]:
                    grants(bad, field, bad.fields[field])
            for (service, label), variants in bad.sites.items():
                if row.sites[service, label] != variants:
                    for site in variants:
                        for trial in range(4):
                            drive(bad, service, label, site, trial)
        except SystemExit:
            continue
        check(False, 'unseen entry is not settled here either: ' + entry)
    counts = dict(known, unseen_settled=len(data['unseen']))
    check(not replay.foreign_modules(pin), 'nothing came from a working checkout')
print('Pack C table equals the pinned comparator declarations: ' + json.dumps(counts))
