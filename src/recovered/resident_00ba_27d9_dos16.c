/* RES_00BA_27D9, START.EXE segment BAh [27D9h,28F2h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03F1, 02E8)
DOS16_CALL_NEAR(272A)
DOS16_CALL_FAR(03D0, 003E)
DOS16_CALL_FAR(03D0, 0039)
DOS16_CALL_FAR(03D0, 002A)
DOS16_CALL_NEAR(0767)
DOS16_CALL_NEAR(290B)
DOS16_CALL_FAR(03CA, 0025)

/* DS addresses and frame slots named more than once. */
enum {
    OFF_27D5 = 0x27d5,
    OFF_5D92 = 0x5d92,
    OFF_5D94 = 0x5d94,
    OFF_6ABE = 0x6abe,
    OWN_FRAME = 4      /* lea di, [bp - 4] */
};

/* MOV AL, value; PUSH AX. AX is pushed whole, so AH keeps what it held. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* lea di, [bp - n]; push ss; push di: a near pointer into this routine's frame. */
static void push_ss_off(machine *m, cpu *c, uint16_t n)
{
    c->di = (uint16_t)(c->bp - n);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* mov di, off; push cs; push di: a far pointer inside this routine's own segment. */
static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* mov di, off; push ds; push di. */
static void push_ds_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
}

/* push word ptr [OFF_5D94]; push word ptr [OFF_5D92]; push cs; call 767h. */
static bool call_0767_stored(machine *m, cpu *c, uint16_t ret_ip)
{
    push16(m, c, rd16(m, c->ds, OFF_5D94));
    push16(m, c, rd16(m, c->ds, OFF_5D92));
    return call_near_0767(m, c, ret_ip);
}

/* call_0AF8_0B0B takes the far pointer 00BA:27D4h; call_03F1_02E8 then takes the near
 * pointer at bp - 1 and the six bytes pushed before it. */
static bool case_zero(machine *m, cpu *c)
{
    push_al(m, c, 1);
    push_al(m, c, 1);
    push_al(m, c, 0x26);
    push_al(m, c, 0x16);
    push_al(m, c, 0);
    push_al(m, c, 0x0f);
    push_ss_off(m, c, 1);
    push_cs_off(m, c, 0x27d4);
    if (!call_0AF8_0B0B(m, c, 0x2807))
        return false;
    return call_03F1_02E8(m, c, 0x280C);
}

/* call_near_272A takes one byte, call_03D0_003E the two bytes read from 49FDh and 49FEh,
 * and call_03D0_0039 the three bytes 3, 3 and 1. */
static bool case_one(machine *m, cpu *c)
{
    push_al(m, c, 1);
    if (!call_near_272A(m, c, 0x281a))
        return false;
    set_al(c, rd8(m, c->ds, 0x49fd));
    push16(m, c, c->ax);
    set_al(c, rd8(m, c->ds, 0x49fe));
    push16(m, c, c->ax);
    if (!call_03D0_003E(m, c, 0x2827))
        return false;
    push_al(m, c, 3);
    push_al(m, c, 3);
    push_al(m, c, 1);
    return call_03D0_0039(m, c, 0x2835);
}

/* Used by the paths for 2 and 6. call_0AF8_0B0B takes the far pointer 00BA:27D5h, leaving the
 * near pointer at bp - 4 for call_03D0_002A, which also takes the two bytes before OFF_6ABEh.
 * call_near_0767 then takes the two words read from OFF_5D94h and OFF_5D92h. */
static bool frame_case(machine *m, cpu *c, uint8_t first_byte,
                       uint16_t ret_272a, uint16_t ret_b0b,
                       uint16_t ret_002a, uint16_t ret_0767)
{
    push_al(m, c, 1);
    if (!call_near_272A(m, c, ret_272a))
        return false;
    push_ss_off(m, c, OWN_FRAME);
    push_cs_off(m, c, OFF_27D5);
    if (!call_0AF8_0B0B(m, c, ret_b0b))
        return false;
    push_al(m, c, first_byte);
    push_al(m, c, 0);
    push_ds_off(m, c, OFF_6ABE);
    if (!call_03D0_002A(m, c, ret_002a))
        return false;
    return call_0767_stored(m, c, ret_0767);
}

static bool case_two(machine *m, cpu *c)
{
    if (!frame_case(m, c, 0x1d, 0x2843, 0x2852, 0x2862, 0x286e))
        return false;
    return call_near_290B(m, c, 0x2872);
}

static bool case_six(machine *m, cpu *c)
{
    return frame_case(m, c, 1, 0x28c3, 0x28d2, 0x28e2, 0x28ee);
}

/* Used by the paths for 4 and 3: one byte for call_near_272A, then call_03CA_0025 takes no
 * arguments and call_near_0767 takes the two stored words. */
static bool stored_case(machine *m, cpu *c, uint8_t first_byte,
                        uint16_t ret_272a, uint16_t ret_0025, uint16_t ret_0767)
{
    push_al(m, c, first_byte);
    if (!call_near_272A(m, c, ret_272a))
        return false;
    if (!call_03CA_0025(m, c, ret_0025))
        return false;
    return call_0767_stored(m, c, ret_0767);
}

static bool case_four(machine *m, cpu *c)
{
    if (!stored_case(m, c, 1, 0x287f, 0x2884, 0x2890))
        return false;
    return call_near_290B(m, c, 0x2894);
}

static bool case_three(machine *m, cpu *c)
{
    if (!stored_case(m, c, 0, 0x28a1, 0x28a6, 0x28b2))
        return false;
    return call_near_290B(m, c, 0x28b6);
}

/* One cmp al, N after another selects a path; the FLAGS of the cmp that matches reach that
 * path's first call. A path ends at the join after its last call. */
static bool dispatch(machine *m, cpu *c)
{
    cmp8(c, get_al(c), 0);
    if (get_al(c) == 0)
        return case_zero(m, c);
    cmp8(c, get_al(c), 1);
    if (get_al(c) == 1)
        return case_one(m, c);
    cmp8(c, get_al(c), 2);
    if (get_al(c) == 2)
        return case_two(m, c);
    cmp8(c, get_al(c), 4);
    if (get_al(c) == 4)
        return case_four(m, c);
    cmp8(c, get_al(c), 3);
    if (get_al(c) == 3)
        return case_three(m, c);
    cmp8(c, get_al(c), 6);
    if (get_al(c) == 6)
        return case_six(m, c);
    return true;
}

static void res_00ba_27d9(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 4);
    set_al(c, rd8(m, c->ds, 0x49f3));
    if (!dispatch(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_res_00ba_27d9, 0x27D9u, res_00ba_27d9)
