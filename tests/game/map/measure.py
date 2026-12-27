"""Measure code by object and by independently rooted entry points (GNU tools)."""
from collections import Counter
from pathlib import Path
import subprocess
import tempfile

from run import FLAGS, SOURCES

ROOTS = {
    "031F": ("pr_ovl_03bd_031f", "map_in_grid", "trial_grid"),
    "047B": ("pr_u3bd_entry2", "map_nibble", "trial_047b"),
    "0350": ("pr_u3bd_entry3", "map_field", "trial_0350"),
    "0294": ("pr_ovl_0068_0294", "map_scan", "trial_injected"),
}


def sections(obj):
    sizes = Counter()
    for line in subprocess.check_output(["size", "-A", "-d", obj], text=True).splitlines():
        if line.startswith("."):
            key, size, *_ = line.split()
            sizes[key] += int(size)
    return sizes


def total(sizes, prefix):
    return sum(n for key, n in sizes.items() if key.startswith(prefix))


def measure(folder, extra):
    objects = []
    for name, source in [*SOURCES.items(), ("instrumented", SOURCES["scan"])]:
        obj = folder / (name + ".o")
        rename = ["-Dmap_scan=observed_scan"] if name in ("scan_abi", "instrumented") else []
        if name == "instrumented":
            rename.append("-Dmap_field=boundary_field")
        subprocess.run(["cc", *FLAGS, "-ffunction-sections", "-fdata-sections",
                        *extra, *rename, "-c", source, "-o", obj], check=True)
        objects.append(obj)
        sizes = sections(obj)
        entries = {sym: sizes[".text." + sym] for group in ROOTS.values() for sym in group
                   if ".text." + sym in sizes}
        code = total(sizes, ".text")
        print(name, len(source.read_text().splitlines()), "lines;", code, "text;",
              total(sizes, ".rodata"), "rodata;", entries, "other text", code - sum(entries.values()))

    print("reachable text/rodata: original, typed core, typed at original ABI")
    retained = folder / "retained.o"
    for label, rows in [(k, [v]) for k, v in ROOTS.items()] + [("union", ROOTS.values())]:
        counts = []
        for roots in zip(*rows):
            flags = [arg for root in roots for arg in ("-u", root)]
            subprocess.run(["ld", "-r", "--gc-sections", *flags, *objects, "-o", retained],
                           check=True)
            sizes = sections(retained)
            counts.append((total(sizes, ".text"), total(sizes, ".rodata")))
        print(label, *counts)


if __name__ == "__main__":
    print(subprocess.check_output(["cc", "--version"], text=True).splitlines()[0])
    with tempfile.TemporaryDirectory() as temp:
        for extra in ([], ["-fno-inline", "-fno-ipa-cp", "-fno-ipa-sra", "-fno-ipa-icf"]):
            print("O2, function and data sections", *extra)
            measure(Path(temp), extra)
