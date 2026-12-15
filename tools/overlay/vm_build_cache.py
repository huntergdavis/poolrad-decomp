#!/usr/bin/env python3
# NOT_A_ROW_CHECKER: optional content-addressed per-object C compiler cache and parallel linker
"""Parallel per-object C builder with optional content-addressed object caching.

Design invariants (compile-only cache; NEVER caches verdicts or test results):
  1. Opt-in isolated cache only: caching activates ONLY when an explicit
     cache_dir is supplied or POOLRAD_OBJ_CACHE is set (and POOLRAD_NO_OBJ_CACHE
     is not truthy). There is no shared global default cache directory.
  2. Fresh per-build content-addressed cache key per translation unit (never
     memoized across builds, so same-path compiler/wrapper edits invalidate):
       sha256(
         schema_version
         + invoked compiler path, resolved path & executable SHA-256
         + compiler --version + target triple (-dumpmachine) + host arch/platform
         + exact ordered compiler flags
         + full preprocessed translation unit (gcc -E, including all transitive
           project & system headers and normalized linemarkers)
       )
  3. Integrity & clean fallback: misses compile into a private temporary
     directory first so genuine compile errors propagate directly without stale
     reuse, and cache-directory write failures fall back cleanly to linking the
     private temp object. Cached .o files are verified against ASCII hex
     .o.sha256 sidecars; corrupt or non-ASCII digests are treated as misses,
     rebuilt, and re-stored cleanly.
  4. Fresh isolated link: every invocation performs a fresh link of ONLY the
     caller's exact ordered object list into a private output shared library.
"""

from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import tempfile
import time
import uuid

SCHEMA_VERSION = "vm_build_cache_v1"
DEFAULT_FLAGS = ("-std=c11", "-O2", "-fPIC", "-Wall", "-Wextra", "-Werror")
_HEX_CHARS = frozenset("0123456789abcdefABCDEF")


def _file_sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1 << 16), b""):
            h.update(chunk)
    return h.hexdigest()


def compiler_identity(compiler: str) -> dict:
    """Compute a fresh toolchain/target fingerprint for compiler (no cross-build memoization)."""
    resolved = shutil.which(compiler) or compiler
    invoked_path = Path(resolved)
    real_path = invoked_path.resolve()
    invoked_sha = _file_sha256(invoked_path) if invoked_path.is_file() else "missing"
    bin_sha = _file_sha256(real_path) if real_path.is_file() else "missing"
    ver = subprocess.check_output([compiler, "--version"], text=True).strip()
    try:
        triple = subprocess.check_output([compiler, "-dumpmachine"], text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        triple = platform.machine()
    return {
        "compiler": compiler,
        "invoked_path": str(invoked_path),
        "invoked_sha256": invoked_sha,
        "resolved_path": str(real_path),
        "binary_sha256": bin_sha,
        "version_line": ver.splitlines()[0] if ver else compiler,
        "target_triple": triple,
        "machine": platform.machine(),
        "platform": sys.platform,
    }


def resolve_cache_dir(cache_dir=None):
    if os.environ.get("POOLRAD_NO_OBJ_CACHE", "").strip().lower() in ("1", "true", "yes"):
        return None
    if cache_dir is not None:
        return Path(cache_dir)
    env = os.environ.get("POOLRAD_OBJ_CACHE", "").strip()
    return Path(env) if env else None


def _preprocess_bytes(
    src: Path,
    *,
    root: Path,
    compiler: str,
    flags: tuple,
    include_dirs: tuple,
) -> bytes:
    inc_args = []
    for inc in include_dirs:
        inc_args.extend(["-I", str(inc)])
    # Use -E (with linemarkers) so transitive header contents, macro expansions,
    # and __LINE__/__FILE__ positions are all captured. Normalize root path only
    # inside linemarker lines so keys are portable across checkouts of the same tree.
    pp_cmd = [compiler, "-E", *flags, *inc_args, str(src)]
    raw = subprocess.check_output(pp_cmd)
    root_bytes = str(root.resolve()).encode("utf-8")
    out_lines = []
    for line in raw.splitlines(keepends=True):
        if line.startswith(b"# "):
            line = line.replace(root_bytes, b"<ROOT>")
        out_lines.append(line)
    return b"".join(out_lines)


def object_cache_key(
    src: Path,
    *,
    root: Path,
    compiler: str,
    flags: tuple,
    include_dirs: tuple,
    target_override: str = None,
    toolchain: dict = None,
) -> str:
    tc = dict(toolchain if toolchain is not None else compiler_identity(compiler))
    if target_override is not None:
        tc["target_triple"] = target_override
    pp_bytes = _preprocess_bytes(
        src, root=root, compiler=compiler, flags=flags, include_dirs=include_dirs
    )
    h = hashlib.sha256()
    h.update(SCHEMA_VERSION.encode("utf-8"))
    h.update(b"\0")
    h.update(json.dumps(tc, sort_keys=True, separators=(",", ":")).encode("utf-8"))
    h.update(b"\0")
    h.update(json.dumps(list(flags), separators=(",", ":")).encode("utf-8"))
    h.update(b"\0")
    h.update(pp_bytes)
    return h.hexdigest()


def _read_verified_cached_object(obj_path: Path, sha_path: Path) -> bool:
    try:
        if not (obj_path.is_file() and sha_path.is_file()):
            return False
        raw_sha = sha_path.read_bytes()
        expected = raw_sha.decode("ascii").strip()
        if len(expected) != 64 or not all(ch in _HEX_CHARS for ch in expected):
            return False
        data = obj_path.read_bytes()
        if not data:
            return False
        return hashlib.sha256(data).hexdigest() == expected.lower()
    except (OSError, UnicodeDecodeError, ValueError):
        return False


def _best_effort_unlink(path: Path) -> None:
    """Best-effort file cleanup that never raises PermissionError/OSError or masks prior errors."""
    try:
        path.unlink(missing_ok=True)
    except OSError:
        pass


def _store_cached_object(tmp_obj: Path, obj_path: Path, sha_path: Path) -> bool:
    """Atomically publish a freshly compiled temp object inside cache_dir."""
    nonce = f"{os.getpid()}.{uuid.uuid4().hex}"
    tmp_sha = sha_path.with_name(f".{sha_path.name}.{nonce}.tmp")
    try:
        digest = _file_sha256(tmp_obj)
        tmp_sha.write_bytes((digest + "\n").encode("ascii"))
        os.replace(tmp_obj, obj_path)
        os.replace(tmp_sha, sha_path)
        return True
    except OSError:
        _best_effort_unlink(tmp_obj)
        _best_effort_unlink(tmp_sha)
        return False


def build_shared_object(
    sources,
    out_so: Path,
    *,
    root: Path,
    include_dirs=None,
    flags=DEFAULT_FLAGS,
    compiler: str = "gcc",
    cache_dir=None,
    workers: int = None,
    target_override: str = None,
) -> dict:
    """Compile each C source in parallel (reusing verified cached .o when enabled) and link out_so fresh."""
    t_start = time.monotonic()
    root = Path(root).resolve()
    out_so = Path(out_so).resolve()
    flags = tuple(flags)
    if include_dirs is None:
        include_dirs = (root / "include",)
    else:
        include_dirs = tuple(Path(d).resolve() for d in include_dirs)

    try:
        resolved_sources = []
        seen = set()
        for s in sources:
            p = Path(s)
            p = p.resolve() if p.is_absolute() else (root / p).resolve()
            if p not in seen:
                seen.add(p)
                resolved_sources.append(p)

        # Fresh per-build toolchain fingerprint (never memoized across builds).
        tc = compiler_identity(compiler)
        if target_override is not None:
            tc["target_triple"] = target_override

        cdir = resolve_cache_dir(cache_dir)
        fallback_reason = None
        if cdir is not None:
            try:
                cdir.mkdir(parents=True, exist_ok=True)
                probe = cdir / f".probe.{os.getpid()}.{uuid.uuid4().hex}"
                probe.write_bytes(b"ok")
                probe.unlink()
            except OSError as exc:
                fallback_reason = f"cache_unwritable:{exc.errno}"
                cdir = None

        cpu_cap = min(os.cpu_count() or 1, 8)
        max_workers = workers if workers is not None else cpu_cap
        max_workers = max(1, min(max_workers, cpu_cap, len(resolved_sources) or 1))

        inc_args = []
        for inc in include_dirs:
            inc_args.extend(["-I", str(inc)])

        with tempfile.TemporaryDirectory(prefix="pr-obj-") as tmp:
            tmp_path = Path(tmp)

            def compile_one(idx_src):
                idx, src = idx_src
                local_obj = tmp_path / f"u{idx:04d}_{src.stem}.o"
                if cdir is not None:
                    key = object_cache_key(
                        src,
                        root=root,
                        compiler=compiler,
                        flags=flags,
                        include_dirs=include_dirs,
                        target_override=target_override,
                        toolchain=tc,
                    )
                    obj_path = cdir / f"{key}.o"
                    sha_path = cdir / f"{key}.o.sha256"
                    if _read_verified_cached_object(obj_path, sha_path):
                        return idx, obj_path, True, key

                    tmp_obj = cdir / f".{key}.{os.getpid()}.{uuid.uuid4().hex}.tmp.o"
                    try:
                        subprocess.run(
                            [compiler, *flags, *inc_args, "-c", str(src), "-o", str(tmp_obj)],
                            check=True,
                        )
                    except (OSError, subprocess.CalledProcessError):
                        # Best-effort discard of partial cache temp (never mask error or block
                        # private retry when cache_dir becomes read-only mid-compile).
                        _best_effort_unlink(tmp_obj)
                        subprocess.run(
                            [compiler, *flags, *inc_args, "-c", str(src), "-o", str(local_obj)],
                            check=True,
                        )
                        return idx, local_obj, False, key
                    if _store_cached_object(tmp_obj, obj_path, sha_path):
                        return idx, obj_path, False, key
                    _best_effort_unlink(tmp_obj)
                    subprocess.run(
                        [compiler, *flags, *inc_args, "-c", str(src), "-o", str(local_obj)],
                        check=True,
                    )
                    return idx, local_obj, False, key

                subprocess.run(
                    [compiler, *flags, *inc_args, "-c", str(src), "-o", str(local_obj)],
                    check=True,
                )
                return idx, local_obj, False, None

            t_comp0 = time.monotonic()
            if max_workers == 1:
                results = [compile_one(item) for item in enumerate(resolved_sources)]
            else:
                with ThreadPoolExecutor(max_workers=max_workers) as ex:
                    results = list(ex.map(compile_one, enumerate(resolved_sources)))
            results.sort(key=lambda x: x[0])
            t_comp = time.monotonic() - t_comp0

            ordered_objs = [str(r[1]) for r in results]
            hits = sum(1 for r in results if r[2])
            misses = len(results) - hits

            t_link0 = time.monotonic()
            out_so.parent.mkdir(parents=True, exist_ok=True)
            tmp_so = out_so.with_name(f".{out_so.name}.{os.getpid()}.{uuid.uuid4().hex}.tmp")
            link_cmd = [compiler, "-shared", "-fPIC", *ordered_objs, "-o", str(tmp_so)]
            try:
                subprocess.run(link_cmd, check=True)
                os.replace(tmp_so, out_so)
            except BaseException:
                _best_effort_unlink(tmp_so)
                raise
            t_link = time.monotonic() - t_link0
    except BaseException:
        # Protect all setup/identity/compile/link stages: never leave a previously
        # successful output binary at out_so after a failed build, while preserving errors.
        _best_effort_unlink(out_so)
        raise

    return {
        "schema": SCHEMA_VERSION,
        "toolchain": tc,
        "cache_enabled": cdir is not None,
        "cache_dir": str(cdir) if cdir is not None else None,
        "fallback_reason": fallback_reason,
        "workers": max_workers,
        "total_objects": len(results),
        "objects_hit": hits,
        "objects_compiled": misses,
        "compile_s": round(t_comp, 4),
        "link_s": round(t_link, 4),
        "total_s": round(time.monotonic() - t_start, 4),
    }
