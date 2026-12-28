#include "dos16.h"
DOS16_CALL_FAR(00BA, 2E8B)

static void ovl_0038_101d(machine *m, cpu *c)
{
    uint16_t arg_ptr, arg_seg, local_off, local_seg, local_flag, out_off, out_seg;

    push16(m, c, c->bp);
    c->bp = c->sp;
    arg_ptr = (uint16_t)(c->bp + 6u);
    arg_seg = (uint16_t)(c->bp + 8u);
    local_off = (uint16_t)(c->bp - 8u);
    local_seg = (uint16_t)(c->bp - 6u);
    local_flag = (uint16_t)(c->bp - 9u);
    out_off = (uint16_t)(c->bp - 4u);
    out_seg = (uint16_t)(c->bp - 2u);
    c->sp = sub16(c, c->sp, 0x0Au);

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, local_off, c->ax);
    wr16(m, c->ss, local_seg, c->ax);

    /* Read far pointer at [arg_ptr]+0CCh; skip the call when it is 0:0. */
    c->di = les(m, c, c->ss, arg_ptr);
    c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCCu));
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 0xCEu)));
    if (c->ax != 0u) {
        /* Call 00BA:2E8B with [arg_ptr] and SS:&[local_off]. */
        push16(m, c, rd16(m, c->ss, arg_seg));
        push16(m, c, rd16(m, c->ss, arg_ptr));
        c->di = local_off;
        push16(m, c, c->ss);
        push16(m, c, c->di);
        if (!call_00BA_2E8B(m, c, 0x104Au))
            return;

        uint8_t found = get_al(c);
        bool use_fallback;
        wr8(m, c->ss, local_flag, found);
        found = rd8(m, c->ss, local_flag);
        cmp8(c, found, 0u);
        use_fallback = (found == 0u);
        if (!use_fallback) {
            c->ax = rd16(m, c->ss, local_off);
            c->ax = or16(c, c->ax, rd16(m, c->ss, local_seg));
            use_fallback = (c->ax == 0u);
        }
        /* Copy [arg_ptr]+0CCh when the call returned AL == 0 or left [local_off] as 0:0. */
        if (use_fallback) {
            c->di = les(m, c, c->ss, arg_ptr);
            c->ax = rd16(m, c->es, (uint16_t)(c->di + 0xCCu));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + 0xCEu));
            wr16(m, c->ss, local_off, c->ax);
            wr16(m, c->ss, local_seg, c->dx);
        }
    }

    c->ax = rd16(m, c->ss, local_off);
    c->dx = rd16(m, c->ss, local_seg);
    wr16(m, c->ss, out_off, c->ax);
    wr16(m, c->ss, out_seg, c->dx);
    c->ax = rd16(m, c->ss, out_off);
    c->dx = rd16(m, c->ss, out_seg);

    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 4u);
}

DOS16_HANDLER(pr_select_linked_target_with_original_link_fallback, 0x101Du, ovl_0038_101d)
