#!/usr/bin/env python3
"""The replay loop and its verdict must fail for each kind of real disagreement. Synthetic data only."""
import io
import json
from types import SimpleNamespace as N

import replay
import test_wire as t
import wire

STOPS = (None, 1, 2, None)
FIXTURE = dict(t.FIXTURE, cases=[dict(stop=s, layout=0) for s in STOPS])
PIN = dict(cases=4, stops=2)
WANT = dict(rows=1, cases=4, returns=2, stops=2)


class Runner(t.Runner):
    LAYOUTS = ((t.DS, t.SS, t.SP),)
    CHECKER_ROWS = ()
    dos16_unreachable = N(load_list=lambda _rows: {})
    frame = '4'
    missing = 0
    original = staticmethod(lambda _row: (b'', {}))
    instruction_starts = staticmethod(lambda _row, _image: {16, 17})
    never_run = staticmethod(lambda _row, _entries: ())

    @classmethod
    def demanded(cls, _row, _image):
        return [N(mnemonic='push', op_str='bp'), N(mnemonic='mov', op_str='bp, sp'), N(mnemonic='sub', op_str='sp, ' + cls.frame)]

    @classmethod
    def run_original(cls, _row, _image, _stubs, case, starts, synthetic=None):
        cls.order.append('original')
        starts.update({16} if cls.missing else {16, 17})
        return t.reference(case['stop'])[0][1:]


def go(play=t.body, runner=Runner, row=t.ROW, kept=lambda ref: ref):
    runner.order = order = []

    def retained(_runner, _fixture, _image, case, *_):
        order.append('retained')
        return kept(t.reference(case['stop'])[0])

    def function(host, _routine, result):
        order.append('typed')
        h = t.Host(host)
        play(h, result)
        return h.last
    replay.run_retained = retained
    log = io.StringIO()
    report = replay.replay_row(runner, t.abi, row, PIN, FIXTURE, None, dict.fromkeys(replay.MODES, function), set(), log)
    return replay.verdict(WANT, [report])[0], report, order, log.getvalue()


ok, report, order, log = go()
t.check(ok and not report['issues'], repr(report))
t.check(order == ['original', 'retained', 'typed', 'typed'] * 4, 'original runs first in every case')
witness = [json.loads(line) for line in log.splitlines()]
t.check([len(w['helper_witness']) for w in witness] == [2, 1, 2, 2] and report['totals']['pending_words'] == 26, 'pending words counted')
t.check(report['controls']['run'] > 80 and not report['controls']['survived'], 'mutations ran in both modes')


def fails(expected, **k):
    ok, report, _, _ = go(**k)
    t.check(not ok and any(expected in name for name in report['issues']), f'{expected}: {report["issues"]}')


fails('O2/original: helper 1 pending word 2', play=t.variant(key=8))
fails('O2-NDEBUG/original: helper count', play=t.variant(tell=False))
fails('O2/original: result value', play=t.variant(result=2))
fails('O2: explicit result missing', play=t.variant(present=0))
fails('retained: full CPU/RAM mismatch', kept=lambda r: (r[0], r[1], dict(r[2], flags=3), r[3]))
fails('O2/retained: final RAM', kept=lambda r: (*r[:3], wire.flip(r[3], 0x700)))
fails('coverage: instruction set', runner=type('Short', (Runner,), dict(missing=1)))
try:
    go(runner=type('Wide', (Runner,), dict(frame='6')))
except RuntimeError as exc:
    t.check('declared frame differs' in str(exc), 'frame mismatch')
else:
    raise SystemExit('a wrong declared frame passed')
for key in ('rows', 'cases', 'returns', 'stops'):
    t.check(not replay.verdict(dict(WANT, **{key: WANT[key] + 1}), [report])[0], 'total mismatch on ' + key)
blind = dict(report, controls=dict(run=0, survived=0))
t.check(not replay.verdict(WANT, [blind])[0], 'a run without mutation controls is not a pass')
print(f'replay: {t.passed[0]} controls held, wire controls included')
