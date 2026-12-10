#!/usr/bin/env python3
"""SP-floor scan for OVL_001C_0292: a scan-only build with the outer refusal lowered, to find the lowest entry SP at which
no nested model refuses on the deepest paths. Not registered evidence; the registered checker is ovl001c_0292_cpu_audit."""
# NOT_A_ROW_CHECKER: diagnostic scan helper; the row's checker is ovl001c_0292_cpu_audit.py
import random, subprocess, sys, tempfile
from pathlib import Path
import ovl001c_0292_cpu_audit as A


def scan_library(directory, sp_min):
    path = directory / 'u1c_0292_scan.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', '-fPIC', '-shared', '-I',
                    str(A.ROOT / 'include'), f'-DPR_U1C_0292_SP_MIN={sp_min:#06x}u']
                   + [str(A.ROOT / 'src/recovered' / (s + '.c')) for s in A.SOURCES] + ['-o', str(path)], check=True)
    return A.bind(path)


def sp_scan(ctx, reloc, stub, lo, hi, step):
    with tempfile.TemporaryDirectory(prefix='u1c-0292-scan-') as tmp:
        g = scan_library(Path(tmp), 2)
        rng = random.Random(2); worst = None
        wall = [[0, 0x85, 0], [1, 0x22, 0x6E]]
        string = dict(win_off={0x49D2: 0x1000}, strings={0x1000: bytes((0x51, 0, 0, 0))})
        for name, o in (('three-records', dict(operands=wall, address=0x6E22, value=0x0085,
                                               walls=bytes(rng.randrange(256) for _ in range(3 * A.REC)),
                                               syms=A.E08.sym_rows(rng, [51, 52, 53]))),
                        ('notice', dict(operands=wall, address=0x6E22, value=0x0085, walls=None, keys=(A.K['a'],))),
                        ('word-class0', dict(operands=[[0, 0x11, 0], [1, 0x10, 0x49]])),
                        ('string-class1-6b00', dict(operands=[[0x81, 0x00, 0x49], [1, 0x00, 0x6B]], **string)),
                        ('string-class3', dict(operands=[[0x81, 0x00, 0x49], [1, 0x00, 0x9A]], **string))):
            bad = []
            for sp in range(lo, hi, step):
                m, c, spec = A.build(ctx, reloc, stub, dict(o, sp=sp))
                if A.run_c(g, m, c, spec)['status'] not in ('RETURN', 'EXIT'):
                    bad.append(sp)
            top = max(bad) if bad else None
            worst = top if worst is None or (top is not None and top > worst) else worst
            print(f'sp-scan {name}: nested refusals up to {top and hex(top)}', file=sys.stderr, flush=True)
    return dict(scanned=f'{lo:04X}..{hi - 1:04X} step {step}', highest_nested_refusal=worst and f'{worst:04X}', sp_min=f'{A.SP_MIN:04X}')
