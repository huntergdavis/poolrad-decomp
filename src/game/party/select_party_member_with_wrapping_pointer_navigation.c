/* RES_00BA_2C48, START.EXE segment BAh [2C48h,2E03h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_FAR(0AF8, 0DC0)
DOS16_CALL_NEAR(0767)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_FAR(03C5, 002A)

/* Distances below bp for this routine's own slots, and above bp for the caller's words. */
enum {
    BELOW_29 = 0x29, BELOW_2A = 0x2a, BELOW_2B = 0x2b, BELOW_2C = 0x2c,
    BELOW_2E = 0x2e, BELOW_30 = 0x30, BELOW_59 = 0x59,
    BELOW_159 = 0x159, BELOW_259 = 0x259,
    ABOVE_6 = 0x06, ABOVE_A = 0x0a, ABOVE_C = 0x0c
};

/* DS addresses read more than once. */
enum { DS_5D96 = 0x5d96, DS_5D98 = 0x5d98 };

static uint16_t below(cpu *c, unsigned n) { return (uint16_t)(c->bp - n); }
static uint16_t above(cpu *c, unsigned n) { return (uint16_t)(c->bp + n); }

/* MOV AL, value; PUSH AX. AX is pushed whole, so AH keeps what it held. */
static void push_al(machine *m, cpu *c, uint8_t value)
{
    set_al(c, value);
    push16(m, c, c->ax);
}

/* MOV AX, value; PUSH AX. */
static void push_ax(machine *m, cpu *c, uint16_t value)
{
    c->ax = value;
    push16(m, c, c->ax);
}

/* LEA DI, [bp - n]; PUSH SS; PUSH DI. */
static void push_frame(machine *m, cpu *c, unsigned n)
{
    c->di = below(c, n);
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

/* MOV DI, off; PUSH CS; PUSH DI. */
static void push_cs_off(machine *m, cpu *c, uint16_t off)
{
    c->di = off;
    push16(m, c, c->cs);
    push16(m, c, c->di);
}

/* LES DI, PTR [bp - 30h]: DI becomes the word stored there, ES the word above it. */
static void follow_stored(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, below(c, BELOW_30));
}

/* MOV WORD [bp - 30h], AX; MOV WORD [bp - 2Eh], DX. */
static void save_pair(machine *m, cpu *c)
{
    wr16(m, c->ss, below(c, BELOW_30), c->ax);
    wr16(m, c->ss, below(c, BELOW_2E), c->dx);
}

/* The words at 5D96h and 5D98h, read as a pair. */
static void read_stored_pair(machine *m, cpu *c)
{
    c->ax = rd16(m, c->ds, DS_5D96);
    c->dx = rd16(m, c->ds, DS_5D98);
}

/* 2d7eh: step through the stored pointer until the pair it gives matches the record at bp + 6h,
 * which ends the walk; otherwise the pair replaces the stored pointer and the walk continues. */
static void walk_chain(machine *m, cpu *c)
{
    for (;;) {
        follow_stored(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        c->di = les(m, c, c->ss, above(c, ABOVE_6));
        uint16_t high = rd16(m, c->es, (uint16_t)(c->di + 2));
        cmp16(c, c->dx, high);
        if (c->dx == high) {
            uint16_t low = rd16(m, c->es, c->di);
            cmp16(c, c->ax, low);
            if (c->ax == low)
                return;
        }
        follow_stored(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        save_pair(m, c);
    }
}

/* 2db0h: step through the stored pointer until the two words it gives OR to zero. */
static void walk_until_empty(machine *m, cpu *c)
{
    for (;;) {
        follow_stored(m, c);
        c->ax = or16(c, rd16(m, c->es, (uint16_t)(c->di + 0x104)),
                        rd16(m, c->es, (uint16_t)(c->di + 0x106)));
        if (c->ax == 0)
            return;
        follow_stored(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        save_pair(m, c);
    }
}

/* 2dd6h: when the byte at bp - 2ah is 45h or 0, AX is zeroed and the pair saved with it. */
static void clear_pair(machine *m, cpu *c)
{
    uint8_t byte_2a = rd8(m, c->ss, below(c, BELOW_2A));
    cmp8(c, byte_2a, 0x45);
    bool clear = byte_2a == 0x45;
    if (!clear) {
        cmp8(c, byte_2a, 0);
        clear = byte_2a == 0;
    }
    if (clear) {
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->ss, below(c, BELOW_30), c->ax);
        wr16(m, c->ss, below(c, BELOW_2E), c->ax);
    }
}

/* 2d26h: the byte at bp - 2ah selects the chain work; AL keeps the byte for both tests. */
static void chain_choice(machine *m, cpu *c)
{
    set_al(c, rd8(m, c->ss, below(c, BELOW_2A)));
    cmp8(c, get_al(c), 0x4f);
    if (get_al(c) == 0x4f) {
        follow_stored(m, c);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106));
        save_pair(m, c);
        c->ax = rd16(m, c->ss, below(c, BELOW_30));
        c->ax = or16(c, c->ax, rd16(m, c->ss, below(c, BELOW_2E)));
        if (c->ax == 0) {
            read_stored_pair(m, c);
            save_pair(m, c);
        }
        return;
    }
    cmp8(c, get_al(c), 0x47);
    if (get_al(c) != 0x47)
        return;
    read_stored_pair(m, c);
    save_pair(m, c);
    c->di = les(m, c, c->ss, above(c, ABOVE_6));
    c->ax = rd16(m, c->es, c->di);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
    uint16_t high = rd16(m, c->ds, DS_5D98);
    cmp16(c, c->dx, high);
    if (c->dx != high) {
        walk_chain(m, c);
        return;
    }
    uint16_t low = rd16(m, c->ds, DS_5D96);
    cmp16(c, c->ax, low);
    if (c->ax == low)
        walk_until_empty(m, c);
    else
        walk_chain(m, c);
}

/* 2c83h: the byte at bp - 2ah and 2c1fh go to call_0AF8_0DC0, which takes both words. */
static bool pass_head(machine *m, cpu *c)
{
    push_al(m, c, rd8(m, c->ss, below(c, BELOW_2A)));
    push_cs_off(m, c, 0x2c1f);
    return call_0AF8_0DC0(m, c, 0x2c91);
}

/* 2c96h: the two words of the record at bp + 6h go to call_near_0767 in reverse order. */
static bool lookup_record(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, above(c, ABOVE_6));
    push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2)));
    push16(m, c, rd16(m, c->es, c->di));
    return call_near_0767(m, c, 0x2ca4);
}

/* 2ca4h: the byte at 49f3h equal to 2h or 6h writes 1 into bp - 2ch, otherwise 0. */
static void set_mark(machine *m, cpu *c)
{
    uint8_t byte_49f3 = rd8(m, c->ds, PR_GAME_MODE);
    cmp8(c, byte_49f3, 2);
    bool mark = byte_49f3 == 2;
    if (!mark) {
        cmp8(c, byte_49f3, 6);
        mark = byte_49f3 == 6;
    }
    wr8(m, c->ss, below(c, BELOW_2C), mark ? 1 : 0);
}

/* 2cbch: call_0AF8_0B0B and call_0AF8_0B98 take the pointers pushed in turn; call_03C5_002A
 * takes the five bytes and the frame pointer pushed after them, plus the bp - 159h pointer. */
static bool string_pass(machine *m, cpu *c)
{
    push_frame(m, c, BELOW_159);
    push_frame(m, c, BELOW_29);
    if (!call_0AF8_0B0B(m, c, 0x2ccc))
        return false;
    push_cs_off(m, c, 0x2c3f);
    if (!call_0AF8_0B98(m, c, 0x2cd6))
        return false;
    push_frame(m, c, BELOW_259);
    push_cs_off(m, c, 0x2c41);
    if (!call_0AF8_0B0B(m, c, 0x2ce6))
        return false;
    push_frame(m, c, BELOW_59);
    if (!call_0AF8_0B98(m, c, 0x2cf0))
        return false;
    push_al(m, c, 0xd);
    push_al(m, c, 0xa);
    push_al(m, c, 0xf);
    push_al(m, c, 1);
    push_al(m, c, rd8(m, c->ss, below(c, BELOW_2C)));
    push_frame(m, c, BELOW_2B);
    return call_03C5_002A(m, c, 0x2d0a);
}

/* Everything in one trip round the loop after the head: 2c96h through the writes at 2df3h. */
static bool pass_body(machine *m, cpu *c)
{
    if (!lookup_record(m, c))
        return false;
    set_mark(m, c);
    if (!string_pass(m, c))
        return false;

    wr8(m, c->ss, below(c, BELOW_2A), get_al(c));
    c->di = les(m, c, c->ss, above(c, ABOVE_6));
    c->ax = rd16(m, c->es, c->di);
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 2));
    save_pair(m, c);

    uint8_t byte_2b = rd8(m, c->ss, below(c, BELOW_2B));
    cmp8(c, byte_2b, 0);
    if (byte_2b == 0)
        clear_pair(m, c);
    else
        chain_choice(m, c);

    c->ax = rd16(m, c->ss, below(c, BELOW_30));
    c->dx = rd16(m, c->ss, below(c, BELOW_2E));
    c->di = les(m, c, c->ss, above(c, ABOVE_6));
    wr16(m, c->es, c->di, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 2), c->dx);
    return true;
}

/* The loop that restarts at 2c83h. The FLAGS call_0AF8_0DC0 leaves decide whether a pass is
 * the last one, so they are read in the loop, not in pass_head. */
static bool run_loop(machine *m, cpu *c)
{
    for (;;) {
        if (!pass_head(m, c))
            return false;
        if (/* FLAGS: ZF returned by 0AF8:0DC0 (membership) */ !flag_z(c))
            break;
        if (!pass_body(m, c))
            return false;
    }
    return true;
}

static void res_00ba_2c48(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x25a);
    c->di = les(m, c, c->ss, above(c, ABOVE_C));
    push16(m, c, c->es);
    push16(m, c, c->di);
    push_frame(m, c, BELOW_29);
    push_ax(m, c, 0x28);
    if (!call_0AF8_0B25(m, c, 0x2c62))
        return;
    wr8(m, c->ss, below(c, BELOW_2A), 0x20);
    wr8(m, c->ss, below(c, BELOW_59), 0);

    /* call_0AF8_0B25 takes the far pointer 00BA:2C19h, the frame pointer at bp - 59h and 0x28. */
    uint8_t byte_a = rd8(m, c->ss, above(c, ABOVE_A));
    cmp8(c, byte_a, 0);
    if (byte_a != 0) {
        push_cs_off(m, c, 0x2c19);
        push_frame(m, c, BELOW_59);
        push_ax(m, c, 0x28);
        if (!call_0AF8_0B25(m, c, 0x2c83))
            return;
    }

    if (!run_loop(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0xa);
}

DOS16_HANDLER(pr_select_party_member_with_wrapping_pointer_navigation, 0x2C48u, res_00ba_2c48)
