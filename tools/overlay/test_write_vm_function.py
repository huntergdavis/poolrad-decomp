"""Regression for collisions between development fixtures and registered checkers."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

import check_checker_builds as registry
import write_vm_function as writer


class WriterDiscoveryTest(unittest.TestCase):
    def test_collision_fixture_yields_to_registered_checker(self):
        row = "RES_0464_1B52"
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for directory in ("src/recovered", "include/poolrad/recovered", "docs/re", "tools/overlay"):
                (root / directory).mkdir(parents=True)
            folder = root / "tools/overlay"
            sentinel = root / "src/recovered/res_0464_1b52_cpu.c"
            sentinel.write_text("preserve me\n")
            profile = folder / "checker_execution_profiles.json"
            profile.write_text("{}")
            with patch.object(writer.lifter, "ROOT", root), patch.object(sys, "argv", ["writer", row]), \
                 patch.object(writer.lifter, "load_binary_catalog", return_value={"functions": {row: {}}}), \
                 patch.object(writer.lifter, "lift_batch"), patch.object(writer.subprocess, "run") as run:
                writer.main()
                fixture = folder / "res_0464_1b52_2_cpu_audit.py"
                self.assertTrue(fixture.is_file())
                self.assertNotIn(row, registry.discover(root))
                writer.main()
                self.assertEqual(run.call_args.args[0], [sys.executable, str(fixture)])
                specialized = folder / "specialized.py"
                specialized.write_text(f"CHECKER_ROWS = ({row!r},)\n")
                profile.write_text(json.dumps({"tools/overlay/specialized.py": {"args": ["--unicorn"]}}))
                run.reset_mock()
                writer.main()
                run.assert_called_once_with([sys.executable, str(specialized), "--unicorn"], cwd=root, check=True)
                self.assertEqual(registry.discover(root)[row], [specialized.relative_to(root)])
            self.assertEqual(sentinel.read_text(), "preserve me\n")


if __name__ == "__main__":
    unittest.main()
