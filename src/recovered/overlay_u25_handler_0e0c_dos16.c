/* OVL_0025_0E0C: Load the ECL word addressed by the word at BP+6.
 * AX returns the window word, hook result, zero-extended script byte or
 * class-4 mapping. An unmapped address leaves the result word in SS unchanged;
 * AX then returns whatever word was already there. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_NEAR(06FB)
DOS16_CALL_NEAR(07BC)

enum {
    ECL_ADDRESS = 6,
    RESULT_WORD = -2,
    ADDRESS_CLASS = -3,
    HOOK_HANDLED = -4,

    WINDOW_0_PTR = 0x49D2,
    WINDOW_1_PTR = 0x49D6,
    WINDOW_2_PTR = 0x49DA,
    SCRIPT_PTR = 0x49DE,
    WINDOW_0_BIAS = 0x6E00,
    WINDOW_1_BIAS = 0x2A00,
    WINDOW_2_BIAS = -0x2E00,
    SCRIPT_BIAS = 0x6700,
    HIGH_MAP_BASE = 0xC04B,

    DS_6F6E = 0x6F6E, /* UNKNOWN: DS_6F6E - word returned for ECL address 00B1h. */
    DS_6F6A = 0x6F6A, /* UNKNOWN: DS_6F6A - word returned for ECL address 00FBh. */
    DS_6F6C = 0x6F6C, /* UNKNOWN: DS_6F6C - word returned for ECL address 00FCh. */
    DS_6AAD = 0x6AAD, /* UNKNOWN: DS_6AAD - byte sign-extended for C04Bh. */
    DS_6AAE = 0x6AAE, /* UNKNOWN: DS_6AAE - byte sign-extended for C04Ch. */
    DS_6AAF = 0x6AAF, /* UNKNOWN: DS_6AAF - unsigned byte at 033Dh, halved at C04Dh. */
    DS_6AB0 = 0x6AB0, /* UNKNOWN: DS_6AB0 - byte zero-extended for C04Eh. */
    DS_6AB1 = 0x6AB1  /* UNKNOWN: DS_6AB1 - byte zero-extended for C04Fh. */
};

/* U25 +06FB takes the address word and returns its class in AL. */
static bool classify_address(machine *m, cpu *c, uint16_t return_ip)
{
    push_frame_word(m, c, ECL_ADDRESS);
    if (!call_near_06FB(m, c, return_ip))
        return false;
    frame_store8(m, c, ADDRESS_CLASS, get_al(c));
    return true;
}

static bool class_is(cpu *c, uint8_t address_class)
{
    cmp8(c, get_al(c), address_class);
    return get_al(c) == address_class;
}

static void load_window_word(machine *m, cpu *c, uint16_t window_ptr, int bias)
{
    c->ax = frame_word(m, c, ECL_ADDRESS);
    c->ax = shl16(c, c->ax, 1);
    c->di = les(m, c, c->ds, window_ptr);
    c->di = add16(c, c->di, c->ax);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + bias));
    frame_store16(m, c, RESULT_WORD, c->ax);
}

static bool load_with_hook(machine *m, cpu *c)
{
    push_frame_word(m, c, ECL_ADDRESS);
    dos16_push_ss_di_offset(m, c, frame_address(c, HOOK_HANDLED));
    if (!call_near_07BC(m, c, 0x0E4D))
        return false;

    /* The hook's AX is stored even when the by-reference byte requests a fallback. */
    frame_store16(m, c, RESULT_WORD, c->ax);
    uint8_t handled = frame_byte(m, c, HOOK_HANDLED);
    cmp8(c, handled, 0);
    if (handled == 0)
        load_window_word(m, c, WINDOW_1_PTR, WINDOW_1_BIAS);
    return true;
}

static void load_script_byte(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ECL_ADDRESS);
    c->di = les(m, c, c->ds, SCRIPT_PTR);
    c->di = add16(c, c->di, c->ax);
    dos16_zero_extend_byte_ax(c, rd8(m, c->es, (uint16_t)(c->di + SCRIPT_BIAS)));
    frame_store16(m, c, RESULT_WORD, c->ax);
}

static bool address_is(cpu *c, uint16_t address)
{
    cmp16(c, c->ax, address);
    return c->ax == address;
}

static void load_low_mapping(machine *m, cpu *c)
{
    c->ax = frame_word(m, c, ECL_ADDRESS);
    if (address_is(c, 0xB1)) {
        c->ax = rd16(m, c->ds, DS_6F6E);
    } else if (address_is(c, 0xFB)) {
        c->ax = rd16(m, c->ds, DS_6F6A);
    } else if (address_is(c, 0xFC)) {
        c->ax = rd16(m, c->ds, DS_6F6C);
    } else if (address_is(c, 0x33D)) {
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, DS_6AAF));
    } else {
        /* Both outcomes leave the result alone, but the comparison sets return flags. */
        cmp16(c, c->ax, 0x35F);
        return;
    }
    frame_store16(m, c, RESULT_WORD, c->ax);
}

static void load_high_mapping(machine *m, cpu *c)
{
    /* The high range replaces the argument itself with the relative address. */
    c->ax = frame_word(m, c, ECL_ADDRESS);
    c->ax = sub16(c, c->ax, HIGH_MAP_BASE);
    frame_store16(m, c, ECL_ADDRESS, c->ax);
    c->ax = frame_word(m, c, ECL_ADDRESS);

    if (address_is(c, 0)) {
        set_al(c, rd8(m, c->ds, DS_6AAD));
        cbw(c);
    } else if (address_is(c, 1)) {
        set_al(c, rd8(m, c->ds, DS_6AAE));
        cbw(c);
    } else if (address_is(c, 2)) {
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, DS_6AAF));
        c->ax = shr16(c, c->ax, 1);
    } else if (address_is(c, 3)) {
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, DS_6AB0));
    } else if (address_is(c, 4)) {
        dos16_zero_extend_byte_ax(c, rd8(m, c->ds, DS_6AB1));
    } else {
        cmp16(c, c->ax, 0xE);
        return;
    }
    frame_store16(m, c, RESULT_WORD, c->ax);
}

static void ovl_0025_0e0c(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 6);
    if (!classify_address(m, c, 0x0E19))
        return;
    frame_store8(m, c, HOOK_HANDLED, 0);

    set_al(c, frame_byte(m, c, ADDRESS_CLASS));
    if (class_is(c, 0)) {
        load_window_word(m, c, WINDOW_0_PTR, WINDOW_0_BIAS);
    } else if (class_is(c, 1)) {
        if (!load_with_hook(m, c))
            return;
    } else if (class_is(c, 2)) {
        load_window_word(m, c, WINDOW_2_PTR, WINDOW_2_BIAS);
    } else if (class_is(c, 3)) {
        load_script_byte(m, c);
    } else if (class_is(c, 4)) {
        uint16_t address = frame_word(m, c, ECL_ADDRESS);
        cmp16(c, address, HIGH_MAP_BASE);
        if (address < HIGH_MAP_BASE)
            load_low_mapping(m, c);
        else
            load_high_mapping(m, c);
    }

    c->ax = frame_word(m, c, RESULT_WORD);
    LEAVE_FRAME(m, c, 2);
}

DOS16_HANDLER(pr_ovl_0025_0e0c, 0x0E0Cu, ovl_0025_0e0c)
