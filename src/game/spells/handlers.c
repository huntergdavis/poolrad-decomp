#include "../common/runtime.h"
#include <assert.h>
void invoke_spell_handler(uint8_t spell_id)
{
    switch (spell_id) {
    case 1: cast_bless_spell(); break; /* OVL_0086_100F */
    case 2: cast_curse_spell(); break; /* OVL_0086_1040 */
    case 3: spell_cure_light_wounds(&current_game); break; /* OVL_0086_106B */
    case 4: cast_1d8_damage_spell(); break; /* OVL_0086_10A7 */
    case 5: cast_notice_spell(&current_game, NOTICE_DETECTION); break; /* OVL_0086_10E9 */
    case 6: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 7: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 8: cast_notice_spell(&current_game, NOTICE_RESIST_COLD); break; /* OVL_0086_1162 */
    case 9: cast_level_damage_spell(); break; /* OVL_0086_1190 */
    case 10: cast_charm_person(); break; /* OVL_0086_11DD */
    case 11: cast_notice_spell(&current_game, NOTICE_DETECTION); break; /* OVL_0086_10E9 */
    case 12: apply_spell_strength_pair(&current_game); break; /* OVL_0086_12A5 */
    case 13: show_reduction_notice_if_held(); break; /* OVL_0086_136E */
    case 14: cast_friends_spell(); break; /* OVL_0086_13D8 */
    case 15: cast_magic_missile(); break; /* OVL_0086_1439 */
    case 16: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 17: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 18: cast_notice_spell(&current_game, NOTICE_DETECTION); break; /* OVL_0086_10E9 */
    case 19: cast_notice_spell(&current_game, NOTICE_SHIELD); break; /* OVL_0086_1499 */
    case 20: cast_shocking_grasp(); break; /* OVL_0086_14C7 */
    case 21: cast_sleep_spell(); break; /* OVL_0086_151B */
    case 22: cast_notice_spell(&current_game, NOTICE_DETECTION); break; /* OVL_0086_10E9 */
    case 23: cast_hold_person(); break; /* OVL_0086_1658 */
    case 24: cast_notice_spell(&current_game, NOTICE_RESIST_FIRE); break; /* OVL_0086_17E9 */
    case 25: cast_notice_spell(&current_game, NOTICE_SILENCE); break; /* OVL_0086_1822 */
    case 26: spell_slow_poison(&current_game); break; /* OVL_0086_185B */
    case 27: cast_snake_charm(); break; /* OVL_0086_190F */
    case 28: spell_spiritual_hammer(&current_game); break; /* OVL_0086_19C3 */
    case 29: cast_notice_spell(&current_game, NOTICE_DETECTION); break; /* OVL_0086_10E9 */
    case 30: cast_notice_spell(&current_game, NOTICE_INVISIBILITY); break; /* OVL_0086_1A16 */
    case 31: cast_notice_spell(&current_game, NOTICE_KNOCK); break; /* OVL_0086_1A4F */
    case 32: cast_mirror_image(); break; /* OVL_0086_1A8A */
    case 33: cast_notice_spell(&current_game, NOTICE_RAY_OF_ENFEEBLEMENT); break; /* OVL_0086_1ACC */
    case 34: cast_stinking_cloud(); break; /* OVL_0086_1B11 */
    case 35: spell_strength(&current_game); break; /* OVL_0086_1F41 */
    case 36: cast_animate_dead(); break; /* OVL_0086_206F */
    case 37: spell_cure_blindness(); break; /* OVL_0086_2217 */
    case 38: cast_notice_spell(&current_game, NOTICE_CAUSE_BLINDNESS); break; /* OVL_0086_225D */
    case 39: spell_cure_disease(); break; /* OVL_0086_232F */
    case 40: cast_cause_disease(); break; /* OVL_0086_234C */
    case 41: spell_dispel_magic(&current_game); break; /* OVL_0086_2385 */
    case 42: cast_prayer_spell(); break; /* OVL_0086_24D6 */
    case 43: spell_remove_curse(); break; /* OVL_0086_2540 */
    case 44: cast_notice_spell(&current_game, NOTICE_BESTOW_CURSE); break; /* OVL_0086_2604 */
    case 45: cast_notice_spell(&current_game, NOTICE_BLINK); break; /* OVL_0086_263D */
    case 46: spell_dispel_magic(&current_game); break; /* OVL_0086_2385 */
    case 47: cast_fireball(); break; /* OVL_0086_266B */
    case 48: spell_haste(&current_game); break; /* OVL_0086_2892 */
    case 49: cast_hold_person(); break; /* OVL_0086_1658 */
    case 50: cast_notice_spell(&current_game, NOTICE_INVISIBILITY); break; /* OVL_0086_1A16 */
    case 51: cast_lightning_bolt(); break; /* OVL_0086_2BB7 */
    case 52: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 53: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 54: cast_notice_spell(&current_game, NOTICE_PROTECTION); break; /* OVL_0086_1123 */
    case 55: spell_slow(&current_game); break; /* OVL_0086_2C09 */
    case 56: restore_drained_level(); break; /* OVL_0086_2C43 */
    case 57: request_key_2a_removal_or_cast(&current_game); break; /* OVL_0086_2E02 */
    case 58: spell_healing(&current_game); break; /* OVL_0086_2E4D */
    case 59: spell_fixed_strength_pair(&current_game); break; /* OVL_0086_2EE5 */
    case 60: cast_wand_lightning_effect(); break; /* OVL_0086_2F4D */
    case 61: cast_notice_spell(&current_game, NOTICE_PARALYSIS); break; /* OVL_0086_2F99 */
    case 62: spell_cure_serious_wounds(&current_game); break; /* OVL_0086_2FD0 */
    case 63: cast_notice_spell(&current_game, NOTICE_INVISIBILITY_ALT); break; /* OVL_0086_302A */
    case 64: cast_fireball(); break; /* OVL_0086_266B */
    case 65: cast_2d4_plus_two_damage_spell(); break; /* OVL_0086_3058 */
    case 66: spell_handler_noop(); break; /* OVL_0086_3092 */
    case 67: cast_notice_spell(&current_game, NOTICE_READING); break; /* OVL_0086_30A2 */
    default: assert(!"invalid spell id");
    }
}
