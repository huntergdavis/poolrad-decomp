#!/usr/bin/env python3
"""SP-floor scan for U40C:003B (not registered evidence; NOT_A_ROW_CHECKER).

Builds the model with its outer entry floor lowered (-DPR_U40C_003B_SP_MIN) so that nested refusals become visible,
then walks entry SPs on the deepest paths. Kept out of the registered checker so its compiler inputs stay literal."""
import random
import subprocess
import sys
import tempfile
from pathlib import Path

from ovl040c_003b_cpu_audit import ROOT, SOURCES, SP_MIN, K, bind, build, header_block, run_c


def scan_library(directory, sp_min):
    path = directory / 'u40c003b_scan.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(ROOT / 'include'), f'-DPR_U40C_003B_SP_MIN={sp_min:#06x}u']
                   + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES] + ['-o', str(path)], check=True)
    return bind(path)


def sp_scan(ctx, reloc, stub, lo=0x0A00, hi=0x0C00, step=1):
    """With the outer refusal disabled, find the lowest entry SP at which no nested model refuses, on the deepest paths."""
    with tempfile.TemporaryDirectory(prefix='u40c-003b-scan-') as tmp:
        g = scan_library(Path(tmp), sp_min=2)
        rng = random.Random(1); worst = None
        for name, o in (('load', dict(slot=ctx['members'][0], blob=header_block(rng, 2, 2, 1, 0x200))),
                        ('absent', dict(slot=ctx['members'][0], blob=None, keys=(K['a'],)))):
            bad = []
            for sp in range(lo, hi, step):
                m, c, spec = build(ctx, reloc, stub, dict(o, sp=sp))
                if run_c(g, m, c, spec)['status'] not in ('RETURN', 'EXIT'):
                    bad.append(sp)
            top = max(bad) if bad else None
            worst = top if worst is None or (top is not None and top > worst) else worst
            print(f'sp-scan {name}: nested refusals up to {top and hex(top)}', file=sys.stderr, flush=True)
    return dict(scanned=f"{lo:04X}..{hi - 1:04X} step {step}", highest_nested_refusal=worst and f'{worst:04X}', sp_min=f'{SP_MIN:04X}')


