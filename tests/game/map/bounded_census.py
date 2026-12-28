"""Keep each behavioral difference; no early success or aggregate-only gate."""
from collections import Counter
import csv
import gc
import json
import time

from bounded_compare import compare
from bounded_record import cases
from bounded_strings import digest, require, seal


def census(out, args, prior, lib):
    incident = 'bounded-v1:OVL_0068_0D6D:45'
    require(prior[110]['meta']['id'] == incident, 'wrong incident index')
    groups = {'incident': range(110, 111), 'remaining': range(111, 201),
              'movement-prefix': range(108, 110), 'all': range(201)}
    wanted = groups[args.group]
    binary = digest(args.library.read_bytes())
    errors = Counter()
    total = 0
    with (out/'census.csv').open('x', buffering=1) as log, (out/'matches.jsonl').open('x') as stream:
        writer = csv.writer(log)
        writer.writerow(('index', 'id', 'calls', 'stop', 'original', 'typed', 'status', 'cause', 'where'))
        for index, sample in enumerate(cases(args.exclude)):
            if index not in wanted:
                continue
            if args.deadline and time.time() >= args.deadline:
                raise SystemExit('deadline reserve')
            ref = prior[index]
            m = ref['meta']
            require(m == sample[0], 'input drift', index)
            total += 1
            key = (index, m['id'], m['calls'], m['stop'], seal(ref))
            try:
                actual = compare(sample, ref, lib)
            except Exception as exc:
                # The first divergent observation ends this row only. Start
                # the next row from its own independently bound input.
                reason = type(exc).__name__ + ': ' + str(exc)[:220]
                where = '; '.join(getattr(exc, '__notes__', []))
                writer.writerow((*key, '', 'DIFFERENCE', reason, where))
                errors[reason] += 1
                print('DIFFERENCE', m['id'], reason, where, flush=True)
            else:
                writer.writerow((*key, seal(actual), 'MATCH', '', ''))
                print(json.dumps(actual, sort_keys=True, separators=(',', ':')), file=stream)
            gc.collect()
    require(total == len(wanted) and digest(args.library.read_bytes()) == binary and
            digest(args.reference.read_bytes()) == args.seal, 'incomplete run or binding drift')
    report = dict(group=args.group, cases=total, differences=sum(errors.values()), causes=dict(errors),
                  reference=args.seal, library=binary, census=digest((out/'census.csv').read_bytes()),
                  matches=digest((out/'matches.jsonl').read_bytes()))
    (out/'receipt.json').write_text(json.dumps(report, sort_keys=True)+'\n')
    print(report, flush=True)
    require(not errors, 'behavioral differences; see census.csv')
