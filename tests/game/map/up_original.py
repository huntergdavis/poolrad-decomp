import ctypes as C
import os
from pathlib import Path
import sys
from types import SimpleNamespace
from unittest.mock import patch

if not __debug__:
    raise SystemExit("assertions required")
root = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(root / "tools/overlay"))
out = Path(sys.argv[1]).resolve()
media = Path(os.environ.get("POOLRAD_DOS_DIR", root / "resources/DOS/POOLRAD"))
if media.parts[-3:] != ("resources", "DOS", "POOLRAD"):
    raise ValueError("expected resources/DOS/POOLRAD")

import ovl_0068_068d_cpu_audit as audit

ref = audit.library(out)
typed = C.CDLL(str(out / "up.so"))
typed.typed_up_cpu.argtypes = ref.pr_u68_up_preflight_068d_cpu.argtypes
with patch.object(audit, "ROOT", media.parents[2]):
    body, code, starts, _ = audit.source()
run_c = audit.run_c


def both(lib, state):
    expected = run_c(ref, state)
    got = run_c(lib, state)
    assert got[:2] == expected[:2] and bytes(got[2]) == bytes(expected[2]), state[2]
    return got


bridge = SimpleNamespace(pr_u68_up_preflight_068d_cpu=typed.typed_up_cpu)
with patch.object(audit, "run_c", both):
    print("068D CPU", audit.differential(body, code, starts, bridge))
