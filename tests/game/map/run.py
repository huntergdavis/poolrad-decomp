"""Build the map trial in a temporary directory. No production targets or media."""
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[3]
HERE = Path(__file__).resolve().parent
OLD = ROOT / "src/recovered"
NEW = ROOT / "src/game/map"
FLAGS = ["-std=c11", "-O2", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
         "-fPIC", "-I", ROOT / "include", "-I", OLD, "-I", NEW]
SOURCES = {
    "031F": OLD / "overlay_u3bd_handler_031f_dos16.c",
    "047B": OLD / "overlay_u3bd_nibble.c",
    "0350": OLD / "overlay_u3bd_field.c",
    "0294": OLD / "overlay_u68_handler_0294_dos16.c",
    "lookup": NEW / "lookup.c", "scan": NEW / "scan.c",
    "query_abi": HERE / "query_abi.c", "scan_abi": HERE / "scan_abi.c",
    "portable_abi": HERE / "portable_abi.c",
}


def build(folder):
    def cc(*args):
        subprocess.run(["cc", *FLAGS, *args], check=True, cwd=folder)

    for name, source in SOURCES.items():
        rename = ["-Dmap_scan=observed_scan"] if name == "scan_abi" else []
        cc("-c", source, *rename, "-o", name + ".o")
    cc(HERE / "direct.c", "scan.o", "lookup.o", "-o", "direct")
    subprocess.run([folder / "direct"], check=True)
    for name, n, test in [("047b", 2, "nibble"), ("0350", 3, "field")]:
        cc("-c", ROOT / f"tests/recovered/test_overlay_u3bd_{test}.c",
           f"-Dmain=portable_{name}", f"-Dpr_u3bd_entry{n}=compare_{name}", "-o", f"test_{name}.o")
    cc(HERE / "portable.c", "portable_abi.o", "test_047b.o", "test_0350.o",
       "lookup.o", "047B.o", "0350.o", "-o", "portable")
    subprocess.run([folder / "portable"], check=True)
    # Instrument just the call site in a second object; leave lookup.c untouched.
    cc("-c", SOURCES["scan"], "-Dmap_field=boundary_field", "-Dmap_scan=observed_scan",
       "-o", "instrumented.o")
    cc(HERE / "bench.c", *(name + ".o" for name in SOURCES), "instrumented.o", "-o", "bench")
    subprocess.run([folder / "bench"], check=True)
    cc("-shared", "-Wl,-z,defs", "lookup.o", "instrumented.o", "scan_abi.o", "query_abi.o",
       "-o", "trial.so")
    cc("-shared", "-Wl,-z,defs", "0294.o", "031F.o", OLD / "overlay_u3bd_lookup_fullstate.c",
       OLD / "overlay_u3bd_in_grid_031f.c", "-o", "oracle.so")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("assertions required")
    with tempfile.TemporaryDirectory() as temp:
        build(Path(temp))
        sys.path.insert(0, str(ROOT / "tests/recovered"))
        import differential
        differential.run(Path(temp))
