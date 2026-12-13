#!/usr/bin/env python3
"""Lower only AND / OR's entry floor to locate failures from nested calls."""
# NOT_A_ROW_CHECKER: diagnostic SP scan; evidence checker is ovl001c_0def_cpu_audit.py.
import subprocess
import tempfile
from pathlib import Path

import ovl001c_0def_cpu_audit as A


def sp_scan(ctx, reloc, stub, lo, hi, step):
    selected = {'sp-min-wall', 'wall-absent', 'wall-skip', 'class1-slot-one'}
    per_path = {}
    with tempfile.TemporaryDirectory(prefix='u1c-0def-scan-') as tmp:
        obj = Path(tmp) / 'scan.so'
        subprocess.run(
            ['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared',
             '-I', str(A.ROOT / 'include'), '-DPR_U1C_0DEF_SP_MIN=2u']
            + [str(A.ROOT / 'src/recovered' / (s + '.c')) for s in A.SOURCES]
            + ['-o', str(obj)], check=True)
        f = A.bind(obj)
        for name, opts in A.cases():
            if name not in selected:
                continue
            bad = []
            for sp in range(lo, hi, step):
                m, c, spec = A.build(ctx, reloc, stub, dict(opts, sp=sp))
                if A.run_c(f, m, c, spec)['status'] != opts.get('expected_stop', 'RETURN'):
                    bad.append(sp)
            per_path[name] = max(bad, default=None)
    A.check(set(per_path) == selected, 'scan fixture selection')
    worst = max((n for n in per_path.values() if n is not None), default=None)
    agrees = worst == A.SP_MIN - 1
    if lo <= A.SP_MIN - 1 < hi and step == 1:
        A.check(agrees, f'SP floor disagreement: highest refusal {worst!r}')
    return dict(scanned=f'{lo:04X}..{hi - 1:04X} step {step}', sp_min=f'{A.SP_MIN:04X}',
                highest_nested_refusal=worst, highest_by_path=per_path, agrees=agrees)
