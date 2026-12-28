/* OVL_009E_0026, GAME.OVR unit 9Eh [0026h,0140h).
 * Written by Qwen3.8-Flash-Next Coder from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(0AF8, 0254)

/* Locals all sit below BP, so the frame offsets stay signed ints. */
static uint16_t slot(machine *m, cpu *c, int off)
{
    return rd16(m, c->ss, (uint16_t)(c->bp + off));
}

static void put_slot(machine *m, cpu *c, int off, uint16_t value)
{
    wr16(m, c->ss, (uint16_t)(c->bp + off), value);
}

/* MOV AX,[first]; OR AX,[second]: the pair of slots is empty when the result is 0. */
static bool pair_is_zero(machine *m, cpu *c, int first, int second)
{
    c->ax = slot(m, c, first);
    c->ax = or16(c, c->ax, slot(m, c, second));
    return c->ax == 0;
}

/* AX and DX = the words at 7Fh and 81h of the record stored at bp+0Ch. */
static void record_head(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x7F));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x81));
}

/* AX and DX = the words at +5 and +7 of the record that one slot points at. */
static void read_links(machine *m, cpu *c, int off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + off));
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 5));
    c->dx = rd16(m, c->es, (uint16_t)(c->di + 7));
}

static void write_links(machine *m, cpu *c, int off)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp + off));
    wr16(m, c->es, (uint16_t)(c->di + 5), c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 7), c->dx);
}

/* 0038h-0076h. When bp-8/bp-6 are both 0 the pair is first taken from the record
   at bp+0Ch, then followed while the byte at each target differs from the byte
   argument at bp+0Ah. Returns false when the pair is still both 0 at 0078h. */
static bool follow_chain(machine *m, cpu *c)
{
    if (pair_is_zero(m, c, -8, -6)) {
        record_head(m, c);
        put_slot(m, c, -8, c->ax);
        put_slot(m, c, -6, c->dx);

        while (true) {
            if (pair_is_zero(m, c, -8, -6))
                break;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
            uint8_t found = rd8(m, c->es, c->di);
            uint8_t wanted = rd8(m, c->ss, (uint16_t)(c->bp + 0x0A));
            cmp8(c, found, wanted);
            if (found == wanted)
                break;
            read_links(m, c, -8);
            put_slot(m, c, -8, c->ax);
            put_slot(m, c, -6, c->dx);
        }
    }

    return !pair_is_zero(m, c, -8, -6);         /* 0078h: 0 jumps to the epilogue */
}

/* 0083h-00A1h: the helper at 0:0000h runs only when the byte at the target
   plus 4 is not 0. */
static bool run_helper(machine *m, cpu *c)
{
    c->di = les(m, c, c->ss, (uint16_t)(c->bp - 8));
    uint8_t marker = rd8(m, c->es, (uint16_t)(c->di + 4));
    cmp8(c, marker, 0);
    if (marker != 0) {
        set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + 0x0A)));
        push16(m, c, c->ax);                       /* AX is pushed whole */
        push16(m, c, slot(m, c, 0x0E));
        push16(m, c, slot(m, c, 0x0C));
        push16(m, c, slot(m, c, -6));
        push16(m, c, slot(m, c, -8));
        set_al(c, 1);
        push16(m, c, c->ax);
        if (!call_near_0000(m, c, 0x00A4))
            return false;
    }
    return true;
}

/* 00A4h on. The two words at bp-8/bp-6 are moved into the record at bp+0Ch
   when they are its own head, otherwise bp-4/bp-2 walk that record's chain. */
static bool relink(machine *m, cpu *c)
{
    record_head(m, c);
    uint16_t head_dx = c->dx, head_ax = c->ax;
    cmp16(c, head_dx, slot(m, c, -6));
    bool same = (head_dx == slot(m, c, -6));
    if (same) {
        cmp16(c, head_ax, slot(m, c, -8));
        same = (head_ax == slot(m, c, -8));
    }

    if (same) {
        read_links(m, c, -8);
        c->di = les(m, c, c->ss, (uint16_t)(c->bp + 0x0C));
        wr16(m, c->es, (uint16_t)(c->di + 0x7F), c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x81), c->dx);
    } else {
        put_slot(m, c, -4, head_ax);
        put_slot(m, c, -2, head_dx);
        while (true) {
            if (pair_is_zero(m, c, -4, -2))
                break;
            read_links(m, c, -4);
            cmp16(c, c->dx, slot(m, c, -6));
            if (c->dx == slot(m, c, -6)) {      /* JNE would continue at 0102h */
                cmp16(c, c->ax, slot(m, c, -8));
                if (c->ax == slot(m, c, -8))
                    break;                      /* JE leaves for 0115h */
            }
            read_links(m, c, -4);
            put_slot(m, c, -4, c->ax);
            put_slot(m, c, -2, c->dx);
        }
        read_links(m, c, -8);
        write_links(m, c, -4);
    }

    push16(m, c, slot(m, c, -6));
    push16(m, c, slot(m, c, -8));
    c->ax = 9;
    push16(m, c, c->ax);
    return call_0AF8_0254(m, c, 0x013A);
}

static void ovl_009e_0026(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 8);

    c->ax = slot(m, c, 6);
    c->dx = slot(m, c, 8);
    put_slot(m, c, -8, c->ax);
    put_slot(m, c, -6, c->dx);

    if (follow_chain(m, c)) {
        if (!run_helper(m, c))
            return;                                /* a callee did not come back */
        if (!relink(m, c))
            return;
    }

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 10);
}

DOS16_HANDLER(pr_effect_list_remove, 0x0026u, ovl_009e_0026)
