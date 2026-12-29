#include "../common/runtime.h"

/* DS:6B84, separate from the per-spell procedure entries at 6B88. */
static void camp_targets(uint8_t spell, uint8_t auto_mode, bool *ok)
{
    /* 0086:0A91 does not consume the auto-mode value. */
    (void)auto_mode;
    prepare_spell_target_list(spell,ok);
}
static void (*picker)(uint8_t,uint8_t,bool *) = camp_targets;

void bind_active_combat_callback(void) { picker=collect_spell_target_pointers; }
void rebind_default_combat_callback(void) { picker=camp_targets; }
void select_spell_targets_for_mode(uint8_t spell, uint8_t auto_mode, bool *ok)
{
    picker(spell,auto_mode,ok);
}
