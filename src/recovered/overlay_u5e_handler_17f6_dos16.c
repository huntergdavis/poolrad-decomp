#include "dos16.h"
DOS16_CALL_NEAR(263D)

static void ovl_005e_17f6(machine *m, cpu *c) {
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 2u);
    uint16_t bp = c->bp;

    uint16_t arg1_off = rd16(m, c->ss, (uint16_t)(bp + 6));
    uint16_t arg1_seg = rd16(m, c->ss, (uint16_t)(bp + 8));
    uint16_t arg2_off = rd16(m, c->ss, (uint16_t)(bp + 10));
    uint16_t arg2_seg = rd16(m, c->ss, (uint16_t)(bp + 12));

    /* Increment byte at arg1->field_108->field_0f */
    uint16_t p_off = les(m, c, arg1_seg, (uint16_t)(arg1_off + 0x108));
    uint16_t p_seg = c->es;
    c->di = p_off;
    uint8_t cnt = rd8(m, p_seg, (uint16_t)(p_off + 0x0f));
    wr8(m, p_seg, (uint16_t)(p_off + 0x0f), inc8(c, cnt));

    /* Call near 263Dh and use the returned AL (meaning UNKNOWN here) */
    push16(m, c, arg1_seg);
    push16(m, c, arg1_off);
    push16(m, c, arg2_seg);
    push16(m, c, arg2_off);
    if (!call_near_263D(m, c, 0x1818)) {
        return;
    }
    uint8_t dir = get_al(c);
    wr8(m, c->ss, (uint16_t)(bp - 2), dir);

    /* Re-read arg1->field_108 and compute signed (dir - field_09 + 8) % 8 */
    p_off = les(m, c, arg1_seg, (uint16_t)(arg1_off + 0x108));
    p_seg = c->es;
    c->di = p_off;
    int16_t base = (int16_t)(uint8_t)rd8(m, p_seg, (uint16_t)(p_off + 9));
    int16_t diff = (int16_t)(((int16_t)dir - base + 8) % 8);
    uint8_t diff_b = (uint8_t)(diff & 0xff);
    wr8(m, c->ss, (uint16_t)(bp - 1), diff_b);

    /* For an unsigned low byte above 4, compute 8 minus that byte modulo 256; a signed remainder of -1 gives FFh then 9 */
    if (diff_b > 4) {
        diff_b = (uint8_t)(8 - diff_b);
        wr8(m, c->ss, (uint16_t)(bp - 1), diff_b);
    }

    /* Add folded diff to field_12 modulo 8 (signed remainder) */
    p_off = les(m, c, arg1_seg, (uint16_t)(arg1_off + 0x108));
    p_seg = c->es;
    c->di = p_off;
    int16_t old_val = (int16_t)(uint8_t)rd8(m, p_seg, (uint16_t)(p_off + 0x12));
    int16_t sum = (int16_t)add16(c, (uint16_t)old_val, (uint16_t)diff_b);
    uint8_t new_val = (uint8_t)((sum % 8) & 0xff);
    wr8(m, p_seg, (uint16_t)(p_off + 0x12), new_val);

    c->es = p_seg;
    c->di = p_off;
    c->cx = 8;
    c->ax = (uint16_t)(int16_t)(sum % 8);
    c->dx = (uint16_t)(int16_t)(sum / 8);

    c->sp = c->bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 8u);
}

DOS16_HANDLER(pr_ovl_005e_17f6, 0x17F6u, ovl_005e_17f6)
