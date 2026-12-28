/* OVL_0025_054E, GAME.OVR unit 25h [054Eh,06AFh).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(03CA, 0025)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03D0, 002A)
DOS16_CALL_FAR(03D0, 0043)
DOS16_CALL_FAR(03D0, 0025)
DOS16_CALL_NEAR(0511)

enum {
    ARG_BYTES     = 0x0Au,
    FRAME_SIZE    = 0x10u,

    /* Arguments (relative to BP) */
    ARG_STATE_PTR = 0x06u,   /* far pointer to 2-byte state flags */
    ARG_MODE      = 0x0Au,   /* byte parameter */
    ARG_PARAM_C   = 0x0Cu,   /* byte parameter */
    ARG_PARAM_E   = 0x0Eu,   /* byte parameter */

    /* Locals (subtracted from BP) */
    FRAME_LOCAL_9 = 0x09u,   /* byte: ARG_MODE + 1 */
    FRAME_BUF_D   = 0x0Du,   /* buffer passed to 0AF8:0B0B with cs:054A */
    FRAME_BUF_F   = 0x0Fu,   /* buffer passed to 0AF8:0B0B with cs:0544 */

    /* Code-segment data offsets */
    CS_DATA_0544  = 0x0544u,
    CS_DATA_054A  = 0x054Au,

    /* Data-segment globals */
    DS_49D6       = 0x49D6u, /* far pointer to object with word at +0x5C2 */
    DS_49F6       = 0x49F6u,
    DS_49FA       = 0x49FAu,
    DS_6AAC       = 0x6AACu,
    DS_6ABE       = 0x6ABEu,
    DS_6AC4       = 0x6AC4u,
    DS_6AC6       = 0x6AC6u,
    DS_84E1       = 0x84E1u,
    DS_84E3       = 0x84E3u,
    DS_84E9       = 0x84E9u,
    DS_84EA       = 0x84EAu,

    /* Structure field offsets and sentinel values */
    STATE_OFF_0   = 0x00u,
    STATE_OFF_1   = 0x01u,
    OBJ_OFF_5C2   = 0x05C2u,
    SPECIAL_5C2   = 0x00FFu
};

/* Loads the far state pointer from ss:[bp + ARG_STATE_PTR] into ES:DI and returns DI. */
static uint16_t load_state_ptr(machine *m, cpu *c)
{
    return les(m, c, c->ss, (uint16_t)(c->bp + ARG_STATE_PTR));
}

/* Loads the far object pointer from ds:DS_49D6 into ES:DI and returns DI. */
static uint16_t load_obj_ptr(machine *m, cpu *c)
{
    return les(m, c, c->ds, DS_49D6);
}

/* Pushes ss:(bp - frame_off) and cs:cs_off, then calls 0AF8:0B0B. */
static bool call_0af8_0b0b_with_buf(machine *m, cpu *c, uint16_t frame_off, uint16_t cs_off, uint16_t ret_ip)
{
    c->di = (uint16_t)(c->bp - frame_off);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = cs_off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    return call_0AF8_0B0B(m, c, ret_ip);
}

/* Pushes byte ss:[bp + arg_off] (in AL/AX), flag (in AL/AX), and ds:DS_6ABE, then calls 03D0:002A. */
static bool call_03d0_002a_with_flag(machine *m, cpu *c, uint16_t arg_off, uint8_t flag, uint16_t ret_ip)
{
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + arg_off)));
    push16(m, c, c->ax);
    set_al(c, flag);
    push16(m, c, c->ax);
    c->di = DS_6ABE;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    return call_03D0_002A(m, c, ret_ip);
}

/* Pushes value (in AL/AX) and ds:DS_6ABE, then calls 03D0:0043. */
static bool call_03d0_0043_with_al(machine *m, cpu *c, uint8_t value, uint16_t ret_ip)
{
    set_al(c, value);
    push16(m, c, c->ax);
    c->di = DS_6ABE;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    return call_03D0_0043(m, c, ret_ip);
}

/* Body of OVL_0025_054E. Returns false only if an outside call is refused; true otherwise. */
static bool ovl_0025_054e_body(machine *m, cpu *c)
{
    /* If state[1] == 0 and state[0] != 0, invoke 03CA:0025. */
    c->di = load_state_ptr(m, c);
    {
        uint8_t state1 = rd8(m, c->es, (uint16_t)(c->di + STATE_OFF_1));
        cmp8(c, state1, 0u);
        if (state1 == 0u) {
            c->di = load_state_ptr(m, c);
            {
                uint8_t state0 = rd8(m, c->es, (uint16_t)(c->di + STATE_OFF_0));
                cmp8(c, state0, 0u);
                if (state0 != 0u && !call_03CA_0025(m, c, 0x056Cu))
                    return false;
            }
        }
    }

    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE)));
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    wr8(m, c->ss, (uint16_t)(c->bp - FRAME_LOCAL_9), get_al(c));

    /* When state[1] == 0, initialize state[0] if unset, then notify 03D0:0043. */
    c->di = load_state_ptr(m, c);
    {
        uint8_t state1 = rd8(m, c->es, (uint16_t)(c->di + STATE_OFF_1));
        cmp8(c, state1, 0u);
        if (state1 == 0u) {
            c->di = load_state_ptr(m, c);
            {
                uint8_t state0 = rd8(m, c->es, (uint16_t)(c->di + STATE_OFF_0));
                cmp8(c, state0, 0u);
                if (state0 == 0u) {
                    uint8_t pending = rd8(m, c->ds, DS_6AAC);
                    cmp8(c, pending, 0u);
                    if (pending != 0u) {
                        wr8(m, c->ds, DS_6AAC, 0u);
                        if (!call_03CA_0025(m, c, 0x0599u))
                            return false;
                    }
                    if (!call_0af8_0b0b_with_buf(m, c, FRAME_BUF_F, CS_DATA_0544, 0x05A8u))
                        return false;
                    if (!call_03d0_002a_with_flag(m, c, ARG_PARAM_E, 1u, 0x05B9u))
                        return false;
                    c->di = load_state_ptr(m, c);
                    wr8(m, c->es, (uint16_t)(c->di + STATE_OFF_0), 1u);
                    wr8(m, c->ds, DS_84E3, 1u);
                }
            }
            {
                uint8_t flag_49fa = rd8(m, c->ds, DS_49FA);
                cmp8(c, flag_49fa, 1u);
                if (flag_49fa == 1u) {
                    if (!call_03d0_0043_with_al(m, c, rd8(m, c->ss, (uint16_t)(c->bp - FRAME_LOCAL_9)), 0x05DAu))
                        return false;
                } else {
                    if (!call_03d0_0043_with_al(m, c, 2u, 0x05E9u))
                        return false;
                }
            }
        }
    }

    /* Early exit if state[1] != 0 and DS:84EA matches [DS:49D6]->+0x5C2. */
    c->di = load_state_ptr(m, c);
    {
        uint8_t state1 = rd8(m, c->es, (uint16_t)(c->di + STATE_OFF_1));
        cmp8(c, state1, 0u);
        if (state1 != 0u) {
            set_al(c, rd8(m, c->ds, DS_84EA));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->di = load_obj_ptr(m, c);
            {
                uint16_t obj_val = rd16(m, c->es, (uint16_t)(c->di + OBJ_OFF_5C2));
                cmp16(c, c->ax, obj_val);
                if (c->ax == obj_val)
                    return true;
            }
        }
    }

    {
        uint8_t mode = rd8(m, c->ss, (uint16_t)(c->bp + ARG_MODE));
        cmp8(c, mode, 0u);
        if (mode != 0u)
            return true;
    }

    {
        uint8_t flag_49fa = rd8(m, c->ds, DS_49FA);
        cmp8(c, flag_49fa, 1u);
        if (flag_49fa != 1u)
            return true;
    }

    {
        uint8_t flag_84e9 = rd8(m, c->ds, DS_84E9);
        cmp8(c, flag_84e9, 0u);
        if (flag_84e9 != 0u) {
            uint8_t flag_49f6 = rd8(m, c->ds, DS_49F6);
            cmp8(c, flag_49f6, 0u);
            if (flag_49f6 == 0u)
                return true;
        }
    }

    /* Record the current object value in DS:84EA and mark DS:84E0. */
    c->di = load_obj_ptr(m, c);
    set_al(c, rd8(m, c->es, (uint16_t)(c->di + OBJ_OFF_5C2)));
    wr8(m, c->ds, DS_84EA, get_al(c));
    wr8(m, c->ds, PR_HAS_SCRIPT_PICTURE_REQUEST, 1u);

    c->di = load_obj_ptr(m, c);
    {
        uint16_t obj_val = rd16(m, c->es, (uint16_t)(c->di + OBJ_OFF_5C2));
        cmp16(c, obj_val, SPECIAL_5C2);
        if (obj_val == SPECIAL_5C2) {
            if (!call_0af8_0b0b_with_buf(m, c, FRAME_BUF_D, CS_DATA_054A, 0x0657u))
                return false;
            if (!call_03d0_002a_with_flag(m, c, ARG_PARAM_C, 0u, 0x0668u))
                return false;

            c->di = load_state_ptr(m, c);
            wr8(m, c->es, (uint16_t)(c->di + STATE_OFF_1), 1u);

            c->ax = 3u;
            push16(m, c, c->ax);
            c->ax = 3u;
            push16(m, c, c->ax);
            set_al(c, 1u);
            push16(m, c, c->ax);
            push16(m, c, rd16(m, c->ds, DS_6AC6));
            push16(m, c, rd16(m, c->ds, DS_6AC4));
            if (!call_03D0_0025(m, c, 0x0688u))
                return false;
        } else {
            c->di = load_obj_ptr(m, c);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + OBJ_OFF_5C2)));
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + ARG_PARAM_C)));
            push16(m, c, c->ax);
            if (!call_near_0511(m, c, 0x069Cu))
                return false;

            c->di = load_state_ptr(m, c);
            wr8(m, c->es, (uint16_t)(c->di + STATE_OFF_1), 1u);
            wr8(m, c->ds, DS_84E1, 0u);
        }
    }

    return true;
}

static void ovl_0025_054e(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, FRAME_SIZE);

    if (!ovl_0025_054e_body(m, c))
        return;

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, ARG_BYTES);
}

DOS16_HANDLER(pr_load_ecl_picture_with_state_gates, 0x054Eu, ovl_0025_054e)
