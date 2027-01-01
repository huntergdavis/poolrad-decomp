"""Execution must prove a differential ran; source selection must not lose dependencies."""
from pathlib import Path
import contextlib
import io
import json
import sys
import tempfile
import unittest
from unittest import mock

import checker_execution as execution
import model_sources
import check_checker_builds as gate


class ExecutionTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.path = Path('tests/recovered/check_synthetic.py')
        (self.root / self.path).parent.mkdir(parents=True)
        for p in execution.MEDIA:
            target = self.root / p
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(b'synthetic')
        self.wrapper = self.root / 'heavy'
        self.wrapper.write_text('#!/bin/sh\nexec "$@"\n')
        self.wrapper.chmod(0o755)
        self.registry = {'OVL_0038_0400': [self.path]}
        self.profiles = {str(self.path): {'args': ['--compare']}}

    def run_case(self, source):
        (self.root / self.path).write_text(source)
        return execution.execute(self.root, self.registry, [self.path], self.profiles, heavy=self.wrapper)

    def test_explicit_differential_arguments_and_receipt(self):
        status, report = self.run_case('import sys\nassert sys.argv[1:] == ["--compare"]\nprint("1 case agrees")\n')
        self.assertEqual(status, 0)
        self.assertEqual(report['checkers'][0]['result'], 'AGREE')
        self.assertEqual(report['checkers'][0]['rows'], ['OVL_0038_0400'])

    def test_build_marker_is_not_agreement(self):
        status, _ = self.run_case('print("CHECKER_BUILD_OK")\n')
        self.assertEqual(status, 4)

    def test_empty_success_is_not_agreement(self):
        status, _ = self.run_case('pass\n')
        self.assertEqual(status, 4)

    def test_failure_names_the_row(self):
        status, report = self.run_case('raise AssertionError("RAM differs")\n')
        self.assertEqual(status, 1)
        self.assertEqual(report['checkers'][0]['result'], 'DIFFERENTIAL_FAILED')
        self.assertIn('OVL_0038_0400', report['checkers'][0]['rows'])

    def test_missing_import_is_cannot_run(self):
        status, _ = self.run_case('import nonexistent_poolrad_module\n')
        self.assertEqual(status, 4)

    def test_missing_media_does_not_launch(self):
        (self.root / execution.MEDIA[0]).unlink()
        with self.assertRaisesRegex(ValueError, 'missing owner media'):
            self.run_case('raise AssertionError("must not run")\n')

    def test_missing_profile_does_not_launch(self):
        self.profiles.clear()
        with self.assertRaisesRegex(ValueError, 'no differential execution profile'):
            self.run_case('raise AssertionError("must not run")\n')

    def test_sequential_order_and_persisted_partial_receipt(self):
        second = self.path.with_name('check_second.py')
        (self.root / self.path).write_text('from pathlib import Path\nPath("first-done").write_text("yes")\nprint("first agrees")\n')
        (self.root / second).write_text('from pathlib import Path\nassert Path("first-done").read_text()=="yes"\nraise AssertionError("second differs")\n')
        self.registry['OVL_0038_133F'] = [second]
        self.profiles[str(second)] = {'args': []}
        output = self.root / 'receipt.json'
        status, report = execution.execute(self.root, self.registry, [self.path, second], self.profiles, output, heavy=self.wrapper)
        self.assertEqual(status, 1)
        self.assertEqual([r['result'] for r in report['checkers']], ['AGREE', 'DIFFERENTIAL_FAILED'])
        self.assertTrue(output.is_file())


    def test_timeout_is_cannot_run(self):
        (self.root / self.path).write_text('import time\ntime.sleep(30)\n')
        status, report = execution.execute(self.root, self.registry, [self.path], self.profiles,
                                           heavy=self.wrapper, timeout=0.05)
        self.assertEqual(status, 4)
        self.assertEqual(report['checkers'][0]['result'], 'CANNOT_RUN')

    def test_reduced_profile_is_rejected(self):
        import json
        profile = self.root / execution.PROFILES
        profile.parent.mkdir(parents=True, exist_ok=True)
        for option in ('--compile-only', '--quick', '--allow-incomplete'):
            profile.write_text(json.dumps({str(self.path): {'args': [option]}}))
            with self.assertRaisesRegex(ValueError, 'reduced execution profile'):
                execution.load_profiles(self.root)


class RegisteredProfilesTest(unittest.TestCase):
    def test_every_registered_checker_has_explicit_arguments(self):
        registry = gate.discover(gate.ROOT)
        self.assertEqual(set(execution.load_profiles(gate.ROOT)),
                         {str(p) for paths in registry.values() for p in paths})

    def test_every_profile_says_which_rows_it_runs(self):
        # execute() refuses a checker of several rows without this list, and rows the checker does not register.
        registry, profiles = gate.discover(gate.ROOT), execution.load_profiles(gate.ROOT)
        for path, profile in profiles.items():
            registered = {row for row, paths in registry.items() if Path(path) in paths}
            with self.subTest(path):
                self.assertTrue(len(registered) == 1 or "rows" in profile, f"{len(registered)} rows, no list")
                self.assertLessEqual(set(profile.get("rows", [])), registered)


class OneRowCheckerTest(unittest.TestCase):
    """A request for one row must never start the other rows of the same checker. Nothing is launched here."""
    ROW, CHECKER = "RES_0464_1B52", Path("tests/recovered/check_dos16_handlers.py")

    def test_execute_refuses_it_by_row_and_by_source(self):
        registry = gate.discover(gate.ROOT)
        self.assertIn(self.CHECKER, registry[self.ROW])
        source = sorted(execution.cmake_sources(gate.ROOT))[0]
        for command in (["--execute", self.ROW], ["--execute", "--all"], ["--all-touching", str(source)]):
            out = io.StringIO()
            with self.subTest(command), contextlib.redirect_stdout(out), \
                    mock.patch.object(gate, "missing_dependencies", return_value=[]), \
                    mock.patch.object(gate, "precondition_error", return_value=None), \
                    mock.patch.object(gate, "git", return_value="0" * 40), \
                    mock.patch.object(execution, "source_map", return_value={self.CHECKER: {"sources": [str(source)]}}), \
                    mock.patch.object(execution.subprocess, "Popen") as launch:
                self.assertEqual(gate.main(command), execution.CANNOT_RUN)
                launch.assert_not_called()
            self.assertIn("with one row: " + str(self.CHECKER), out.getvalue())

    def test_write_vm_function_passes_only_the_requested_row(self):
        import write_vm_function
        with mock.patch.object(sys, "argv", ["write_vm_function.py", self.ROW]), \
                mock.patch.object(write_vm_function.subprocess, "run") as launch:
            write_vm_function.main()
        commands = [call.args[0][1:] for call in launch.call_args_list]
        self.assertIn([str(gate.ROOT / self.CHECKER), self.ROW], commands)
        self.assertFalse(any("all" in command for command in commands), commands)


class SourceSelectionTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        (self.root / 'tools/overlay').mkdir(parents=True)
        (self.root / 'CMakeLists.txt').write_text('add_library(model src/recovered/a.c src/recovered/b.c)\n# src/recovered/not_real.c\n')
        self.a, self.b = Path('tools/overlay/a.py'), Path('tools/overlay/b.py')

    def test_whole_model_build_does_not_link_area_experiments(self):
        area = "src/game/sub/area/named.c"
        legacy = "src/recovered/a.c"
        trial = "src/game/sub/area/unregistered.c"
        evidence = "src/recovered/batch/vm.c"
        for name in (area, legacy, trial, evidence):
            (self.root / name).parent.mkdir(parents=True, exist_ok=True)
            (self.root / name).touch()
        with (self.root / "CMakeLists.txt").open("a") as cmake:
            cmake.write(f"add_library(another {area})\n")
        self.assertEqual(set(model_sources.model_files(self.root)),
                         {self.root / p for p in (legacy, area, trial)})
        self.assertEqual(set(model_sources.build_files(self.root)),
                         {self.root / p for p in (legacy, area)})

    def test_recursive_area_and_ambiguous_leaf(self):
        area = "src/game/a/b/a.c"
        with (self.root / "CMakeLists.txt").open("a") as cmake:
            cmake.write(f"add_library(another {area})\n")
        (self.root / self.a).write_text('SOURCES=["a"]\n')
        (self.root / self.b).write_text(f'SOURCES=["{area}"]\n')
        result = execution.source_map(self.root, [self.a, self.b], gate._cc_commands)
        self.assertEqual(result[self.a]["sources"], [area, "src/recovered/a.c"])
        self.assertEqual(result[self.b]["sources"], [area])

    def test_declared_lists_and_cyclic_imports_keep_both_sources(self):
        (self.root / self.a).write_text('import b\nSOURCES=["a"]\n')
        (self.root / self.b).write_text('import a\nSOURCES=["b"]\n')
        result = execution.source_map(self.root, [self.a, self.b], gate._cc_commands)
        for receipt in result.values():
            self.assertEqual(receipt['sources'], ['src/recovered/a.c', 'src/recovered/b.c'])

    def test_declared_sources_cannot_hide_unrelated_opaque_inputs(self):
        (self.root / self.a).write_text('import b as B\nSOURCES=sorted(set(B.SOURCES) | {"a"})\nsubprocess.run(["cc", *unknown_sources])\n')
        (self.root / self.b).write_text('SOURCES=["b"]\n')
        result = execution.source_map(self.root, [self.a], gate._cc_commands)[self.a]
        self.assertEqual(result['sources'], ['src/recovered/a.c', 'src/recovered/b.c'])
        self.assertTrue(result['conservative'])

    def test_opaque_compiler_uses_labelled_cmake_superset(self):
        (self.root / self.a).write_text('import subprocess\nsubprocess.run(["cc", *unknown_sources])\n')
        receipt = execution.source_map(self.root, [self.a], gate._cc_commands)[self.a]
        self.assertEqual(receipt['sources'], ['src/recovered/a.c', 'src/recovered/b.c'])
        self.assertTrue(receipt['conservative'])

    def test_local_compiler_counts_use_only_parsed_argv(self):
        (self.root / execution.PROFILES).write_text(json.dumps({
            str(self.a): {'args': [], 'local_compiler_source_counts': [1]}}))
        (self.root / self.a).write_text(
            'import b\nsubprocess.run(["cc", "src/recovered/a.c"])\n')
        (self.root / self.b).write_text('subprocess.run(["cc", *unknown_sources])\n')
        receipt = execution.source_map(self.root, [self.a], gate._cc_commands)[self.a]
        self.assertEqual(receipt, dict(sources=['src/recovered/a.c'], conservative=[]))
        with self.assertRaisesRegex(ValueError, 'opaque expanded compiler inputs'):
            (self.root / self.a).write_text('subprocess.run(["cc", *unknown_sources])\n')
            execution.source_map(self.root, [self.a], gate._cc_commands)
        with self.assertRaisesRegex(ValueError, 'counts or union differ'):
            (self.root / self.a).write_text(
                'subprocess.run(["cc", "src/recovered/a.c", "src/recovered/b.c"])\n')
            execution.source_map(self.root, [self.a], gate._cc_commands)

    def test_cli_all_touching_uses_derived_selection(self):
        import json
        from unittest.mock import patch
        (self.root / self.a).write_text('CHECKER_ROWS=("OVL_0038_0400",)\nSOURCES=["a"]\n')
        (self.root / self.b).write_text('CHECKER_ROWS=("OVL_0038_133F",)\nSOURCES=["b"]\n')
        source = self.root / 'src/recovered/a.c'
        source.parent.mkdir(parents=True)
        source.write_text('/* synthetic */\n')
        (self.root / execution.PROFILES).write_text(json.dumps({str(self.a): {'args': []}, str(self.b): {'args': []}}))
        with patch.object(gate, 'ROOT', self.root), patch.object(gate, 'missing_dependencies', return_value=[]), \
             patch.object(gate, 'precondition_error', return_value=None), patch.object(gate, 'git', return_value='synthetic'), \
             patch.object(execution, 'execute', return_value=(0, {})) as run:
            # Receipt provenance reads the real gate source paths in this synthetic tree.
            for name in ('check_checker_builds.py', 'checker_execution.py'):
                (self.root / 'tools/overlay' / name).write_text('# synthetic gate\n')
            self.assertEqual(gate.main(['--all-touching', 'src/recovered/a.c']), 0)
            self.assertEqual(run.call_args.args[2], [self.a])
            run.reset_mock()
            self.assertEqual(gate.main(['--execute', 'OVL_9999_0000']), 4)
            run.assert_not_called()

    def test_unresolved_command_keeps_best_effort_sweep_nonfatal(self):
        import ast
        self.assertEqual(gate._cc_commands(ast.parse('subprocess.run(unknown_command)'), self.root), [])

    def test_dynamic_output_does_not_hide_following_sources(self):
        import ast
        tree = ast.parse('subprocess.run(["cc", "-o", str(output)] + [str(ROOT/"src/recovered/a.c")])')
        command = gate._cc_commands(tree, self.root, strict=True)[0]
        self.assertIn(str(self.root / 'src/recovered/a.c'), command)

    def test_source_list_expression_reaches_compiler_inputs(self):
        import ast
        tree = ast.parse('SOURCES=["a", "b"]\nsubprocess.run(["cc", *[str(ROOT/"src/recovered"/(s+".c")) for s in SOURCES], "-o", unknown])')
        commands = gate._cc_commands(tree, self.root)
        self.assertIn(str(self.root / 'src/recovered/a.c'), commands[0])
        self.assertIn(str(self.root / 'src/recovered/b.c'), commands[0])


class CoverageTest(unittest.TestCase):
    """A registered row is AGREE only when the declared command executed its differential."""

    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.path = Path('tests/recovered/check_synthetic.py')
        (self.root / self.path).parent.mkdir(parents=True)
        for p in execution.MEDIA:
            target = self.root / p
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(b'synthetic')
        self.wrapper = self.root / 'heavy'
        self.wrapper.write_text('#!/bin/sh\nexec "$@"\n')
        self.wrapper.chmod(0o755)
        self.registry = {'OVL_0038_0400': [self.path], 'OVL_0038_133F': [self.path]}
        (self.root / self.path).write_text('print("1 case agrees")\n')

    def run_profile(self, profile):
        self.profiles = {str(self.path): profile}
        return execution.execute(self.root, self.registry, [self.path],
                                 self.profiles, heavy=self.wrapper)

    def test_declared_rows_emit_not_covered(self):
        status, report = self.run_profile({'args': ['--compare'], 'rows': ['OVL_0038_0400']})
        self.assertEqual(status, execution.NOT_COVERED)
        entry = report['checkers'][0]
        self.assertEqual(entry['row_results'],
                         {'OVL_0038_0400': 'AGREE', 'OVL_0038_133F': 'NOT_COVERED'})
        self.assertEqual(entry['not_covered'], ['OVL_0038_133F'])

    def test_waived_not_covered_does_not_fail(self):
        status, report = self.run_profile({'args': ['--compare'], 'rows': ['OVL_0038_0400'],
                                           'waive_not_covered': ['OVL_0038_133F']})
        self.assertEqual(status, 0)
        self.assertEqual(report['checkers'][0]['row_results']['OVL_0038_133F'], 'NOT_COVERED')
        self.assertEqual(report['checkers'][0]['result'], 'AGREE')

    def run_script(self, script, profile):
        (self.root / self.path).write_text(script)
        self.profiles = {str(self.path): profile}
        return execution.execute(self.root, self.registry, [self.path],
                                 self.profiles, heavy=self.wrapper)

    def test_observed_rows_agree(self):
        status, report = self.run_script(
            'print("ROW_EXECUTED OVL_0038_0400 PASS")\n'
            'print("ROW_EXECUTED OVL_0038_133F PASS")\n',
            {'args': ['--compare'], 'rows': ['OVL_0038_0400', 'OVL_0038_133F'], 'observe': True})
        self.assertEqual(status, 0)
        self.assertEqual(report['checkers'][0]['row_results'],
                         {'OVL_0038_0400': 'AGREE', 'OVL_0038_133F': 'AGREE'})

    def test_declared_but_not_observed_row_is_not_covered(self):
        status, report = self.run_script(
            'print("ROW_EXECUTED OVL_0038_0400 PASS")\n',
            {'args': ['--compare'], 'rows': ['OVL_0038_0400', 'OVL_0038_133F'], 'observe': True})
        self.assertEqual(status, execution.NOT_COVERED)
        entry = report['checkers'][0]
        self.assertEqual(entry['row_results'],
                         {'OVL_0038_0400': 'AGREE', 'OVL_0038_133F': 'NOT_COVERED'})
        self.assertEqual(entry['coverage_source'], 'stdout')

    def test_marker_for_undeclared_row_is_flagged(self):
        status, report = self.run_script(
            'print("ROW_EXECUTED OVL_0038_0400 PASS")\n'
            'print("ROW_EXECUTED OVL_0038_133F PASS")\n',
            {'args': ['--compare'], 'rows': ['OVL_0038_0400'], 'observe': True})
        self.assertEqual(status, execution.NOT_COVERED)
        self.assertEqual(report['checkers'][0]['undeclared_markers'], ['OVL_0038_133F'])

    def test_failing_command_has_no_agree_rows(self):
        status, report = self.run_script(
            'print("ROW_EXECUTED OVL_0038_0400 PASS")\nraise SystemExit(1)\n',
            {'args': ['--compare'], 'rows': ['OVL_0038_0400', 'OVL_0038_133F'], 'observe': True})
        self.assertEqual(status, 1)
        entry = report['checkers'][0]
        self.assertEqual(entry['result'], 'DIFFERENTIAL_FAILED')
        self.assertNotIn('AGREE', entry['row_results'].values())

    def test_multi_row_profile_without_rows_is_refused(self):
        self.profiles = {str(self.path): {'args': ['--compare']}}
        with self.assertRaisesRegex(ValueError, "needs an explicit 'rows'"):
            execution.execute(self.root, self.registry, [self.path], self.profiles,
                              heavy=self.wrapper)

    def test_profile_row_not_registered_is_refused(self):
        self.profiles = {str(self.path): {'args': ['--compare'], 'rows': ['OVL_9999_9999']}}
        with self.assertRaisesRegex(ValueError, 'not registered'):
            execution.execute(self.root, self.registry, [self.path], self.profiles,
                              heavy=self.wrapper)



class MixedUnitMarkerTest(unittest.TestCase):
    ROOT = Path(__file__).resolve().parents[2]
    # t190: the folded 03BD entries are registered rows of this checker, so the cell
    # owns four rows across two units; both 03BD rows are marked only when their own
    # differential runs (the profile keeps observe: true).
    ROWS = ('OVL_0033_012B', 'OVL_0033_01AD', 'OVL_03BD_0350', 'OVL_03BD_047B')

    def test_cell_owns_four_rows_across_two_units(self):
        import u33_cell_lookup_012b_audit as cell
        got = {key: cell.row_id(key) for key in cell.TARGETS}
        self.assertEqual(got, {
            '012b': 'OVL_0033_012B', '01ad': 'OVL_0033_01AD',
            '0350': 'OVL_03BD_0350', '047b': 'OVL_03BD_047B'})
        self.assertEqual(len({row.split('_')[1] for row in got.values()}), 2)
        registry = gate.discover(self.ROOT)
        path = Path('tools/overlay/u33_cell_lookup_012b_audit.py')
        owned = {row for row, paths in registry.items() if path in paths}
        self.assertEqual(owned, set(self.ROWS))
        self.assertIn('OVL_03BD_0350', owned)
        self.assertIn('OVL_03BD_047B', owned)
        self.assertEqual(set(cell.CHECKER_ROWS), set(self.ROWS))
        profiles = json.loads(Path(__file__).with_name('checker_execution_profiles.json').read_text())
        self.assertEqual(set(profiles[str(path)]['rows']), owned)
        self.assertTrue(profiles[str(path)].get('observe'))

    def test_cell_two_owned_rows_route_and_agree_with_the_discovered_registry(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        root = Path(temp.name)
        path = Path('tools/overlay/u33_cell_lookup_012b_audit.py')
        (root / path).parent.mkdir(parents=True)
        for name in execution.MEDIA:
            target = root / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(b'synthetic')
        (root / path).write_text(''.join(f'print("ROW_EXECUTED {row} PASS")\n' for row in self.ROWS))
        wrapper = root / 'heavy'
        wrapper.write_text('#!/bin/sh\nexec "$@"\n')
        wrapper.chmod(0o755)
        registry = gate.discover(self.ROOT)
        profiles = {str(path): {'args': [], 'rows': list(self.ROWS), 'observe': True}}
        status, report = execution.execute(root, registry, [path], profiles, heavy=wrapper)
        self.assertEqual(status, 0)
        self.assertEqual(report['checkers'][0]['row_results'], {row: 'AGREE' for row in self.ROWS})
        bad = {str(path): {'args': [], 'rows': list(self.ROWS) + ['OVL_9999_9999'], 'observe': True}}
        with self.assertRaises(ValueError):
            execution.execute(root, registry, [path], bad, heavy=wrapper)

    def test_missing_03bd_marker_is_not_covered(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        root = Path(temp.name)
        path = Path('tools/overlay/u33_cell_lookup_012b_audit.py')
        (root / path).parent.mkdir(parents=True)
        for name in execution.MEDIA:
            target = root / name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(b'synthetic')
        # The cell ran the 0033 rows only: registration must not attach AGREE to the
        # 03BD rows whose own differential never executed.
        (root / path).write_text(''.join(f'print("ROW_EXECUTED {row} PASS")\n' for row in self.ROWS[:2]))
        wrapper = root / 'heavy'
        wrapper.write_text('#!/bin/sh\nexec "$@"\n')
        wrapper.chmod(0o755)
        registry = gate.discover(self.ROOT)
        profiles = {str(path): {'args': [], 'rows': list(self.ROWS), 'observe': True}}
        status, report = execution.execute(root, registry, [path], profiles, heavy=wrapper)
        self.assertEqual(status, execution.NOT_COVERED)
        entry = report['checkers'][0]
        self.assertEqual(entry['row_results'], {
            'OVL_0033_012B': 'AGREE', 'OVL_0033_01AD': 'AGREE',
            'OVL_03BD_0350': 'NOT_COVERED', 'OVL_03BD_047B': 'NOT_COVERED'})
        self.assertEqual(entry['coverage_source'], 'stdout')

    def test_other_per_key_checkers_declare_a_real_single_unit(self):
        import u33_place_search_1577_audit as place
        import u33_grid_pair_0d13_audit as grid
        import u33_stamp_02ba_audit as stamp
        import u6a_record_weight_0000_audit as weight
        registry = gate.discover(self.ROOT)
        expected = {place: 0x33, grid: 0x33, stamp: 0x33, weight: 0x6A}
        for module, unit in expected.items():
            units = {target.get('unit') for target in module.TARGETS.values()}
            self.assertEqual(units, {unit}, module.__name__)
            path = Path('tools/overlay') / (module.__name__ + '.py')
            owned = {row for row, paths in registry.items() if path in paths}
            self.assertEqual({row.split('_')[1] for row in owned}, {f'{unit:04X}'}, module.__name__)


if __name__ == '__main__':
    unittest.main()
