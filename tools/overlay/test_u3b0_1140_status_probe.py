"""Status-contract injection probe for OVL_03B0_1140 (media-free; separate from the registered checker's cases)."""
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


class U3b0AllocStatusProbeTest(unittest.TestCase):
    def test_every_callee_status_maps_per_the_contract(self):
        with tempfile.TemporaryDirectory() as directory:
            binary = Path(directory) / "probe"
            build = subprocess.run(
                ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-I", str(ROOT / "include"),
                 str(ROOT / "tests/recovered/u3b0_1140_status_probe.c"),
                 str(ROOT / "src/recovered/overlay_u3b0_entry6_1140.c"), "-o", str(binary)],
                capture_output=True, text=True, timeout=60)
            self.assertEqual(build.returncode, 0, build.stdout + build.stderr)
            result = subprocess.run([str(binary)], capture_output=True, text=True, timeout=30)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertIn("STATUS_PROBES PASS: OK control (3 GetMem calls, sites 114A/11A8) + 15 injections "
                          "(RUNERROR 3, TRANSFER 3, CALLEE 9)", result.stdout)


if __name__ == "__main__":
    unittest.main()
