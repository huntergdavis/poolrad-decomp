"""Synthetic mutations only; no game files or save/load adapter needed."""

import csv
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

from check_fields import HEADERS, TABLE, check


class FieldTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.tmp = Path(directory.name)
        with TABLE.open(encoding='utf-8', newline='') as source:
            reader = csv.DictReader(source)
            self.rows = list(reader)
            self.columns = reader.fieldnames

    def modified(self, rows):
        path = self.tmp / 'test.csv'
        with path.open('w', encoding='utf-8', newline='') as output:
            writer = csv.DictWriter(output, self.columns)
            writer.writeheader()
            writer.writerows(rows)
        return check(path)

    def test_coverage_and_order_independence(self):
        owners = check()
        self.assertEqual({key: len(values) for key, values in owners.items()}, {
            'MAP_ID': 1, 'MAP_GRID': 1024, 'CHARACTER': 285, 'ITEM': 63, 'EFFECT_NODE': 9,
            'COMBAT_STATE': 22, 'BATTLE_GRID': 1257, 'OCCUPANCY': 1250,
            'SLOT_COUNT': 1, 'SLOT_ACTOR': 4, 'COMBAT_SLOT': 4,
            'SLOT_MISS_X': 1, 'SLOT_MISS_Y': 1,
            'PARTY_HEAD': 4, 'ACTIVE_CHARACTER': 4, 'SCRIPT_CALL': 6, 'SCRIPT_CALLS': 4,
            'SCRIPT_ENTRIES': 10, 'SCRIPT_POSITION': 2, 'SCRIPT_COMPARISON': 6,
            'PREVIOUS_COMMAND': 1, 'CURRENT_COMMAND': 1, 'SCRIPT_EXIT': 1,
            'SCRIPT_INTERRUPT': 1, 'BATTLEFIELD': 4, 'BASH_MENU_ENABLED': 1, 'CURRENT_SPELL': 1,
            'PENDING_EFFECT': 1, 'PENDING_DAMAGE': 1, 'DAMAGE_FLAGS': 1, 'SAVGAM': 13137,
        })
        self.assertEqual(self.modified(reversed(self.rows)), owners)

    def test_one_based_views_and_links(self):
        owners = check()
        character = owners['CHARACTER']
        self.assertEqual(character[0x32:0x6B], ['maximum_hp'] + ['known_spells'] * 56)
        self.assertEqual(character[0xB1:0xB8], ['hp_seed'] + ['spell_capacity'] * 6)
        self.assertEqual(character[0xCC:0x100], ['readied'] * 52)
        self.assertEqual(character[0x104:0x10C], ['next'] * 4 + ['combat'] * 4)
        for start, group in [(0xA1, 'base_attacks'), (0x113, 'attacks')]:
            expected = [f'{group}[{i}].{part}' for part in ('count', 'dice', 'sides', 'modifier')
                        for i in (0, 1)]
            self.assertEqual(character[start:start + 8], expected)
        self.assertEqual(character[:16], ['name.length'] + ['name.text'] * 15)
        self.assertEqual(owners['ITEM'][:41], ['display_text.length'] + ['display_text.text'] * 40)
        self.assertEqual(owners['ITEM'][0x3A:], ['base_value'] * 2 + ['effects'] * 3)
        self.assertEqual(owners['EFFECT_NODE'], ['number', 'time_left', 'time_left', 'parameter',
                                                'trigger_on_removal'] + ['next'] * 4)

    def test_distinct_live_inputs(self):
        owners = check()
        self.assertEqual(owners['BATTLE_GRID'][7:], ['terrain'] * 1250)
        self.assertEqual(owners['OCCUPANCY'], ['occupants'] * 1250)
        self.assertEqual(owners['COMBAT_STATE'][10:14], ['target'] * 4)
        self.assertEqual(owners['COMBAT_SLOT'], ['x', 'y', 'number', 'shape'])
        self.assertEqual(owners['SLOT_ACTOR'], ['actor'] * 4)
        self.assertEqual(owners['SCRIPT_CALL'], ['resume_at'] * 2 + ['next'] * 4)

    def test_live_bash_option(self):
        owners = check()
        self.assertEqual(owners['BASH_MENU_ENABLED'], ['bash_menu_enabled'])
        self.assertNotIn('game_state.bash_menu_enabled', owners['SAVGAM'])
        rows = [row for row in self.rows if row['original_record'] == 'BASH_MENU_ENABLED']
        self.assertEqual([row['encoding'] for row in rows], ['raw8'])

    def test_slot_miss_and_combat_boundaries(self):
        owners = check()
        self.assertEqual(owners['SLOT_MISS_X'], ['miss_x'])
        self.assertEqual(owners['SLOT_MISS_Y'], ['miss_y'])
        self.assertEqual(owners['SLOT_COUNT'], ['slot_count'])
        self.assertEqual(owners['OCCUPANCY'][-4:], ['occupants'] * 4)
        self.assertEqual(owners['COMBAT_STATE'][4], 'attack_selector')
        self.assertEqual(owners['CHARACTER'][274:277],
                         ['alternate_armor_rating', 'attacks[0].count', 'attacks[1].count'])
        self.assertEqual(owners['COMBAT_STATE'][14:19], [
            'condition_progress', 'direction_updates', 'turned', 'attempted_turning',
            'folded_direction_total',
        ])

    def test_swapped_boundary_owners(self):
        # These swaps leave every byte covered once and all C types intact.
        for a, b in [('miss_x', 'miss_y'), ('direction_updates', 'folded_direction_total'),
                     ('attack_selector', 'condition_progress'), ('bash_menu_enabled', 'mode'),
                     ('variables.picture_slot', 'variables.script_file')]:
            swap = {a: b, b: a}
            with self.subTest(a=a, b=b), self.assertRaisesRegex(ValueError, 'must belong to'):
                self.modified(dict(row, field=swap.get(row['field'], row['field'])) for row in self.rows)

    def test_world_transfers_and_aliases(self):
        save = check()['SAVGAM']
        self.assertEqual(save[0], 'game_state.resource_file')
        self.assertEqual(save[0x1E5:0x1E7], ['encounter.area.map_number'] * 2)
        self.assertEqual(save[0x801 + 0x5C2:0x801 + 0x5C4], ['encounter.variables.picture_slot'] * 2)
        self.assertEqual(save[0xE25:0xE27], ['encounter.variables.script_file'] * 2)
        self.assertEqual(save[0x801 + 0x67C:0x801 + 0x67E], ['party.size'] * 2)
        self.assertEqual(save[0x1001:0x1401], ['encounter.unknown_a'] * 1024)
        self.assertEqual(save[0x1401:0x3201], ['encounter.script'] * 7680)
        self.assertEqual(save[0x3201:0x3209], [
            'party.x', 'party.y', 'party.facing', 'party.facing_wall', 'party.cell',
            'game_state.unknown_a', 'game_state.mode', 'game_state.saved_character_count',
        ])
        for i in range(8):
            start = 0x3209 + i * 41
            entry = f'game_state.character_files[{i}]'
            self.assertEqual(save[start:start + 41], [entry + '.length'] + [entry + '.name'] * 40)

    def test_missing_record_or_field(self):
        for name in ('id', 'abilities.intelligence', 'movement_rate', 'unknown_a', 'attacks[1].sides'):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, 'gap'):
                self.modified(row for row in self.rows if row['field'] != name)

    def test_missing_whole_record(self):
        for record in ('SAVGAM', 'OCCUPANCY', 'BATTLE_GRID', 'COMBAT_SLOT', 'SCRIPT_CALL',
                       'SLOT_MISS_X', 'SLOT_MISS_Y', 'SLOT_COUNT', 'BASH_MENU_ENABLED'):
            with self.subTest(record=record), self.assertRaisesRegex(ValueError, f'gap at {record}'):
                self.modified(row for row in self.rows if row['original_record'] != record)

    def test_duplicate(self):
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            self.modified(self.rows + [self.rows[0]])

    def test_invalid_rows(self):
        for name, changes, error in [
            ('abilities.dexterity', dict(offset='18'), 'overlap'),
            ('attacks[1].dice', dict(field='attacks[2].dice'), 'unknown or duplicate'),
            ('attacks[0].count', dict(field='attacks[0].half_attacks'), 'unknown or duplicate'),
            ('base_attacks[0].modifier', dict(encoding='u8'), 'type or shape'),
            ('money.gold', dict(field='gold'), 'unknown or duplicate'),
            ('doors', dict(offset='769'), 'out-of-bounds'),
            ('movement_rate', dict(offset='-1'), 'invalid offset'),
            ('name.text', dict(width='0'), 'empty'),
            ('age', dict(width='1'), 'width disagrees'),
            ('abilities.strength', dict(record_size='286'), 'size 285'),
            ('id', dict(original_record='GEO'), 'unknown record'),
            ('current_hp', dict(struct='item'), 'requires struct'),
            ('stack_count', dict(field='count'), 'unknown or duplicate'),
            ('number', dict(encoding='byte'), 'unknown encoding'),
            ('modifier', dict(encoding='u8'), 'type or shape'),
            ('doors', dict(shape='256'), 'type or shape'),
            ('readied', dict(shape='13x0'), 'invalid shape'),
            ('inventory', dict(target='effect'), 'type or shape'),
            ('inventory', dict(target=''), 'link target'),
            ('inventory', dict(width='8'), 'width disagrees'),
            ('abilities.strength', dict(target='item'), 'unexpected target'),
            ('party_slot', dict(evidence=' '), 'missing evidence'),
            ('terrain', dict(shape='50x25'), 'type or shape'),
            ('bash_menu_enabled', dict(record_size='3'), 'size 1'),
            ('bash_menu_enabled', dict(encoding='s8'), 'type or shape'),
            ('miss_x', dict(encoding='u8'), 'type or shape'),
            ('miss_y', dict(original_record='COMBAT_SLOT', record_size='4'), 'requires struct'),
            ('slot_count', dict(original_record='SLOT_ZERO_SHAPE'), 'unknown record'),
            ('actor', dict(original_record='SLOT_ZERO_ACTOR'), 'unknown record'),
            ('variables.picture_slot', dict(width='1', encoding='u8'), 'type or shape'),
            ('attack_selector', dict(offset='3'), 'overlap'),
            ('script', dict(record_size='13138'), 'size 13137'),
            ('target', dict(target='combat_state'), 'type or shape'),
            ('character_files[7].name', dict(offset='13098'), 'out-of-bounds'),
            ('character_files[0].length', dict(field='character_files[8].length'), 'unknown or duplicate'),
            ('size', dict(offset='12801'), 'overlap'),
        ]:
            with self.subTest(name=name, changes=changes), self.assertRaisesRegex(ValueError, error):
                self.modified(dict(row, **changes) if row['field'] == name else row for row in self.rows)

    def test_header_drift(self):
        headers = self.tmp / 'model'
        shutil.copytree(HEADERS, headers)
        path = headers / 'item.h'
        original = path.read_text(encoding='utf-8')
        for replacement, error in [('int8_t type;', 'type or shape'),
                                   ('uint8_t type; uint8_t extra;', 'unmapped'),
                                   ('uint8_t type; uint8_t type;', 'duplicate'),
                                   ('unsigned type:8;', 'unsupported')]:
            path.write_text(original.replace('uint8_t type;', replacement), encoding='utf-8')
            with self.subTest(replacement=replacement), self.assertRaisesRegex(ValueError, error):
                check(TABLE, headers)

    def test_embedded_roots(self):
        headers = self.tmp / 'model'
        shutil.copytree(HEADERS, headers)
        path = headers / 'game_state.h'
        source = path.read_text(encoding='utf-8')
        for replacement in ('', 'struct map party;', 'struct party *party;'):
            path.write_text(source.replace('struct party party;', replacement), encoding='utf-8')
            with self.subTest(replacement=replacement), self.assertRaisesRegex(ValueError, 'embedded root'):
                check(TABLE, headers)

    def compile(self, source):
        subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic-errors',
                        '-I', str(HEADERS), '-x', 'c', '-fsyntax-only', '-'],
                       input=source, text=True, check=True)

    def test_distinct_codes(self):
        self.compile('''
#include "effect.h"
#include "character.h"
#include "encounter.h"
_Static_assert(SPELL_CHARM_PERSON == 10 && EFFECT_SLOT_CHARM_GAZE == 84, "cast vs gaze handler");
_Static_assert(EFFECT_SLOT_CHARM_PERSON == 11, "charm dispatch");
_Static_assert(SPELL_CAUSE_BLINDNESS == 38 && EFFECT_SLOT_BLINDNESS_PENALTY == 33, "blindness");
_Static_assert(SPELL_HOLD_PERSON == 23 && SPELL_ALTERNATE_HOLD_PERSON == 49, "hold");
_Static_assert(EFFECT_SLOT_REQUEST_ONE_DRAIN_PASS == 85, "one requested pass");
_Static_assert(EFFECT_SLOT_REQUEST_TWO_DRAIN_PASSES == 86, "two requested passes");
_Static_assert(EFFECT_SLOT_REMOVE_SPIRITUAL_HAMMER == 137, "removal operation");
_Static_assert(CLASS_CLERIC == 0 && CLASS_FIGHTER == 2, "class codes");
_Static_assert(CLASS_MAGIC_USER == 5 && CLASS_THIEF == 6, "class codes");
_Static_assert(CONDITION_UP == 0 && CONDITION_PETRIFIED == 7, "conditions");
_Static_assert(SCRIPT_GOSUB == 2 && SCRIPT_PICTURE == 14, "script commands");
_Static_assert(SCRIPT_RETURN == 19 && SCRIPT_IF_EQUAL == 22, "commands");
''')

    def test_directions(self):
        root = Path(__file__).resolve().parents[2]
        binary = self.tmp / 'directions'
        subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Werror', '-pedantic-errors',
                        '-O2', '-DNDEBUG', '-I', root / 'include',
                        root / 'src/game/map/human/directions.c', root / 'tools/model/test_directions.c',
                        '-o', binary], check=True)
        subprocess.run([binary], check=True)

    def test_standalone_c11(self):
        names = ('map', 'character', 'item', 'effect', 'party', 'combatant', 'grid',
                 'encounter', 'game_state')
        includes = [f'#include "{name}.h"\n' for name in names]
        for source in includes + [''.join(includes)]:
            with self.subTest(source=source):
                self.compile(source * 2)


if __name__ == '__main__':
    unittest.main()
