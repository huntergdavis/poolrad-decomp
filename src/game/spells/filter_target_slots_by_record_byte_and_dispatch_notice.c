/* OVL_0086_0F4F, GAME.OVR unit 86h [0F4Fh,1004h).
 * Written by Gemini Helium from the disassembly, made more readable by the coordinator;
 * checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(00BA, 2433)
DOS16_CALL_NEAR(08C3)

/* Frame bytes: the entry number of the loop, and the number of entries when it began. */
enum { ENTRY = 0x2A, COUNT = 0x2B, WANTED = 0x0A };

/* DI = 4 * entry number. The target list is at DS:6C91h + DI: entry 1 is DS:6C95h. */
static void load_slot_offset(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - ENTRY)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->di = c->ax;
    c->di = shl16(c, c->di, 1);
    c->di = shl16(c, c->di, 1);
}

/* Calls 00BA:2433 with the entry's far pointer and 1. False when it did not come back. */
static bool ask_2433(machine *m, cpu *c)
{
    load_slot_offset(m, c);
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C93)));
    push16(m, c, rd16(m, c->ds, (uint16_t)(c->di + 0x6C91)));
    set_al(c, 1);
    push16(m, c, c->ax);
    return call_00BA_2433(m, c, 0x0FC4);
}

/* One entry of the target list: takes it off when its record's byte +10Eh is not the wanted
 * value, or when the spell ID is 1, the mode is 5 and 00BA:2433 returns a nonzero byte. */
static bool filter_entry(machine *m, cpu *c)
{
    load_slot_offset(m, c);
    c->di = les(m, c, c->ds, (uint16_t)(c->di + 0x6C91));
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x10E)));
    const uint8_t wanted = rd8(m, c->ss, (uint16_t)(c->bp + WANTED));
    cmp8(c, get_al(c), wanted);

    bool clear = get_al(c) != wanted;
    if (!clear) {
        const uint8_t spell_id = rd8(m, c->ds, PR_CURRENT_SPELL_ID);
        cmp8(c, spell_id, 1);
        if (spell_id == 1) {
            const uint8_t mode = rd8(m, c->ds, PR_GAME_MODE);
            cmp8(c, mode, 5);
            if (mode == 5) {
                if (!ask_2433(m, c))
                    return false;
                set_al(c, or8(c, get_al(c), get_al(c)));
                clear = get_al(c) != 0;
            }
        }
    }

    if (clear) {
        load_slot_offset(m, c);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ds, (uint16_t)(c->di + 0x6C91), c->ax);
        wr16(m, c->ds, (uint16_t)(c->di + 0x6C93), c->ax);
    }
    return true;
}

static bool body(machine *m, cpu *c)
{
    /* Copy the text argument, at most 28h characters, to the buffer at bp-29h. */
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 6));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0x28;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x0F68))
        return false;

    /* Filter the entries 1 to DS:6C94. */
    wr8(m, c->ds, 0x6820, 1);
    set_al(c, rd8(m, c->ds, 0x6C94));
    wr8(m, c->ss, (uint16_t)(c->bp - COUNT), get_al(c));
    set_al(c, 1);
    uint8_t count = rd8(m, c->ss, (uint16_t)(c->bp - COUNT));
    cmp8(c, get_al(c), count);
    if (get_al(c) <= count) {
        wr8(m, c->ss, (uint16_t)(c->bp - ENTRY), get_al(c));
        for (;;) {
            if (!filter_entry(m, c))
                return false;
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - ENTRY)));
            count = rd8(m, c->ss, (uint16_t)(c->bp - COUNT));
            cmp8(c, get_al(c), count);
            if (get_al(c) == count)
                break;
            wr8(m, c->ss, (uint16_t)(c->bp - ENTRY), inc8(c, rd8(m, c->ss, (uint16_t)(c->bp - ENTRY))));
        }
    }

    /* Pass the spell ID, four words with a zero low byte and the copied text to +08C3. */
    set_al(c, rd8(m, c->ds, PR_CURRENT_SPELL_ID));
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    set_al(c, 0);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x29);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    return call_near_08C3(m, c, 0x0FFE);
}

static void ovl_0086_0f4f(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x2C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 6);
}

DOS16_HANDLER(pr_filter_target_slots_by_record_byte_and_dispatch_notice, 0x0F4Fu, ovl_0086_0f4f)
