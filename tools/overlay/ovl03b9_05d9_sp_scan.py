#!/usr/bin/env python3
"""SP-floor scan for OVL_03B9_05D9 (not registered evidence; NOT_A_ROW_CHECKER).

Builds pr_u3b9_entry6_05d9_cpu with its outer entry floor lowered (-DPR_U3B9_05D9_SP_MIN=0x0002u) so that nested
refusals from 0464:0111 become visible, then walks entry SPs on the deepest load paths (two-slot load, mode 1, and
absent file). Kept out of the registered checker so its compiler inputs stay literal."""
# NOT_A_ROW_CHECKER: diagnostic SP-floor scan; the row's checker is ovl03b9_05d9_cpu_audit.py
import json
import random
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import ovl040c_003b_cpu_audit as X
from ovl03b9_05d9_cpu_audit import ROOT, SOURCES, SP_MIN, bind, build, header_block, run_c, source


def sp_scan(lo, hi, step=1):
    image, sites = X.Q.load_image()
    ctx = source()
    stub = X.B.assemble_stub(scratch=X.SCRATCH)
    reloc = X.Q.relocate(image, sites, X.BASE)
    with tempfile.TemporaryDirectory(prefix='u3b9-05d9-scan-') as tmp:
        path = Path(tmp) / 'scan.so'
        subprocess.run(
            ['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared',
             '-I', str(ROOT / 'include'), '-DPR_U3B9_05D9_SP_MIN=0x0002u']
            + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES]
            + ['-o', str(path)],
            check=True,
        )
        g = bind(path)
        rng = random.Random(1)
        b1 = header_block(rng, 2, 2, 1, 0x100)
        b2 = header_block(rng, 2, 2, 1, 0x100)
        paths = (
            ('two-load-mode0', dict(arg1=1, arg2=2, tag1=0xFF, tag2=0xFF, mode=0, blob1=b1, blob2=b2)),
            ('two-load-mode1', dict(arg1=1, arg2=2, tag1=0xFF, tag2=0xFF, mode=1, blob1=b1, blob2=b2)),
            ('absent-both', dict(arg1=1, arg2=2, tag1=0xFF, tag2=0xFF, blob1=None, blob2=None)),
            ('skip-both', dict(arg1=0xFF, arg2=0xFF, tag1=0xFF, tag2=0xFF, blob1=b1, blob2=b2)),
        )
        per_path = {}
        worst = None
        for label, o in paths:
            bad = []
            for sp in range(lo, hi, step):
                m, c, spec = build(ctx, reloc, stub, dict(o, sp=sp))
                if run_c(g, m, c, spec)['status'] not in ('RETURN', 'EXIT'):
                    bad.append(sp)
            top = max(bad) if bad else None
            per_path[label] = top and f'{top:04X}'
            if top is not None and (worst is None or top > worst):
                worst = top
            print(f'sp-scan {label}: nested refusals up to {per_path[label]}', file=sys.stderr, flush=True)
    return dict(
        scanned=f'{lo:04X}..{hi - 1:04X} step {step}',
        per_path=per_path,
        highest_nested_refusal=worst and f'{worst:04X}',
        sp_min=f'{SP_MIN:04X}',
        agrees=worst == SP_MIN - 1,
    )


if __name__ == '__main__':
    print(json.dumps(sp_scan(0x0AF0, 0x0B20), sort_keys=True))
