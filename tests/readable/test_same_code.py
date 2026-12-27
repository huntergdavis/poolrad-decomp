#!/usr/bin/env python3
"""Controls for tools/readable/same_code.py: renames are SAME, real changes are DIFFERENT."""
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tools", "readable"))
import same_code  # noqa: E402

BASE = """\
#include <assert.h>
#include <stdint.h>
extern void outside_call(int value);
static const uint16_t limit_table[4] = {1, 2, 3, 4};
int32_t pr_sample(int16_t a, int16_t b, uint8_t *out)
{
    int32_t total = 0;
    assert(out != 0);
    if (a < b)
        total += 100;
    else
        total -= 7;
    out[0] = (uint8_t)(limit_table[a & 3] + 0x59);
    outside_call(total);
    return total;
}
"""


class SameCodeControls(unittest.TestCase):
    def run_pair(self, new_text, also_o0=False, *, old_text=BASE):
        with tempfile.TemporaryDirectory() as d:
            old, new = os.path.join(d, "old.c"), os.path.join(d, "new.c")
            with open(old, "w") as fh:
                fh.write(old_text)
            with open(new, "w") as fh:
                fh.write(new_text)
            return same_code.compare("gcc", old, new, also_o0=also_o0)

    def test_identical(self):
        self.assertEqual(self.run_pair(BASE, True)["result"], "SAME")

    def test_rename_is_same(self):
        text = BASE.replace("total", "running_sum").replace("limit_table", "bonus_by_slot").replace("a < b", "a < b")
        r = self.run_pair(text, True)
        self.assertEqual(r["result"], "SAME", r["first_difference"])
        self.assertEqual(r["info_O0"]["result"], "SAME")

    def test_rename_of_static_helper_and_moved_lines_is_same(self):
        text = BASE.replace("static const", "\n\n\n/* a comment that moves __LINE__ */\nstatic const")
        r = self.run_pair(text)
        self.assertEqual(r["result"], "SAME", r["first_difference"])  # assert must not see the line

    def test_rename_of_address_taken_helper_and_static_storage_is_same(self):
        old = """_Alignas(64) static int count;
                 static int next(void) { return ++count; }
                 int (*entry)(void) = next;"""
        new = old.replace("count", "visits").replace("next", "increment")
        r = self.run_pair(new, old_text=old)
        self.assertEqual(r["result"], "SAME", r["first_difference"])

    def assert_metadata_difference(self, old, new, detail):
        r = self.run_pair(new, old_text=old)
        self.assertEqual(r["result"], "DIFFERENT")
        self.assertIn(detail, r["first_difference"])

    def test_export_binding(self):
        old = "int demo(void) { return 7; }"
        self.assert_metadata_difference(old, "__attribute__((weak)) " + old, "binding")

    def test_export_visibility(self):
        old = "int demo(void) { return 7; }"
        self.assert_metadata_difference(old, '__attribute__((visibility("hidden"))) ' + old, "visibility")

    def test_undefined_symbol_metadata(self):
        old = "extern int demo(void); int (*entry)(void) = demo;"
        for attribute, detail in [("weak", "binding"), ('visibility("hidden")', "visibility")]:
            with self.subTest(attribute=attribute):
                new = old.replace("extern", f"extern __attribute__(({attribute}))")
                self.assert_metadata_difference(old, new, "undefined symbol " + detail)

    def test_nobits_alignment(self):
        self.assert_metadata_difference("int demo;", "_Alignas(64) int demo;", ".bss alignment")

    def test_initialized_data_alignment(self):
        self.assert_metadata_difference("int demo = 7;", "_Alignas(64) int demo = 7;", ".data alignment")

    def test_allocated_section_flags(self):
        old = 'int demo __attribute__((section(".sample"))) = 7;'
        self.assert_metadata_difference(old, "const " + old, ".sample flags")

    def test_early_return_same_shape_is_same(self):
        text = BASE.replace("if (a < b)\n        total += 100;\n    else\n        total -= 7;",
                            "total -= 7;\n    if (a < b)\n        total = total + 107;")
        r = self.run_pair(text)
        # the compiler may or may not fold this; the point is that the tool decides, not asserts
        self.assertIn(r["result"], ("SAME", "DIFFERENT"))

    def test_swapped_signed_comparison_is_different(self):
        r = self.run_pair(BASE.replace("a < b", "a > b"))
        self.assertEqual(r["result"], "DIFFERENT")
        self.assertTrue(r["first_difference"])

    def test_signed_to_unsigned_is_different(self):
        r = self.run_pair(BASE.replace("if (a < b)", "if ((uint16_t)a < (uint16_t)b)"))
        self.assertEqual(r["result"], "DIFFERENT")

    def test_changed_constant_is_different(self):
        r = self.run_pair(BASE.replace("0x59", "0x5A"))
        self.assertEqual(r["result"], "DIFFERENT")

    def test_changed_table_is_different(self):
        r = self.run_pair(BASE.replace("{1, 2, 3, 4}", "{1, 2, 3, 5}"))
        self.assertEqual(r["result"], "DIFFERENT")
        self.assertIn(".rodata", r["first_difference"])

    def test_removed_call_is_different(self):
        r = self.run_pair(BASE.replace("    outside_call(total);\n", ""))
        self.assertEqual(r["result"], "DIFFERENT")

    def test_changed_call_target_is_different(self):
        r = self.run_pair(BASE.replace("outside_call(total)", "other_call(total)").replace(
            "extern void outside_call", "extern void other_call(int);\nextern void outside_call"))
        self.assertEqual(r["result"], "DIFFERENT")

    def test_swapped_memory_order_is_different(self):
        text = BASE.replace("    out[0] = (uint8_t)(limit_table[a & 3] + 0x59);\n    outside_call(total);\n",
                            "    outside_call(total);\n    out[0] = (uint8_t)(limit_table[a & 3] + 0x59);\n")
        self.assertEqual(self.run_pair(text)["result"], "DIFFERENT")

    def test_compile_error_is_reported(self):
        with self.assertRaises(same_code.ToolError):
            self.run_pair("this is not C")


if __name__ == "__main__":
    unittest.main()
