"""Status-contract injection probe for OVL_007F_0294 (media-free; separate from the registered checker's cases)."""
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


class U7fNumberStatusProbeTest(unittest.TestCase):
    def test_every_callee_status_maps_per_the_contract(self):
        with tempfile.TemporaryDirectory() as directory:
            binary = Path(directory) / "probe"
            build = subprocess.run(
                ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-I", str(ROOT / "include"),
                 str(ROOT / "tests/recovered/u7f_number_0294_status_probe.c"),
                 str(ROOT / "src/recovered/overlay_u7f_number_0294_cpu.c"), "-o", str(binary)],
                capture_output=True, text=True, timeout=60)
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            result = subprocess.run([str(binary)], capture_output=True, text=True, timeout=30)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertIn("STATUS_PROBES PASS: RETURN control (18 calls, 16 sites, 10 callees) + 59 injections "
                          "(TRANSFER 8, EXIT 6, CALLEE 45)", result.stdout)


if __name__ == "__main__":
    unittest.main()
