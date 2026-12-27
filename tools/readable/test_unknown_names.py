import contextlib
import csv
import io
import tempfile
import unittest
from pathlib import Path

import unknown_names as names


class UnknownNamesTests(unittest.TestCase):
    def test_multiline_comment_and_guess(self):
        text = ('const char *literal = "// UNKNOWN: ignore - a string";\n'
                '/* UNKNOWN: call_002B_0057 - takes an address\n'
                ' * and returns AX.\n'
                ' * GUESS: reads a word; because the caller stores AX.\n'
                ' */\n'
                '// UNKNOWN: FIELD_3 - byte passed in AL.\n')
        self.assertEqual(list(names.markers(text, 'fake.c')), [
            (2, 'call_002B_0057', 'takes an address and returns AX.',
             'reads a word', 'the caller stores AX.'),
            (6, 'FIELD_3', 'byte passed in AL.', '', ''),
        ])

    def test_rejects_unpaired_or_unsupported_guess(self):
        for text in ('/* GUESS: a word; because AX */',
                     '/* UNKNOWN: field - use\n * GUESS: a word */'):
            with self.subTest(text=text), self.assertRaisesRegex(ValueError, r'fake\.c:\d: .*GUESS'):
                list(names.markers(text, 'fake.c'))

    def test_build_and_check_use_only_readable_ledger_sources(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            (root / names.LEDGER).parent.mkdir(parents=True)
            (root / names.LEDGER).write_text(
                'id,kind,credited_file,credited_symbol,basis\n'
                'OVL_0038_0001,readable,readable.c,first,test\n'
                'OVL_0038_0002,readable,readable.c,second,test\n'
                'OVL_0038_0003,machine,not-present.c,third,test\n')
            src = root / 'readable.c'
            src.write_text('/* UNKNOWN: DS_6819 - byte cleared */\n')
            args = ['--root', str(root)]
            self.assertEqual(names.main([*args, '--write']), 0)
            self.assertEqual(names.main([*args, '--check']), 0)
            with (root / names.OUTPUT).open(newline='') as out:
                self.assertEqual(list(csv.DictReader(out)), [dict(address_or_field='DS:6819', unit='0038',
                    file='readable.c', line='1', observed='byte cleared', guess='', reason='')])
            src.write_text('/* UNKNOWN: DS_6819 - byte stored */\n')
            with contextlib.redirect_stderr(io.StringIO()) as stderr:
                self.assertEqual(names.main([*args, '--check']), 1)
            self.assertIn('is stale', stderr.getvalue())


if __name__ == '__main__':
    unittest.main()
