#!/usr/bin/env python3
"""SP-floor scan for OVL_03CE_04FC: a scan-only build with the outer refusal lowered, to find the lowest entry SP at which
no nested model refuses on the deepest paths. Not registered evidence; the registered checker is ovl03ce_04fc_cpu_audit."""
# NOT_A_ROW_CHECKER: diagnostic scan helper; the row's checker is ovl03ce_04fc_cpu_audit.py
import subprocess, sys, tempfile
from pathlib import Path
import ovl03ce_04fc_cpu_audit as A


def scan_library(directory, sp_min):
    path = directory / 'u3ce_04fc_scan.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(A.ROOT / 'include'), f'-DPR_U3CE_04FC_SP_MIN={sp_min:#06x}u']
                   + [str(A.ROOT / 'src/recovered' / (s + '.c')) for s in A.SOURCES] + ['-o', str(path)], check=True)
    return A.bind(path)


def sp_scan(ctx, reloc, stub, lo, hi, step):
    with tempfile.TemporaryDirectory(prefix='u3ce-04fc-scan-') as tmp:
        g = scan_library(Path(tmp), 2)
        worst = None
        for name, o in (('mirror', dict(vmode=1, m=4)), ('copy-vmode1', dict(vmode=1, m=0)),
                        ('copy-vmode0', dict(vmode=0, m=0)), ('copy-vmode2', dict(vmode=2, m=0))):
            bad = []
            for sp in range(lo, hi, step):
                m, c, spec = A.build(ctx, reloc, stub, dict(o, sp=sp))
                if A.run_c(g, m, c)['status'] != 'RETURN':
                    bad.append(sp)
            top = max(bad) if bad else None
            worst = top if worst is None or (top is not None and top > worst) else worst
            print(f'sp-scan {name}: nested refusals up to {top and hex(top)}', file=sys.stderr, flush=True)
    return dict(scanned=f'{lo:04X}..{hi - 1:04X} step {step}', highest_nested_refusal=worst and f'{worst:04X}', sp_min=f'{A.SP_MIN:04X}')
