#include "internal.h"

static bool text(PcHost *h, PcLabel site)
{
    return effect(h, PC_DISPATCH_TEXT, (PcRequest){.label = site});
}

static bool print(PcHost *h, PcLabel site)
{
    return effect(h, PC_DISPATCH_PRINT, (PcRequest){.label = site});
}

static bool ask(PcHost *h, PcLabel site, uint8_t *answer)
{
    return service_byte(h, PC_DISPATCH_ASK, (PcRequest){.label = site}, answer);
}

static bool use_spell(PcHost *h, PcLabel site)
{
    uint8_t spell;
    return get(h, PC_CALL_SPELL, &spell) &&
           effect(h, PC_DISPATCH_USE, (PcRequest){.label = site, .key = scalar(spell)});
}

static bool confirmation(PcHost *h)
{
    PcRef flag;
    uint8_t prompt, spell, answer;
    if (!get(h, PC_PROMPT_ENABLED, &prompt))
        return false;
    if (!prompt) {
        if (!get(h, PC_CALL_SPELL, &spell) ||
            !effect(h, PC_DISPATCH_PRINT, (PcRequest){.label = PC_PRIMARY, .key = scalar(spell)}) ||
            !text(h, PC_PRIMARY) || !print(h, PC_SECONDARY) || !text(h, PC_SECONDARY) ||
            !ask(h, PC_PRIMARY, &answer) || (answer == 'Y' && !use_spell(h, PC_PRIMARY)))
            return false;
    } else {
        if (!text(h, PC_TERTIARY) || !print(h, PC_TERTIARY) || !text(h, PC_QUATERNARY) ||
            !print(h, PC_QUATERNARY) || !text(h, PC_FIFTH) || !ask(h, PC_SECONDARY, &answer))
            return false;
        if (answer == 'Y' && (!ref(h, PC_CALL_RECORD, PC_FLAG, false, &flag) ||
                             !write_byte(h, PC_FLAG_VALUE, flag, 0, 1)))
            return false;
    }
    return set(h, PC_MODE, 0) && set(h, PC_RUN_LOOP, 0);
}

static bool member_ref(PcHost *h, PcRef *r)
{
    return ref(h, PC_SAVED_MEMBER, PC_MEMBER, true, r);
}

static bool point(PcHost *h, uint8_t *x, uint8_t *y, uint8_t *tx, uint8_t *ty)
{
    return get(h, PC_COORD_X, x) && get(h, PC_COORD_Y, y) &&
           get(h, PC_TARGET_X, tx) && get(h, PC_TARGET_Y, ty);
}

static bool present_effect(PcHost *h, PcLabel site, uint8_t a, uint8_t b)
{
    PcRef member, link;
    uint8_t value;
    return ref(h, PC_SAVED_MEMBER, PC_MEMBER, false, &member) &&
           read_ref(h, PC_ACTOR_LINK, member, 0, PC_LINK, false, &link) &&
           read_byte(h, PC_PRESENTATION_FIELD, link, 0, &value) &&
           effect(h, PC_DISPATCH_PRESENT, (PcRequest){.object = member, .label = site,
                  .key = scalar(value), .first = scalar(a), .second = scalar(b)});
}

static bool presentation(PcHost *h)
{
    PcRef member;
    uint8_t x, y, tx, ty, idx, value, spell;
    if (!effect(h, PC_ANIMATION, (PcRequest){.key = scalar(0x12)}) ||
        !member_ref(h, &member) || !service_byte(h, PC_POSITION_X, (PcRequest){.object = member}, &x) ||
        !set(h, PC_COORD_X, x) || !member_ref(h, &member) ||
        !service_byte(h, PC_POSITION_Y, (PcRequest){.object = member}, &y) ||
        !set(h, PC_COORD_Y, y) || !set(h, PC_EFFECT_INDEX, 0))
        return false;
    for (;;) {
        if (!advance(h) || !point(h, &x, &y, &tx, &ty) || !get(h, PC_EFFECT_INDEX, &idx) ||
            !service_byte(h, PC_DISPATCH_GRID, (PcRequest){.first = scalar(x), .second = scalar(y),
                          .third = scalar(tx), .fourth = scalar(ty), .key = scalar(idx)}, &value))
            return false;
        if (value)
            break;
        if (!get(h, PC_EFFECT_INDEX, &idx) || !set(h, PC_EFFECT_INDEX, (uint8_t)(idx + 1)))
            return false;
    }
    if (!member_ref(h, &member) || !get(h, PC_EFFECT_INDEX, &idx) ||
        !effect(h, PC_DISPATCH_FRAME, (PcRequest){.object = member, .key = scalar(idx), .first = scalar(1), .second = scalar(0)}) ||
        !effect(h, PC_DISPATCH_SOUND, (PcRequest){.label = PC_PRIMARY, .amount = scalar(0)}) ||
        !get(h, PC_CALL_SPELL, &spell) ||
        !effect(h, PC_DISPATCH_SOUND_SELECT, (PcRequest){.label = spell == 0x2f ? PC_PRIMARY : spell == 0x33 ? PC_SECONDARY : PC_TERTIARY}) ||
        !point(h, &x, &y, &tx, &ty) ||
        !effect(h, PC_POSITION_DRAW, (PcRequest){.first = scalar(x), .second = scalar(y),
                .third = scalar(tx), .fourth = scalar(ty), .key = scalar(4), .amount = scalar(0x1e)}) ||
        !effect(h, PC_DISPATCH_SOUND, (PcRequest){.label = PC_SECONDARY, .amount = scalar(10)}) ||
        !member_ref(h, &member) || !service_byte(h, PC_DISPATCH_QUERY, (PcRequest){.object = member, .first = scalar(0)}, &value))
        return false;
    return !value || (present_effect(h, PC_PRIMARY, 1, 1) && present_effect(h, PC_SECONDARY, 0, 0));
}

static bool chosen(PcHost *h)
{
    PcRef member;
    uint8_t mode, prompt, spell;
    return set(h, PC_RUN_LOOP, 0) && get(h, PC_GAME_MODE, &mode) &&
           (mode != 5 || presentation(h)) && member_ref(h, &member) &&
           effect(h, PC_DISPATCH_PREPARE, (PcRequest){.object = member}) &&
           get(h, PC_PROMPT_ENABLED, &prompt) && (prompt || use_spell(h, PC_SECONDARY)) &&
           get(h, PC_CALL_SPELL, &spell) && set(h, PC_SPELL_ID, spell) && get(h, PC_SPELL_ID, &spell) &&
           effect(h, PC_DISPATCH_INVOKE, (PcRequest){.key = scalar(spell)}) &&
           set(h, PC_SPELL_ID, 0) && set(h, PC_EFFECT_BUSY, 0);
}

bool pc_selected(PcHost *h)
{
    PcRef member, flag;
    uint8_t mode, spell, prompt, supported, running, second, answer;
    if (!ref(h, PC_LIVE_MEMBER, PC_MEMBER, true, &member) || !write_ref(h, PC_SAVED_MEMBER, member) ||
        !set(h, PC_RUN_LOOP, 1) || !get(h, PC_GAME_MODE, &mode))
        return false;
    if (mode != 5) {
        if (!get(h, PC_CALL_SPELL, &spell) || !read_byte(h, PC_SPELL_READY, global(), spell, &supported))
            return false;
        if (!supported && !confirmation(h))
            return false;
    }
    if (!get(h, PC_MODE, &mode))
        return false;
    if (mode) {
        if (!get(h, PC_PROMPT_ENABLED, &prompt))
            return false;
        if (!prompt && (!member_ref(h, &member) || !effect(h, PC_DISPATCH_NOTICE, (PcRequest){.object = member}) ||
                        !get(h, PC_CALL_SPELL, &spell) || !effect(h, PC_DISPATCH_SELECT, (PcRequest){.key = scalar(spell)})))
            return false;
    }
    for (;;) {
        if (!advance(h) || !get(h, PC_RUN_LOOP, &running))
            return false;
        if (!running)
            break;
        if (!get(h, PC_CALL_SPELL, &spell) || !get(h, PC_CALL_SECOND, &second) ||
            !ref(h, PC_CALL_RECORD, PC_FLAG, true, &flag) ||
            !effect(h, PC_DISPATCH_TARGET, (PcRequest){.object = flag, .key = scalar(spell), .first = scalar(second)}) ||
            !ref(h, PC_CALL_RECORD, PC_FLAG, false, &flag) || !read_byte(h, PC_FLAG_VALUE, flag, 0, &running))
            return false;
        if (running) {
            if (!chosen(h))
                return false;
        } else {
            if (!get(h, PC_GAME_MODE, &mode))
                return false;
            if (mode != 5) {
                if (!set(h, PC_RUN_LOOP, 0))
                    return false;
            } else {
                if (!get(h, PC_CALL_SECOND, &second))
                    return false;
                if (!second) {
                    if (!text(h, PC_SIXTH) || !ask(h, PC_TERTIARY, &answer))
                        return false;
                    if (answer != 'Y')
                        continue;
                }
                if (!text(h, PC_SEVENTH) || !effect(h, PC_DISPATCH_CANCEL, (PcRequest){0}) ||
                    !get(h, PC_PROMPT_ENABLED, &prompt) || (!prompt && !use_spell(h, PC_TERTIARY)) ||
                    !set(h, PC_RUN_LOOP, 0))
                    return false;
            }
        }
    }
    return effect(h, PC_DISPATCH_FINISH, (PcRequest){0}) && get(h, PC_GAME_MODE, &mode) &&
           (mode != 5 || effect(h, PC_DISPATCH_CLEAR, (PcRequest){0}));
}
