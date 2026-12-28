"""Run in separate invocations: record originals, seal, then compare typed.

See docs/re/MAP_CUTOVER.md. Always use a private, unused output directory.
"""
import argparse
from collections import Counter
import csv
import ctypes as C
import gc
import json
import os
from pathlib import Path
import sys
import time

from bounded_strings import (APPEND, ASSIGN, FORMAT, LOAD, Buffer, Unproved,
                             check_equal, digest, observe_write, require, seal, service)
from bounded_record import HERE, borrow, cases, publish, record
from fixture_strings import controls as input_controls, signature
from semantic_cases import match

ON = 'a9dc6ffd98f95baa7c8875a188ecba464305a65306518f23f391df34931db5fe'
ROOT = HERE.parents[2]


def controls(caps):
    input_controls(caps, match)

    def reject(reason, kind, operation):
        try:
            operation()
        except kind:
            print('rejected', reason)
            return
        raise RuntimeError('missed control: '+reason)

    def buf(data, size):
        return Buffer(('local', 39), size, lambda n: data[:n])

    src = Buffer(('code', 1), 3, lambda n: b'\x02ab'[:n])
    dst = buf(b'\xff', 3)
    require(service(LOAD, [dst, src], caps, True)[1] is None, 'refused call wrote')
    write = service(LOAD, [dst, src], caps, False)[1]
    require(write[1] == b'\x02ab', 'exact output')
    reject('changed producer byte', ValueError,
           lambda: observe_write(write, lambda d, i, n: b'\x02ac'))
    reject('capacity exceeded', Unproved,
           lambda: service(LOAD, [buf(b'', 2), src], caps, False))
    reject('unpopulated local', ValueError,
           lambda: borrow('0989', {51: 1}, {}, 51, lambda n: b'\0').read(1))
    store = {51: b'\0'}
    publish(store, 55, bytes([4])+b'test')
    require(51 not in store, 'superseded definition survived')
    reject('wrong refused output', ValueError,
           lambda: check_equal({'output': write}, {'output': None}, 'control', 1))
    reject('changed nested decision', ValueError,
           lambda: check_equal({'nested': [1, 0, 1]}, {'nested': [1, 1, 1]}, 'control', 1))
    require(service(FORMAT, [0, 123, 0, buf(b'', 2), 1], caps, False)[1][1] == b'\x011',
            'decimal leading digit')
    require(service(ASSIGN, [src, buf(b'', 41), 40], caps, False)[1][1] == b'\x02ab',
            'bounded assignment')
    require(service(APPEND, [buf(b'\x01x', 4), src], caps, False)[1][2] ==
            [(0, b'\x03'), (2, b'ab')], 'append rewrote existing prefix')


def validate(records):
    totals = Counter()
    unique = set()
    for rec in records:
        meta = rec['meta']
        key = meta['id']
        require(key not in unique and meta['calls'] == len(rec['events']), 'case identity')
        unique.add(key)
        totals['cases'] += 1
        totals['refused' if meta['stop'] else 'returned'] += 1
        require(meta['stop'] in (0, meta['calls']), 'bad refusal ordinal')
        for i, event in enumerate(rec['events'], 1):
            totals['calls'] += 1
            stop = i == meta['stop']
            require(event['ordinal'] == i and event['stopped'] == stop, 'event ordering')
            if stop:
                require(not set(event).intersection({'reply', 'updated', 'output', 'writes', 'after'}),
                        'effect on refusal')
                continue
            output = event['output']
            require(bool(output) == (event['tag'] in (LOAD, APPEND, ASSIGN, FORMAT)),
                    'missing or extra producer')
            if output:
                totals['producer_calls'] += 1
                totals['output_bytes'] += sum(x[1] for x in output[3])
            totals['poke_bytes'] += sum(x[1] for x in event['writes'])
    require(len(unique) == 201 and totals['returned'] == 114 and totals['refused'] == 87,
            'new roster incomplete')
    return dict(totals)


def run(args):
    require(__debug__, 'standard Python checks required')
    out = args.out.resolve()
    require(out.is_relative_to((ROOT/'resources').resolve()), 'keep evidence private')
    out.mkdir()
    original = args.phase == 'record'
    if original:
        require(not (args.library or args.reference or args.seal), 'invalid reference invocation')
    else:
        require(args.library and args.reference and args.seal, 'missing sealed reference')
        content = args.reference.read_bytes()
        require(digest(content) == args.seal, 'changed original witness')
        prior = list(map(json.loads, content.splitlines()))
        print('prior record', args.seal, validate(prior), flush=True)
        require(digest(args.library.read_bytes()) == ON, 'wrong linked policy product')
        from bounded_census import census
        return census(out, args, prior, C.CDLL(str(args.library.resolve())))

    ledger = out/'events.jsonl'
    with ledger.open('x', buffering=1) as stream:
        for index, sample in enumerate(cases(args.exclude)):
            meta = sample[0]
            if args.deadline and time.time() >= args.deadline:
                raise SystemExit('deadline reserve')
            if not index:
                controls(signature(sample[-1]))
            try:
                rec = record(*sample)
            except BaseException as exc:
                print('STOP', meta['id'], type(exc).__name__, str(exc)[:180], flush=True)
                raise
            print(json.dumps(rec, sort_keys=True, separators=(',', ':')), file=stream)
            if not index or (index+1) % 25 == 0:
                print(args.phase, index+1, meta['id'], flush=True)
            gc.collect()
        os.fsync(stream.fileno())
    raw = ledger.read_bytes()
    records = list(map(json.loads, raw.splitlines()))
    totals = validate(records)
    with (out/'account.csv').open('x') as log:
        writer = csv.writer(log)
        writer.writerow(('new_id', 'seed', 'input_sha256', 'calls', 'refused_at', 'phase', 'event_sha256'))
        for rec in records:
            m = rec['meta']
            writer.writerow((m['id'], m['seed'], m['input'], m['calls'], m['stop'], args.phase, seal(rec)))
    receipt = dict(phase=args.phase, totals=totals, digest=digest(raw), reference=args.seal,
                   library=None if original else ON)
    (out/'receipt.json').write_text(json.dumps(receipt, sort_keys=True)+'\n')
    print(receipt)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('phase', choices=['record', 'compare'])
    parser.add_argument('out', type=Path)
    parser.add_argument('--exclude', required=True, type=Path)
    parser.add_argument('--reference', type=Path)
    parser.add_argument('--seal')
    parser.add_argument('--library', type=Path)
    parser.add_argument('--deadline', type=int)
    parser.add_argument('--group', choices=['incident', 'remaining', 'movement-prefix', 'all'],
                        default='all', help='typed only, using the frozen original order')
    run(parser.parse_args())
