#!/usr/bin/env python3
"""SP-floor scan for RES_0464_0111 (not registered evidence; NOT_A_ROW_CHECKER).

Builds the model with its outer entry floor lowered (-DPR_R0464_0111_SP_MIN) so that nested refusals become visible,
then walks entry SPs on the load path. Kept out of the registered checker so its compiler inputs stay literal."""
import json
import random
import subprocess
import sys
import tempfile
from pathlib import Path

import ovl040c_003b_cpu_audit as X
from res0464_load_0111_cpu_audit import ROOT, SOURCES, SP_MIN, bind, build, header_block, run_c


def sp_scan(lo, hi, step=1):
    image, sites = X.Q.load_image()
    ctx = X.source(); stub = X.B.assemble_stub(scratch=X.SCRATCH); reloc = X.Q.relocate(image, sites, X.BASE)
    with tempfile.TemporaryDirectory(prefix='r0464-0111-scan-') as tmp:
        path = Path(tmp) / 'scan.so'
        subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                        str(ROOT / 'include'), '-DPR_R0464_0111_SP_MIN=0x0002u']
                       + [str(ROOT / 'src/recovered' / (s + '.c')) for s in SOURCES] + ['-o', str(path)], check=True)
        g = bind(path); rng = random.Random(1); bad = []
        for sp in range(lo, hi, step):
            m, c, spec = build(ctx, reloc, stub, dict(sp=sp, flag=1, mode=1, block=1, blob=header_block(rng, 2, 2, 1, 0x200)))
            if run_c(g, m, c, spec)['status'] not in ('RETURN', 'EXIT'):
                bad.append(sp)
    top = max(bad) if bad else None
    return dict(scanned=f'{lo:04X}..{hi - 1:04X} step {step}', highest_nested_refusal=top and f'{top:04X}', sp_min=f'{SP_MIN:04X}',
                agrees=top == SP_MIN - 1)


if __name__ == '__main__':
    print(json.dumps(sp_scan(0x09E0, 0x0A10), sort_keys=True))
