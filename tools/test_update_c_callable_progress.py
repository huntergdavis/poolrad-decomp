import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/update_c_callable_progress.py"


def make_temp_repo(tmp_dir, *, strict_rows=None, backlog_rows=None, progress=None):
    tmp = Path(tmp_dir)
    tools_dir = tmp / "tools"
    docs_re = tmp / "docs/re"
    tools_dir.mkdir(parents=True)
    docs_re.mkdir(parents=True)

    (tools_dir / "update_c_callable_progress.py").write_text(
        SCRIPT.read_text(encoding="utf-8"),
        encoding="utf-8",
    )

    if strict_rows is None:
        strict_rows = [
            ("RES_0709_00A0", "docs/re/a.md"),
            ("OVL_001C_00F4", "docs/re/b.md"),
        ]
    if backlog_rows is None:
        backlog_rows = [
            ("RES_IMAGE_07130", "", "callable"),
            ("OVL_001C_00F4", "0x1c:0x00f4", "callable"),
            ("RTL_0001_0000", "", "library_inferred"),
        ]
    if progress is None:
        progress = {
            "merged_c_callables": len(strict_rows),
            "locked_denominator": 813,
        }

    strict_lines = ["id,evidence_doc"] + [f"{i},{e}" for i, e in strict_rows]
    (docs_re / "strict_full_c_addresses.csv").write_text(
        "\n".join(strict_lines) + "\n", encoding="utf-8"
    )

    backlog_lines = ["id,aliases,kind"] + [
        f"{i},{a},{k}" for i, a, k in backlog_rows
    ]
    (docs_re / "function_backlog_reconciliation.csv").write_text(
        "\n".join(backlog_lines) + "\n", encoding="utf-8"
    )

    (docs_re / "progress.json").write_text(
        json.dumps(progress, indent=2) + "\n", encoding="utf-8"
    )
    return tmp


def run_tool(repo_root, *args):
    return subprocess.run(
        [sys.executable, str(repo_root / "tools/update_c_callable_progress.py"), *args],
        capture_output=True,
        text=True,
        check=False,
    )


class UpdateCallableProgressTests(unittest.TestCase):
    def test_real_repository_passes(self):
        proc = run_tool(ROOT, "--check")
        self.assertEqual(proc.returncode, 0, msg=proc.stderr)

    def test_wrong_count_fails_and_updater_repairs(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                progress={"merged_c_callables": 1, "locked_denominator": 813},
            )
            check = run_tool(repo, "--check")
            self.assertEqual(check.returncode, 1)
            self.assertIn("expected 2", check.stderr)

            update = run_tool(repo)
            self.assertEqual(update.returncode, 0, msg=update.stderr)
            repaired = json.loads(
                (repo / "docs/re/progress.json").read_text(encoding="utf-8")
            )
            self.assertEqual(repaired["merged_c_callables"], 2)
            self.assertEqual(repaired["locked_denominator"], 813)

            recheck = run_tool(repo, "--check")
            self.assertEqual(recheck.returncode, 0, msg=recheck.stderr)

    def test_duplicate_id_fails(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                strict_rows=[
                    ("OVL_001C_00F4", "docs/re/a.md"),
                    ("OVL_001C_00F4", "docs/re/b.md"),
                ],
            )
            proc = run_tool(repo, "--check")
            self.assertEqual(proc.returncode, 1)
            self.assertIn("duplicate ID", proc.stderr)

    def test_two_names_same_routine_fails(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                strict_rows=[
                    ("RES_IMAGE_07130", "docs/re/a.md"),
                    ("RES_0709_00A0", "docs/re/b.md"),
                ],
            )
            proc = run_tool(repo, "--check")
            self.assertEqual(proc.returncode, 1)
            self.assertIn("same routine", proc.stderr)

    def test_unknown_id_fails(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                strict_rows=[("OVL_9999_9999", "docs/re/a.md")],
            )
            proc = run_tool(repo, "--check")
            self.assertEqual(proc.returncode, 1)
            self.assertIn("does not resolve", proc.stderr)

    def test_library_inferred_row_fails(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                strict_rows=[("RTL_0001_0000", "docs/re/a.md")],
            )
            proc = run_tool(repo, "--check")
            self.assertEqual(proc.returncode, 1)
            self.assertIn("library_inferred", proc.stderr)

    def test_wrong_denominator_fails(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                progress={"merged_c_callables": 2, "locked_denominator": 815},
            )
            proc = run_tool(repo, "--check")
            self.assertEqual(proc.returncode, 1)
            self.assertIn("invalid callable progress manifest", proc.stderr)


if __name__ == "__main__":
    unittest.main()
