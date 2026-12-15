#!/usr/bin/env python3
# NOT_A_ROW_CHECKER: unit tests for optional content-addressed per-object C build cache
import ctypes as ct
import os
from pathlib import Path
import stat
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools" / "overlay"))
import vm_build_cache as vbc  # noqa: E402


class VmBuildCacheTest(unittest.TestCase):
    def _make_project(self, root: Path):
        inc = root / "include"
        src = root / "src"
        inc.mkdir()
        src.mkdir()
        (inc / "inner.h").write_text("#define INNER_VAL 7\n")
        (inc / "outer.h").write_text('#include "inner.h"\nint add_vals(int x);\n')
        (src / "a.c").write_text('#include "outer.h"\nint add_vals(int x) { return x + INNER_VAL; }\n')
        (src / "b.c").write_text('#include "outer.h"\nint call_add(int x) { return add_vals(x) * 2; }\n')
        return inc, src

    def test_opt_in_default_is_uncached(self):
        with tempfile.TemporaryDirectory(prefix="test-vbc-default-") as tmp:
            root = Path(tmp)
            self._make_project(root)
            old_env = os.environ.pop("POOLRAD_OBJ_CACHE", None)
            try:
                so = root / "lib.so"
                st = vbc.build_shared_object(["src/a.c", "src/b.c"], so, root=root, workers=2)
                self.assertFalse(st["cache_enabled"])
                self.assertIsNone(st["cache_dir"])
                self.assertEqual(st["objects_hit"], 0)
                self.assertEqual(st["objects_compiled"], 2)
                self.assertEqual(ct.CDLL(str(so)).call_add(3), 20)
            finally:
                if old_env is not None:
                    os.environ["POOLRAD_OBJ_CACHE"] = old_env

    def test_cold_warm_invalidation_and_corrupt_recovery(self):
        with tempfile.TemporaryDirectory(prefix="test-vbc-") as tmp:
            root = Path(tmp)
            inc, src = self._make_project(root)
            cache = root / "isolated-reviewer-cache"

            # 1. Cold build populates isolated cache.
            so1 = root / "lib1.so"
            s1 = vbc.build_shared_object(["src/a.c", "src/b.c"], so1, root=root, cache_dir=cache, workers=2)
            self.assertTrue(s1["cache_enabled"])
            self.assertEqual(s1["objects_hit"], 0)
            self.assertEqual(s1["objects_compiled"], 2)
            self.assertEqual(ct.CDLL(str(so1)).call_add(3), 20)

            # 2. Warm build hits both objects and performs a fresh link.
            so2 = root / "lib2.so"
            s2 = vbc.build_shared_object(["src/a.c", "src/b.c"], so2, root=root, cache_dir=cache, workers=2)
            self.assertEqual(s2["objects_hit"], 2)
            self.assertEqual(s2["objects_compiled"], 0)
            self.assertEqual(ct.CDLL(str(so2)).call_add(3), 20)

            # 3. Direct source edit invalidates only the edited TU.
            (src / "b.c").write_text('#include "outer.h"\nint call_add(int x) { return add_vals(x) * 3; }\n')
            so_src = root / "lib_src.so"
            s_src = vbc.build_shared_object(["src/a.c", "src/b.c"], so_src, root=root, cache_dir=cache, workers=2)
            self.assertEqual(s_src["objects_hit"], 1)
            self.assertEqual(s_src["objects_compiled"], 1)
            self.assertEqual(ct.CDLL(str(so_src)).call_add(3), 30)

            # 4. Transitive header macro edit invalidates the dependent TU.
            (inc / "inner.h").write_text("#define INNER_VAL 11\n")
            so3 = root / "lib3.so"
            s3 = vbc.build_shared_object(["src/a.c", "src/b.c"], so3, root=root, cache_dir=cache, workers=2)
            self.assertEqual(s3["objects_hit"], 1)
            self.assertEqual(s3["objects_compiled"], 1)
            self.assertEqual(ct.CDLL(str(so3)).call_add(3), 42)

            # 5. Shared header declaration change invalidates both TUs.
            (inc / "outer.h").write_text('#include "inner.h"\nint add_vals(int x);\nextern int shared_decl;\n')
            so3b = root / "lib3b.so"
            s3b = vbc.build_shared_object(["src/a.c", "src/b.c"], so3b, root=root, cache_dir=cache, workers=2)
            self.assertEqual(s3b["objects_hit"], 0)
            self.assertEqual(s3b["objects_compiled"], 2)
            self.assertEqual(ct.CDLL(str(so3b)).call_add(3), 42)

            # 6. Compiler flag change invalidates both TUs.
            so4 = root / "lib4.so"
            s4 = vbc.build_shared_object(
                ["src/a.c", "src/b.c"], so4, root=root,
                flags=("-std=c11", "-O1", "-fPIC", "-Wall", "-Wextra", "-Werror"),
                cache_dir=cache, workers=2,
            )
            self.assertEqual(s4["objects_hit"], 0)
            self.assertEqual(s4["objects_compiled"], 2)
            self.assertEqual(ct.CDLL(str(so4)).call_add(3), 42)

            # 7. Target triple change invalidates both TUs.
            so5 = root / "lib5.so"
            s5 = vbc.build_shared_object(
                ["src/a.c", "src/b.c"], so5, root=root,
                cache_dir=cache, workers=2, target_override="synthetic-other-target",
            )
            self.assertEqual(s5["objects_hit"], 0)
            self.assertEqual(s5["objects_compiled"], 2)
            self.assertEqual(ct.CDLL(str(so5)).call_add(3), 42)

            # 8. Corrupt cached .o file is detected by digest check and cleanly recompiled.
            key_a = vbc.object_cache_key(
                src / "a.c", root=root, compiler="gcc", flags=vbc.DEFAULT_FLAGS,
                include_dirs=(inc,),
            )
            (cache / f"{key_a}.o").write_bytes(b"CORRUPT_NOT_ELF")
            so6 = root / "lib6.so"
            s6 = vbc.build_shared_object(["src/a.c", "src/b.c"], so6, root=root, cache_dir=cache, workers=2)
            self.assertEqual(s6["objects_hit"], 1)
            self.assertEqual(s6["objects_compiled"], 1)
            self.assertEqual(ct.CDLL(str(so6)).call_add(3), 42)

    def test_clean_fallbacks(self):
        with tempfile.TemporaryDirectory(prefix="test-vbc-fb-") as tmp:
            root = Path(tmp)
            self._make_project(root)
            cache = root / "ro-cache"
            cache.mkdir()
            # 1. POOLRAD_NO_OBJ_CACHE disables caching cleanly.
            old_env = os.environ.get("POOLRAD_NO_OBJ_CACHE")
            try:
                os.environ["POOLRAD_NO_OBJ_CACHE"] = "1"
                so1 = root / "lib1.so"
                s1 = vbc.build_shared_object(["src/a.c", "src/b.c"], so1, root=root, cache_dir=cache, workers=2)
                self.assertFalse(s1["cache_enabled"])
                self.assertEqual(s1["objects_hit"], 0)
                self.assertEqual(ct.CDLL(str(so1)).call_add(3), 20)
            finally:
                if old_env is None:
                    os.environ.pop("POOLRAD_NO_OBJ_CACHE", None)
                else:
                    os.environ["POOLRAD_NO_OBJ_CACHE"] = old_env

            # 2. Unwritable cache dir falls back cleanly without failing the build.
            os.chmod(cache, stat.S_IRUSR | stat.S_IXUSR)
            try:
                so2 = root / "lib2.so"
                s2 = vbc.build_shared_object(["src/a.c", "src/b.c"], so2, root=root, cache_dir=cache, workers=2)
                if os.geteuid() != 0:
                    self.assertFalse(s2["cache_enabled"])
                    self.assertIsNotNone(s2["fallback_reason"])
                self.assertEqual(ct.CDLL(str(so2)).call_add(3), 20)
            finally:
                os.chmod(cache, stat.S_IRWXU)


if __name__ == "__main__":
    unittest.main()
