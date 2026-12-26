/* OVL_009E_175D, GAME.OVR unit 9Eh [175Dh,1848h).
 * Written by Gemini Helium from the disassembly; structured rewrite by Poolrad Researcher.
 * Checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_FAR(00BA, 2199)
DOS16_CALL_NEAR(0000)

enum {
    ARG_FLAG = 0x06,
    ARG_AMOUNT = 0x08,
    ARG_PTR = 0x0A,
    LOCAL_RESULT = 0x01,
    LOCAL_BUF = 0x05,
    CHAR_HEAL_CAP = 0x32,
    CHAR_STATUS = 0x10C,
    CHAR_STATUS_GUARD = 0x10D,
    CHAR_HEAL_VALUE = 0x11B,
    DS_MODE = 0x49F3
};

static void load_character_ptr(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + ARG_PTR));
}

static uint8_t read_character_byte(machine *m, cpu *c, uint16_t field)
{
    load_character_ptr(m, c);
    return rd8(m, c->es, (uint16_t)(c->di + field));
}

static void write_character_byte(machine *m, cpu *c, uint16_t field, uint8_t value)
{
    load_character_ptr(m, c);
    wr8(m, c->es, (uint16_t)(c->di + field), value);
}

static void push_character_ptr(machine *m, cpu *c)
{
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR + 2)));
    push16(m, c, rd16(m, c->ss, (uint16_t)(c->bp + ARG_PTR)));
}

/* A false function result means a refused call, not an ineligible heal. */
static bool check_healing(machine *m, cpu *c, bool *apply)
{
    uint8_t current = read_character_byte(m, c, CHAR_HEAL_VALUE);
    set_al(c, current);
    uint8_t cap = read_character_byte(m, c, CHAR_HEAL_CAP);
    cmp8(c, current, cap);
    if (current < cap) {
        uint8_t request = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
        cmp8(c, request, 0);
        if (request != 0) {
            *apply = true;
            return true;
        }
    }

    push_character_ptr(m, c);
    set_al(c, CHAR_HEAL_CAP);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - LOCAL_BUF);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_00BA_2199(m, c, 0x17A9))
        return false;

    uint8_t reply = get_al(c);
    set_al(c, or8(c, reply, reply));
    if (reply != 0) {
        *apply = false;
        return true;
    }
    /* The callback may have changed the frame argument. */
    uint8_t request = rd8(m, c->ss, (uint16_t)(c->bp + ARG_FLAG));
    cmp8(c, request, 0);
    *apply = request == 0;
    return true;
}

static void add_and_cap_healing(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_AMOUNT)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->dx = c->ax;
    set_al(c, read_character_byte(m, c, CHAR_HEAL_VALUE));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = add16(c, c->ax, c->dx);
    write_character_byte(m, c, CHAR_HEAL_VALUE, get_al(c));

    /* Read through the frame pointer again after the store, even with aliases. */
    uint8_t current = read_character_byte(m, c, CHAR_HEAL_VALUE);
    set_al(c, current);
    uint8_t cap = read_character_byte(m, c, CHAR_HEAL_CAP);
    cmp8(c, current, cap);
    if (current > cap) {
        set_al(c, read_character_byte(m, c, CHAR_HEAL_CAP));
        write_character_byte(m, c, CHAR_HEAL_VALUE, get_al(c));
    }
}

static bool update_status_after_healing(machine *m, cpu *c)
{
    uint8_t guard = read_character_byte(m, c, CHAR_STATUS_GUARD);
    cmp8(c, guard, 0);
    if (guard != 0)
        return true;

    uint8_t status = read_character_byte(m, c, CHAR_STATUS);
    cmp8(c, status, 5);
    if (status == 5)
        write_character_byte(m, c, CHAR_STATUS, 4);

    status = read_character_byte(m, c, CHAR_STATUS);
    cmp8(c, status, 4);
    if (status != 4)
        return true;

    uint8_t mode = rd8(m, c->ds, DS_MODE);
    cmp8(c, mode, 5);
    if (mode == 5)
        return true;

    set_al(c, 0x4E);
    push16(m, c, c->ax);
    push_character_ptr(m, c);
    c->ax = xor16(c, c->ax, c->ax);
    c->dx = xor16(c, c->dx, c->dx);
    push16(m, c, c->dx);
    push16(m, c, c->ax);
    set_al(c, 1);
    push16(m, c, c->ax);
    return call_near_0000(m, c, 0x183B);
}

static bool heal_character(machine *m, cpu *c)
{
    wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 0);
    set_al(c, read_character_byte(m, c, CHAR_STATUS));
    push16(m, c, c->ax);
    c->di = 0x173D;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0DC0(m, c, 0x177A))
        return false;

    /* The membership call returns its answer in ZF, not in a register. */
    if (!flag_z(c)) {
        bool apply;
        if (!check_healing(m, c, &apply))
            return false;
        if (apply) {
            add_and_cap_healing(m, c);
            if (!update_status_after_healing(m, c))
                return false;
            wr8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT), 1);
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - LOCAL_RESULT)));
    return true;
}

static void ovl_009e_175d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6);
    if (!heal_character(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_ovl_009e_175d, 0x175Du, ovl_009e_175d)
