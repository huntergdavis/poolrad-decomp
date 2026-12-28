/* OVL_0025_0A74: ECL store hook for the address word at BP+8 and value word at BP+6.
 * Replace the address with its offset from 6B00h. Selected offsets update the
 * live member or DS flags, push a DAX disk selector, or load a wall set.
 * No separate result; some stores also change the value argument in place. */
#include "dos16.h"
#include "ds_names.h"
#include "poolrad/readable/dos_helpers.h"

/* DS:84D3 - byte set to 1 for a zero store at 6B00h. */
/* DS:84D2 - byte set to 1 for a zero store at 6C00h. */

DOS16_CALL_FAR(0802, 094A)
DOS16_CALL_FAR(03D5, 003E)

enum {
    STORE_VALUE = 6,
    ECL_ADDRESS = 8,
    BYTE_INDEX = -1,
    STORE_BASE = 0x6B00,

    FIELD_17 = 0x17,   /* UNKNOWN: FIELD_17 - displacement for indexed byte stores, indices 1..51h. */
    FIELD_84 = 0x84,   /* UNKNOWN: FIELD_84 - low byte of the adjusted word at relative address B8h. */
    FIELD_88 = 0x88,   /* UNKNOWN: FIELD_88 - word written for relative address BBh. */
    FIELD_8A = 0x8A,   /* UNKNOWN: FIELD_8A - word written for relative address BDh. */
    FIELD_8C = 0x8C,   /* UNKNOWN: FIELD_8C - word written for relative address BFh. */
    FIELD_8E = 0x8E,   /* UNKNOWN: FIELD_8E - word written for relative address C1h. */
    FIELD_90 = 0x90,   /* UNKNOWN: FIELD_90 - word written for relative address C3h. */
    FIELD_B8 = 0xB8,   /* UNKNOWN: FIELD_B8 - word written for relative address F7h. */
    FIELD_BA = 0xBA,   /* UNKNOWN: FIELD_BA - low byte written for relative address F9h. */
    FIELD_10C = 0x10C, /* UNKNOWN: FIELD_10C - byte set to 7 on the 87h comparison at 6C00h. */
    FIELD_10D = 0x10D, /* UNKNOWN: FIELD_10D - byte cleared for unsigned values >= 80h at 6C00h. */
    FIELD_10E = 0x10E, /* UNKNOWN: FIELD_10E - byte set to 1 for 81h, 0 for 0 or 80h at 6C0Ch. */
    FIELD_10F = 0x10F  /* UNKNOWN: FIELD_10F - byte set to 1 for 80h or 81h, 0 for 0 at 6C0Ch. */
};

static bool address_is(cpu *c, uint16_t address)
{
    cmp16(c, c->ax, address);
    return c->ax == address;
}

static bool is_indexed_store(cpu *c)
{
    cmp16(c, c->ax, 0x20);
    if (c->ax < 0x20)
        return false;
    cmp16(c, c->ax, 0x70);
    return c->ax <= 0x70;
}

static void store_indexed_byte(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ECL_ADDRESS);
    c->ax = sub16(c, c->ax, 0x1F);
    frame_store8(m, c, BYTE_INDEX, get_al(c));

    set_dl(c, frame_byte(m, c, STORE_VALUE));
    dos16_zero_extend_ss_byte_ax(m, c, frame_address(c, BYTE_INDEX));
    load_live_member(m, c);
    c->di = add16(c, c->di, c->ax);
    wr8(m, c->es, (uint16_t)(c->di + FIELD_17), get_dl(c));
}

static void store_adjusted_byte(machine *m, cpu *c)
{
    /* The unsigned threshold and subtraction apply to the full argument word. */
    uint16_t value = frame_word(m, c, STORE_VALUE);
    cmp16(c, value, 0xB2);
    if (value > 0xB2)
        frame_store16(m, c, STORE_VALUE, sub16(c, frame_word(m, c, STORE_VALUE), 0x32));

    set_al(c, frame_byte(m, c, STORE_VALUE));
    dos16_les_di_write_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, FIELD_84);
}

static void store_member_word(machine *m, cpu *c, uint16_t field)
{
    c->ax = frame_word(m, c, STORE_VALUE);
    dos16_les_di_write_ax(m, c, c->ds, PR_LIVE_MEMBER_PTR, field);
}

static void set_member_byte(machine *m, cpu *c, uint16_t field, uint8_t value)
{
    load_live_member(m, c);
    wr8(m, c->es, (uint16_t)(c->di + field), value);
}

static void set_flag_if_zero(machine *m, cpu *c, uint16_t flag)
{
    uint16_t value = frame_word(m, c, STORE_VALUE);
    cmp16(c, value, 0);
    if (value == 0)
        wr8(m, c->ds, flag, 1);
}

static void store_at_6c00(machine *m, cpu *c)
{
    /* Each member write can alias the value used in the next test. */
    uint16_t value = frame_word(m, c, STORE_VALUE);
    cmp16(c, value, 0x80);
    if (value >= 0x80) {
        set_member_byte(m, c, FIELD_10D, 0);
        value = frame_word(m, c, STORE_VALUE);
        cmp16(c, value, 0x87);
        if (value == 0x87)
            set_member_byte(m, c, FIELD_10C, 7);
    }
    set_flag_if_zero(m, c, PR_HAS_CHARACTER_REFRESH_ZERO_STORE);
}

static void store_at_6c0c(machine *m, cpu *c)
{
    /* Unlike 6C00h, select the byte pair from a single word read. */
    c->ax = frame_word(m, c, STORE_VALUE);
    cmp16(c, c->ax, 0);
    if (c->ax == 0) {
        set_member_byte(m, c, FIELD_10E, 0);
        set_member_byte(m, c, FIELD_10F, 0);
        return;
    }
    cmp16(c, c->ax, 0x80);
    if (c->ax == 0x80) {
        set_member_byte(m, c, FIELD_10E, 0);
        set_member_byte(m, c, FIELD_10F, 1);
        return;
    }
    cmp16(c, c->ax, 0x81);
    if (c->ax == 0x81) {
        set_member_byte(m, c, FIELD_10E, 1);
        set_member_byte(m, c, FIELD_10F, 1);
    }
}

static bool load_wall_set(machine *m, cpu *c, uint8_t slot, uint16_t return_ip)
{
    uint16_t value = frame_word(m, c, STORE_VALUE);
    cmp16(c, value, 0x80);
    if (value <= 0x80)
        return true;

    /* LoadWallSet takes the masked ID followed by the slot, each pushed via AL. */
    c->ax = frame_word(m, c, STORE_VALUE);
    c->ax = and16(c, c->ax, 0x7F);
    frame_store16(m, c, STORE_VALUE, c->ax);
    push_byte_arg(m, c, frame_byte(m, c, STORE_VALUE));
    push_byte_arg(m, c, slot);
    return call_03D5_003E(m, c, return_ip);
}

static bool apply_store_hook(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ECL_ADDRESS);
    c->ax = sub16(c, c->ax, STORE_BASE);
    frame_store16(m, c, ECL_ADDRESS, c->ax);
    c->ax = frame_word(m, c, ECL_ADDRESS);

    /* Compare relative addresses in order, stopping at the first match. */
    if (address_is(c, 0)) {
        set_flag_if_zero(m, c, PR_HAS_PARTY_REFRESH_ZERO_STORE);
    } else if (is_indexed_store(c)) {
        store_indexed_byte(m, c);
    } else if (address_is(c, 0xB8)) {
        store_adjusted_byte(m, c);
    } else if (address_is(c, 0xBB)) {
        store_member_word(m, c, FIELD_88);
    } else if (address_is(c, 0xBD)) {
        store_member_word(m, c, FIELD_8A);
    } else if (address_is(c, 0xBF)) {
        store_member_word(m, c, FIELD_8C);
    } else if (address_is(c, 0xC1)) {
        store_member_word(m, c, FIELD_8E);
    } else if (address_is(c, 0xC3)) {
        store_member_word(m, c, FIELD_90);
    } else if (address_is(c, 0xF7)) {
        store_member_word(m, c, FIELD_B8);
    } else if (address_is(c, 0xF9)) {
        set_al(c, frame_byte(m, c, STORE_VALUE));
        dos16_les_di_write_al(m, c, c->ds, PR_LIVE_MEMBER_PTR, FIELD_BA);
    } else if (address_is(c, 0x100)) {
        store_at_6c00(m, c);
    } else if (address_is(c, 0x10C)) {
        store_at_6c0c(m, c);
    } else if (address_is(c, 0x312)) {
        /* Push the new DAX disk selector in AL, retaining AH from the address. */
        push_byte_arg(m, c, frame_byte(m, c, STORE_VALUE));
        return call_0802_094A(m, c, 0x0C08);
    } else if (address_is(c, 0x322)) {
        return load_wall_set(m, c, 1, 0x0C2B);
    } else if (address_is(c, 0x324)) {
        return load_wall_set(m, c, 2, 0x0C4E);
    } else if (address_is(c, 0x326)) {
        return load_wall_set(m, c, 3, 0x0C71);
    }
    return true;
}

static void ovl_0025_0a74(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    if (!apply_store_hook(m, c))
        return;
    LEAVE_FRAME(m, c, 4);
}

DOS16_HANDLER(pr_apply_ecl_class1_special_store_hook, 0x0A74u, ovl_0025_0a74)
