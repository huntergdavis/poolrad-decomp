import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/update_c_callable_progress.py"


EMPTY = [f"OVL_0F00_{n:04X}" for n in range(44)]
CENSUS = [f"RES_0F01_{n:04X}" for n in range(7)]
TOTAL = 771


def make_temp_repo(
    tmp_dir, *, strict_rows=None, backlog_rows=None, progress=None, empty=EMPTY, without=(), census=CENSUS, spare=0
):
    tmp = Path(tmp_dir)
    tools_dir = tmp / "tools"
    docs_re = tmp / "docs/re"
    tools_dir.mkdir(parents=True)
    docs_re.mkdir(parents=True)

    (tools_dir / "update_c_callable_progress.py").write_text(
        SCRIPT.read_text(encoding="utf-8"),
        encoding="utf-8",
    )

    overlay_tools = tools_dir / "overlay"
    overlay_tools.mkdir()
    for name in ("owner_countable.py", "start_unit_rows.py"):
        (overlay_tools / name).write_bytes((ROOT / "tools/overlay" / name).read_bytes())
    for name in ("owner_countable_driver_helpers.csv", "driver_internal_models.csv", "resident_runtime_models.csv"):
        (docs_re / name).write_bytes((ROOT / "docs/re" / name).read_bytes())
    for name in ("reviewed_function_identities.csv", "reviewed_resident_identities.csv"):
        (docs_re / name).write_text("id\n", encoding="utf-8")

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
    backlog_rows = list(backlog_rows) + [(i, "", "callable") for i in EMPTY]
    fill = TOTAL + len(EMPTY) - len(CENSUS) - sum(k == "callable" for _, _, k in backlog_rows) + spare
    backlog_rows += [(f"OVL_0F02_{n:04X}", f"0xf02:{n:#06x}", "callable") for n in range(fill)]
    if progress is None:
        progress = {
            "merged_c_callables": len(strict_rows),
            "locked_denominator": TOTAL,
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

    empty_lines = ["id,class,evidence_doc"] + [
        f"{i},empty_unit_init,docs/re/e.md" for i in empty
    ]
    (docs_re / "empty_unit_init.csv").write_text(
        "\n".join(empty_lines) + "\n", encoding="utf-8"
    )

    (docs_re / "function_backlog_census_only.csv").write_text(
        "\n".join(["id,kind", *(f"{i},callable" for i in census)]) + "\n", encoding="utf-8"
    )

    (docs_re / "progress.json").write_text(
        json.dumps(progress, indent=2) + "\n", encoding="utf-8"
    )
    (docs_re / "credited_without_identity.csv").write_text(
        "\n".join(["id,reason,ruling", *without]) + "\n", encoding="utf-8"
    )
    (docs_re / "PROGRESS.md").write_text(
        f"# Page\n\n**Topline: {len(strict_rows)} of {TOTAL}, {len(without)} of them without a game identity.**\n\nText.\n",
        encoding="utf-8",
    )
    (docs_re / "function_accounting_checkpoint.json").write_text(
        json.dumps({"strict_full_c_originals": len(strict_rows), "credited_without_identity": len(without)}), encoding="utf-8"
    )
    (tmp / "docs/BATTLE_CARD.md").write_text(card(len(strict_rows), len(without)), encoding="utf-8")
    return tmp


def card(count, without):
    return (f"The checkpoint is **{count} strict full-C game routines** of the {TOTAL} counted (1 overlay, 1 resident), "
            f"{without} of them without a game identity, and more.\n")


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

    def test_a_foreign_singleton_list_does_not_authorize_a_census_credit(self):
        name = "RES_0802_0040"
        rows = [(name, "docs/re/a.md")]
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(tmp_dir, strict_rows=rows, census=[name, *CENSUS[1:]],
                                  without=[f'{name},"runtime helper: synthetic",Owner 2026-12-25'])
            refused = run_tool(repo, "--check")
            self.assertEqual(refused.returncode, 1)
            self.assertIn("does not resolve in backlog", refused.stderr)
            (repo / "docs/re/owner_countable_driver_helpers.csv").write_text(
                f"id,mark,decision\n{name},runtime helper,Owner 2026-12-25\n"
            )
            refused = run_tool(repo, "--check")
            self.assertEqual(refused.returncode, 1)
            self.assertIn("owner's list has 1 ids", refused.stderr)

    def test_a_listed_credit_requires_the_canonical_marked_row(self):
        name, alias = "RES_08AE_13EA", "RES_08AD_13FA"
        for strict, by_name, diagnostic in (
            (name, f"{name},driver: synthetic,Owner 2026-12-25", None),
            (name, None, "needs its row"),
            (name, f"{name},runtime helper: wrong mark,Owner 2026-12-25", "begin with the mark"),
            (alias, f"{alias},driver: synthetic,Owner 2026-12-25", "credited by that name"),
            (name, f"{alias},driver: synthetic,Owner 2026-12-25", "credited by that name"),
        ):
            with self.subTest(strict=strict, by_name=by_name), tempfile.TemporaryDirectory() as tmp_dir:
                repo = make_temp_repo(tmp_dir, strict_rows=[(strict, "docs/re/a.md")],
                                      without=[] if by_name is None else [by_name], census=[name, *CENSUS[1:]])
                proc = run_tool(repo, "--check")
                self.assertEqual(proc.returncode, int(diagnostic is not None), msg=proc.stderr)
                if diagnostic:
                    self.assertIn(diagnostic, proc.stderr)

    def test_a_system_alias_is_not_countable_even_with_a_callable_row(self):
        for alias in ("RES_0AF7_0264", "RPRO_0B1D4", "RES_IMAGE_0B1D4"):
            with self.subTest(alias=alias), tempfile.TemporaryDirectory() as tmp_dir:
                repo = make_temp_repo(tmp_dir, strict_rows=[(alias, "docs/re/a.md")],
                                      backlog_rows=[("RES_IMAGE_0B1D4", alias, "callable")])
                proc = run_tool(repo, "--check")
                self.assertEqual(proc.returncode, 1)
                self.assertIn("SYSTEM code", proc.stderr)

    def test_a_listed_identity_is_refused_under_an_alias(self):
        for table in ("reviewed_function_identities.csv", "reviewed_resident_identities.csv"):
            with self.subTest(table=table), tempfile.TemporaryDirectory() as tmp_dir:
                repo = make_temp_repo(tmp_dir)
                (repo / "docs/re" / table).write_text("id\nRES_IMAGE_09ECA\n")
                proc = run_tool(repo, "--check")
                self.assertEqual(proc.returncode, 1)
                self.assertIn("never with a game identity", proc.stderr)

    def test_wrong_count_fails_and_updater_repairs(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(
                tmp_dir,
                progress={"merged_c_callables": 1, "locked_denominator": TOTAL},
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
            self.assertEqual(repaired["locked_denominator"], TOTAL)

            recheck = run_tool(repo, "--check")
            self.assertEqual(recheck.returncode, 0, msg=recheck.stderr)

    def test_topline_carries_the_count_without_identity(self):
        with tempfile.TemporaryDirectory() as tmp_dir:
            repo = make_temp_repo(tmp_dir, without=["OVL_001C_00F4,why,VP"])
            self.assertEqual(run_tool(repo, "--check").returncode, 0)
            page = repo / "docs/re/PROGRESS.md"
            page.write_text(page.read_text().replace("1 of them", "0 of them"))
            check = run_tool(repo, "--check")
            self.assertEqual(check.returncode, 1)
            self.assertIn("topline", check.stderr)
            self.assertEqual(run_tool(repo).returncode, 0)
            self.assertIn("**Topline: 2 of 771, 1 of them without a game identity.**\n\nText.", page.read_text())
            page.write_text("no line\n")
            self.assertIn("exactly one topline", run_tool(repo, "--check").stderr)

    def test_checkpoint_and_card_must_carry_both_numbers(self):
        for name, content in (
            ("docs/re/function_accounting_checkpoint.json", '{"strict_full_c_originals": 2, "credited_without_identity": 3}'),
            ("docs/re/function_accounting_checkpoint.json", '{"strict_full_c_originals": 2}'),
            ("docs/BATTLE_CARD.md", card(2, 3)),
            ("docs/BATTLE_CARD.md", card(3, 0)),
            ("docs/BATTLE_CARD.md", "no numbers\n"),
        ):
            with self.subTest(name=name, content=content), tempfile.TemporaryDirectory() as tmp_dir:
                repo = make_temp_repo(tmp_dir)
                self.assertEqual(run_tool(repo, "--check").returncode, 0)
                (repo / name).write_text(content, encoding="utf-8")
                check = run_tool(repo, "--check")
                self.assertEqual(check.returncode, 1)
                self.assertIn(Path(name).name, check.stderr)

    def test_a_bad_list_without_identity_fails(self):
        for rows, message in (
            (["OVL_001C_9999,why,VP"], "no strict credit"),
            (["OVL_001C_00F4,,VP"], "reason or ruling"),
            (["OVL_001C_00F4,why,VP"] * 2, "duplicate ID"),
        ):
            with self.subTest(message=message), tempfile.TemporaryDirectory() as tmp_dir:
                check = run_tool(make_temp_repo(tmp_dir, without=rows), "--check")
                self.assertEqual(check.returncode, 1)
                self.assertIn(message, check.stderr)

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

    def check_fails(self, words, **kwargs):
        with tempfile.TemporaryDirectory() as tmp_dir:
            proc = run_tool(make_temp_repo(tmp_dir, **kwargs), "--check")
            self.assertEqual(proc.returncode, 1)
            self.assertIn(words, proc.stderr)

    def test_an_empty_initialization_cannot_be_credited(self):
        self.check_fails("cannot be credited", strict_rows=[(EMPTY[3], "docs/re/a.md")])

    def test_the_list_of_empty_initializations(self):
        self.check_fails("43 rows, expected 44", empty=EMPTY[:-1])
        self.check_fails("duplicate ID in empty_unit_init.csv", empty=EMPTY + EMPTY[:1])
        self.check_fails("not a callable backlog row", empty=EMPTY[:-1] + ["OVL_9999_9999"])
        self.check_fails("not a callable backlog row", empty=EMPTY[:-1] + ["RTL_0001_0000"])

    def test_the_former_denominators_fail(self):
        for former in (813, 769):
            self.check_fails(
                "invalid callable progress manifest",
                progress={"merged_c_callables": 2, "locked_denominator": former},
            )

    def test_the_total_is_the_number_of_named_routines(self):
        self.check_fails("name 772 routines, the locked total is 771", spare=1)
        self.check_fails("name 770 routines, the locked total is 771", spare=-1)
        self.check_fails("name 770 routines, the locked total is 771", census=CENSUS[:-1])
        self.check_fails("is named twice", census=CENSUS[:-1] + CENSUS[:1])
        self.check_fails("is named twice", census=CENSUS[:-1] + ["OVL_001C_00F4"])
        self.check_fails("is named twice", census=CENSUS[:-1] + ["RES_0709_00A0"])
        self.check_fails("is named twice", census=CENSUS[:-1] + EMPTY[:1])
        # One routine under two spellings: RES_0F01_0000 is RES_IMAGE_0F010.
        rows = [("RES_IMAGE_07130", "", "callable"), ("OVL_001C_00F4", "0x1c:0x00f4", "callable")]
        self.check_fails("is named twice", census=CENSUS[:-1] + ["RES_IMAGE_0F010"])
        self.check_fails("is named twice", backlog_rows=rows + [("RES_IMAGE_0F010", "", "callable")])
        self.check_fails("is named twice", backlog_rows=rows + [("RES_0F01_0010", "", "callable")], census=CENSUS[:-1] + ["RES_IMAGE_0F020"])
        self.check_fails("is named twice", backlog_rows=rows + [("RES_0713_0000", "", "callable")])
        self.check_fails("'' is not the name of a routine", census=CENSUS[:-1] + [""])
        self.check_fails("is not the name of a routine", census=CENSUS[:-1] + ["seven"])
        with tempfile.TemporaryDirectory() as tmp_dir:
            proc = run_tool(make_temp_repo(tmp_dir, spare=1))
            self.assertEqual(proc.returncode, 1, "the updater must refuse it too")

    def test_the_real_list_matches_the_stubs(self):
        listed = {
            line.split(",")[0]
            for line in (ROOT / "docs/re/empty_unit_init.csv").read_text().splitlines()[1:]
        }
        source = (ROOT / "src/recovered/startup_units.c").read_text()
        stubs = {
            line.split()[2].split("(")[0].upper()
            for line in source.splitlines()
            if line.startswith("static void ")
        }
        self.assertEqual(listed, stubs)
        self.assertNotIn("OVL_0086_3092", listed)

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
