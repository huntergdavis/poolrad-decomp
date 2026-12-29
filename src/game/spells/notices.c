#include "../common/runtime.h"
#include <assert.h>




struct notice_spell_entry {
    enum text_id text;
    uint8_t param_override;
    uint8_t effect_trigger;
    uint8_t damage_dice;
    uint8_t damage_flags;
};

static const struct notice_spell_entry notice_spells[] = {
    [NOTICE_DETECTION]          = { TEXT_NOTICE_DETECTION,          0x00, 0, 0, 0 },
    [NOTICE_PROTECTION]         = { TEXT_NOTICE_PROTECTION,         0x00, 0, 0, 0 },
    [NOTICE_RESIST_COLD]        = { TEXT_NOTICE_RESIST_COLD,        0x00, 0, 0, 0 },
    [NOTICE_SHIELD]             = { TEXT_NOTICE_SHIELD,             0x00, 0, 0, 0 },
    [NOTICE_RESIST_FIRE]        = { TEXT_NOTICE_RESIST_FIRE,        0x00, 0, 0, 0 },
    [NOTICE_SILENCE]            = { TEXT_NOTICE_SILENCE,            0x00, 0, 0, 0 },
    [NOTICE_INVISIBILITY]       = { TEXT_NOTICE_INVISIBILITY,       0x00, 0, 0, 0 },
    [NOTICE_KNOCK]              = { TEXT_NOTICE_KNOCK,              0x00, 0, 0, 0 },
    [NOTICE_RAY_OF_ENFEEBLEMENT]= { TEXT_NOTICE_RAY_OF_ENFEEBLEMENT,0x00, 0, 0, 0 },
    [NOTICE_CAUSE_BLINDNESS]    = { TEXT_NOTICE_CAUSE_BLINDNESS,    0x00, 0, 0, 0 },
    [NOTICE_BESTOW_CURSE]       = { TEXT_NOTICE_BESTOW_CURSE,       0x00, 0, 0, 0 },
    [NOTICE_BLINK]              = { TEXT_NOTICE_BLINK,              0x00, 0, 0, 0 },
    [NOTICE_PARALYSIS]          = { TEXT_NOTICE_PARALYSIS,          0x00, 0, 0, 0 },
    [NOTICE_INVISIBILITY_ALT]   = { TEXT_NOTICE_INVISIBILITY_ALT,   0x00, 0, 0, 0 },
    [NOTICE_READING]            = { TEXT_NOTICE_READING,            0xFF, 1, 0, 0 }
};

/* Cast a notice-only spell using its table entry for text and options. */
void cast_notice_spell(const struct game_state *game, enum notice_spell_kind kind)
{
    assert((unsigned)kind < sizeof(notice_spells) / sizeof(notice_spells[0]));
    const struct notice_spell_entry *entry = &notice_spells[kind];
    apply_spell_to_target_list(game->current_spell, entry->param_override,
                               entry->effect_trigger, entry->damage_dice,
                               entry->damage_flags, game_text(entry->text));
}
