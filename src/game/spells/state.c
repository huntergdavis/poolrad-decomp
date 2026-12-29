#include "../common/runtime.h"
struct item *current_spell_item; /* 6B80 */
uint8_t sleep_budget_remaining, last_sleep_target_cost; /* 4844/45: reused by 12A5 */

/* One owner per DS cell. The rest loop and spell countdowns share arrays. */
uint8_t pending_study_counters[73], member_effect_active_flags[72];
uint16_t rest_heal_counter, rest_interruption_counter;
uint8_t resting_active, camp_script_active;
uint8_t character_view_redraw_pending, spell_level_override_flag, spell_area_effect_active;
uint8_t effect_removal_blocked, spell_target_count, morale_score;
uint16_t spell_sound_default, spell_sound_alt_b;
struct character *spell_target_list[73], *selected_spell_target;

struct spell_row spell_table[68];
void load_spell_tables(const uint8_t *ds)
{
    /* 31FAh + 16*id. 31FB is both the group heading and level. */
    for (unsigned i=0;i<68;i++) {
        const uint8_t *p=ds+0x31fa+16*i;
        spell_table[i]=(struct spell_row){
            .school=p[0], .group=p[1], .level=p[1],
            .base_range_tiles=p[2], .range_per_level_tiles=p[3],
            .duration_base=p[4], .duration_per_level=p[5],
            .target_mode=p[6], .camp_target_mode=p[7],
            .save_flag=p[8], .save_category=p[9], .effect_id=p[10],
            .usable_in_combat=p[11], .casting_time=p[12],
            .target_level_limit=p[13], .target_filter=p[14], .target_radius=p[15]
        };
    }
    spell_sound_default=ds[0x2618] | (uint16_t)ds[0x2619]<<8;
    spell_sound_alt_b=ds[0x2624] | (uint16_t)ds[0x2625]<<8;
}
