#!/usr/bin/env python3
"""Decide whether two versions of one C routine compile to the same machine code.

    same_code.py OLD.c NEW.c [--cc gcc] [--json] [--no-o0] [-I DIR ...]

Both sources are compiled with ONE compiler and ONE fixed set of flags and their object
files are compared as follows (not a general linker equivalence check):

  compared   allocated section attributes and contents (.text, .rodata*, .data*, ...),
             using size instead of contents for NOBITS sections such as .bss; RELA
             relocations (offset, type, target, addend); defined non-local and undefined
             symbols with section, value, size, type, binding and visibility.
  rejected   duplicate or grouped allocated sections (identity by name is insufficient).
  ignored    debug information (-g0), the compiler ident string (.comment), file names, the
             names of local symbols (a rename of a static function or variable) and the
             order of the symbol table.
  file name  both sources are copied to a directory of their own under the same name
             "unit.c", so __FILE__ is the same.
  __LINE__   only assert uses it in this project. A stand-in <assert.h>
             (tools/readable/shim/assert.h) passes only __func__ to the failure call, so
             moving a line does not change the code while the asserted expression is still
             compiled and compared. __LINE__ used anywhere else is a real difference.

The result for -std=c11 -O2 is the proof. -O0 is run as well and reported as information.
Exit status: 0 SAME, 1 DIFFERENT, 2 a source did not compile or the tool failed.
"""
import argparse
from collections import namedtuple
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SHIM = os.path.join(ROOT, "tools", "readable", "shim")
DEFAULT_INCLUDES = [os.path.join(ROOT, "include"), os.path.join(ROOT, "src", "recovered"),
                    os.path.join(ROOT, "src", "readable")]
# One fixed set of flags. Only the optimisation level is chosen by the caller.
BASE_FLAGS = ["-std=c11", "-g0", "-fno-ident", "-fno-pic", "-fno-pie", "-fno-lto", "-w",
              "-fno-asynchronous-unwind-tables", "-fno-stack-protector", "-fcf-protection=none",
              "-fno-stack-clash-protection", "-U_FORTIFY_SOURCE", "-c"]
SHF_ALLOC, SHF_INFO_LINK, SHF_GROUP = 0x2, 0x40, 0x200
SHT_NOBITS, SHT_RELA, SHT_SYMTAB = 8, 4, 2
SectionAttrs = namedtuple("SectionAttrs", "type flags alignment entsize link info")
Symbol = namedtuple("Symbol", "name section value size type binding visibility other")


def _read(path):
    with open(path, "rb") as fh:
        return fh.read()


class ToolError(Exception):
    pass


def compiler_identity(cc):
    try:
        version = subprocess.run([cc, "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0]
        machine = subprocess.run([cc, "-dumpmachine"], capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError) as exc:
        raise ToolError("cannot run compiler %r: %s" % (cc, exc))
    return {"cc": cc, "version": version, "target": machine}


# Second view: every static function is inlined, so that moving code between helper
# functions (which changes the compiler's inlining choices) does not hide whether the
# computation is the same. Used only when the plain -O2 objects differ.
INLINE_ALL = ["-finline-limit=100000", "-fno-ipa-cp", "-fno-ipa-sra", "-fno-ipa-icf", "-fno-partial-inlining",
              "-fno-ipa-cp-clone", "--param=max-inline-insns-single=100000", "--param=max-inline-insns-auto=100000",
              "--param=inline-unit-growth=1000000", "--param=large-function-growth=1000000",
              "--param=large-function-insns=1000000", "--param=large-stack-frame-growth=1000000",
              "--param=large-unit-insns=10000000", "--param=early-inlining-insns=1000"]


def compile_one(cc, source, workdir, opt, includes):
    """Copy `source` to workdir/unit.c and compile it; returns the object file path."""
    os.makedirs(workdir)
    unit = os.path.join(workdir, "unit.c")
    shutil.copyfile(source, unit)
    obj = os.path.join(workdir, "unit.o")
    cmd = [cc] + BASE_FLAGS + (opt.split() if " " in opt else [opt]) + ["-isystem", SHIM, "-ffile-prefix-map=%s=." % workdir]
    for inc in [os.path.dirname(os.path.abspath(source))] + includes:
        cmd += ["-I", inc]
    cmd += [unit, "-o", obj]
    done = subprocess.run(cmd, capture_output=True, text=True, cwd=workdir)
    if done.returncode != 0:
        raise ToolError("%s did not compile (%s):\n%s" % (source, opt, done.stderr.strip()))
    return obj, cmd


# ------------------------------------------------------------------ ELF64 little endian

class Elf:
    def __init__(self, path):
        data = _read(path)
        if data[:4] != b"\x7fELF" or data[4] != 2 or data[5] != 1:
            raise ToolError("%s: only ELF64 little endian objects are supported" % path)
        self.data = data
        shoff, = struct.unpack_from("<Q", data, 0x28)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x3A)
        self.sections = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
                "<IIQQQQIIQQ", data, shoff + i * shentsize)
            self.sections.append(dict(index=i, name_off=name, type=typ, flags=flags, off=off, size=size,
                                      link=link, info=info, align=align, entsize=entsize))
        strtab = self.sections[shstrndx]
        for s in self.sections:
            s["name"] = self.cstr(strtab["off"], s["name_off"])
        self.symbols = []
        for s in self.sections:
            if s["type"] == SHT_SYMTAB:
                names = self.sections[s["link"]]
                for k in range(s["size"] // 24):
                    n, info, other, shndx, value, size = struct.unpack_from("<IBBHQQ", data, s["off"] + k * 24)
                    self.symbols.append(dict(name=self.cstr(names["off"], n), bind=info >> 4, type=info & 15,
                                             shndx=shndx, value=value, size=size, other=other))

    def cstr(self, base, off):
        start = base + off
        return self.data[start:self.data.index(b"\0", start)].decode("latin-1")

    def section_name(self, shndx):
        if shndx == 0:
            return "UND"
        if shndx >= 0xFF00:  # Keep special indices such as ABS and COMMON distinct.
            return "SHN_%04X" % shndx
        return self.sections[shndx]["name"]

    def symbol_key(self, index):
        """A name for a relocation target that does not depend on local names."""
        sym = self.symbols[index]
        if sym["bind"] != 0 or sym["shndx"] == 0:        # global, weak or undefined
            return "sym:" + sym["name"]
        if sym["type"] == 3:                              # section symbol
            return "sec:" + self.section_name(sym["shndx"])
        return "local:%s+%d" % (self.section_name(sym["shndx"]), sym["value"])


def normalise(path):
    elf = Elf(path)
    model = {"sections": {}, "relocations": {}, "exports": [], "undefined": []}
    for s in elf.sections:
        if not (s["flags"] & SHF_ALLOC) or s["type"] == SHT_RELA:
            continue
        # Section names are our identities. Do not overwrite a duplicate or lose a
        # group's signature (stored outside the allocated section in SHT_GROUP).
        if s["name"] in model["sections"] or s["flags"] & SHF_GROUP:
            raise ToolError("duplicate or grouped allocated section: %s" % s["name"])
        link = elf.section_name(s["link"]) if s["link"] else None
        info = elf.section_name(s["info"]) if s["flags"] & SHF_INFO_LINK else s["info"]
        attrs = SectionAttrs(s["type"], s["flags"], s["align"], s["entsize"], link, info)
        payload = s["size"] if s["type"] == SHT_NOBITS else elf.data[s["off"]:s["off"] + s["size"]]
        model["sections"][s["name"]] = (attrs, payload)
    for s in elf.sections:
        if s["type"] != SHT_RELA:
            continue
        target = elf.sections[s["info"]]
        if not (target["flags"] & SHF_ALLOC):
            continue
        rows = []
        for k in range(s["size"] // 24):
            off, info, addend = struct.unpack_from("<QQq", elf.data, s["off"] + k * 24)
            rows.append((off, info & 0xFFFFFFFF, elf.symbol_key(info >> 32), addend))
        model["relocations"][target["name"]] = rows
    for sym in elf.symbols:
        if sym["shndx"] == 0 and sym["name"]:
            group = "undefined"
        elif sym["shndx"] != 0 and sym["bind"] != 0:
            group = "exports"
        else:
            continue  # Null symbol and local definitions; local targets use symbol_key.
        # st_other includes processor-specific bits in addition to visibility.
        model[group].append(Symbol(sym["name"], elf.section_name(sym["shndx"]), sym["value"], sym["size"],
                                   sym["type"], sym["bind"], sym["other"] & 3, sym["other"] & ~3))
    model["exports"].sort()
    model["undefined"].sort()
    return model


# ------------------------------------------------------------------ comparison

def disassembly(path):
    try:
        out = subprocess.run(["objdump", "-d", "-M", "intel", "--no-show-raw-insn", "-w", path],
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError):
        return None
    lines = []
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+(.*)", line)
        if m:
            lines.append((int(m.group(1), 16), re.sub(r"<[^>]*>", "<>", m.group(2)).strip()))
    return lines


def first_difference(old, new, old_obj, new_obj):
    """Returns a short text for the first difference, or None."""
    symbols = (("exports", "exported"), ("undefined", "undefined"))
    for group, label in symbols:
        before = [sym.name for sym in old[group]]
        after = [sym.name for sym in new[group]]
        if before != after:
            return "%s names differ: old %s, new %s" % (label, before, after)
    names = sorted(set(old["sections"]) | set(new["sections"]), key=lambda n: (n != ".text", n))
    for name in names:
        a, b = old["sections"].get(name), new["sections"].get(name)
        if a is None or b is None:
            return "section %s exists only in the %s object" % (name, "new" if a is None else "old")
        if a == b:
            continue
        for field, x, y in zip(SectionAttrs._fields, a[0], b[0]):
            if x != y:
                return "section %s %s differs: old %s, new %s" % (name, field, x, y)
        if a[0].type == SHT_NOBITS:
            return "section %s size differs: old %s, new %s" % (name, a[1], b[1])
        ba, bb = a[1], b[1]
        at = next((i for i in range(min(len(ba), len(bb))) if ba[i] != bb[i]), min(len(ba), len(bb)))
        text = "section %s differs at offset 0x%X (old %d bytes, new %d bytes)" % (name, at, len(ba), len(bb))
        if name == ".text":
            da, db = disassembly(old_obj), disassembly(new_obj)
            if da is not None and db is not None:
                for x, y in zip(da, db):
                    if x[1] != y[1]:
                        return text + "; first different instruction: old %04x: %s | new %04x: %s" % (x[0], x[1], y[0], y[1])
                if len(da) != len(db):
                    return text + "; the instruction streams have different lengths (old %d, new %d)" % (len(da), len(db))
        return text
    for group, label in symbols:
        for before, after in zip(old[group], new[group]):
            for field, x, y in zip(Symbol._fields, before, after):
                if x != y:
                    return "%s symbol %s differs for %s: old %s, new %s" % (label, field, before.name, x, y)
    for name in sorted(set(old["relocations"]) | set(new["relocations"])):
        a, b = old["relocations"].get(name, []), new["relocations"].get(name, [])
        if a != b:
            for x, y in zip(a, b):
                if x != y:
                    return "relocation in %s differs: old %s, new %s (offset, type, target, addend)" % (name, x, y)
            return "relocations in %s differ in number: old %d, new %d" % (name, len(a), len(b))
    return None


def compare_at(cc, old_src, new_src, opt, includes, keep=None):
    tmp = tempfile.mkdtemp(prefix="same_code.", dir=os.environ.get("SAME_CODE_TMP") or None)
    try:
        old_obj, cmd = compile_one(cc, old_src, os.path.join(tmp, "old"), opt, includes)
        new_obj, _ = compile_one(cc, new_src, os.path.join(tmp, "new"), opt, includes)
        old, new = normalise(old_obj), normalise(new_obj)
        diff = first_difference(old, new, old_obj, new_obj)
        text = new["sections"].get(".text", (None, b""))[1]
        return {"opt": opt, "result": "SAME" if diff is None else "DIFFERENT", "first_difference": diff,
                "text_bytes": len(text), "text_sha256": hashlib.sha256(text).hexdigest(),
                "exports": [sym.name for sym in new["exports"]],
                "flags": " ".join(c if c != "-ffile-prefix-map=%s=." % os.path.join(tmp, "old") else "-ffile-prefix-map=DIR=." for c in cmd[1:-3]
                                  if not c.startswith("-I") and not c.startswith("/"))}
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


def compare(cc, old_src, new_src, includes=None, also_o0=True):
    includes = list(includes or []) + DEFAULT_INCLUDES
    result = {"compiler": compiler_identity(cc), "old": old_src, "new": new_src,
              "old_sha256": hashlib.sha256(_read(old_src)).hexdigest(),
              "new_sha256": hashlib.sha256(_read(new_src)).hexdigest()}
    main = compare_at(cc, old_src, new_src, "-O2", includes)
    result.update(main)
    if also_o0:
        o0 = compare_at(cc, old_src, new_src, "-O0", includes)
        result["info_O0"] = {"result": o0["result"], "first_difference": o0["first_difference"]}
        if main["result"] != "SAME":
            # information for a human: is the difference only the compiler's choice of what to inline?
            ia = compare_at(cc, old_src, new_src, "-O2 " + " ".join(INLINE_ALL), includes)
            result["info_inline_all"] = {"result": ia["result"], "first_difference": ia["first_difference"]}
    return result


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("old")
    ap.add_argument("new")
    ap.add_argument("--cc", default=os.environ.get("SAME_CODE_CC", "gcc"))
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--no-o0", action="store_true", help="skip the informational -O0 run")
    ap.add_argument("-I", dest="includes", action="append", default=[])
    args = ap.parse_args(argv)
    try:
        r = compare(args.cc, args.old, args.new, args.includes, not args.no_o0)
    except ToolError as exc:
        print("ERROR:", exc, file=sys.stderr)
        return 2
    if args.json:
        print(json.dumps(r, indent=2))
    else:
        print("%s  (-std=c11 -O2)" % r["result"])
        if r["first_difference"]:
            print("first difference:", r["first_difference"])
        print("compiler: %s [%s]" % (r["compiler"]["version"], r["compiler"]["target"]))
        print("flags: %s %s" % (r["compiler"]["cc"], r["flags"]))
        print(".text: %d bytes, sha256 %s; exports %s" % (r["text_bytes"], r["text_sha256"][:16], ", ".join(r["exports"])))
        if "info_inline_all" in r:
            print("-O2 with every static function inlined (information only): %s%s" % (r["info_inline_all"]["result"],
                  "; " + r["info_inline_all"]["first_difference"] if r["info_inline_all"]["first_difference"] else ""))
        if "info_O0" in r:
            print("-O0 (information only): %s%s" % (r["info_O0"]["result"],
                  "; " + r["info_O0"]["first_difference"] if r["info_O0"]["first_difference"] else ""))
    return 0 if r["result"] == "SAME" else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
