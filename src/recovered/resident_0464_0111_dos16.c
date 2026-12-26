#include "dos16.h"
#define DOS16_SEG_012A 0x2345u
#define DOS16_SEG_0155 0x2345u
#define DOS16_SEG_016A 0x369Cu
#define DOS16_SEG_0189 0x2345u
#define DOS16_SEG_01A2 0x2345u
#define DOS16_SEG_01BB 0x2345u
#define DOS16_SEG_01D4 0x2345u
#define DOS16_SEG_01ED 0x2345u
#define DOS16_SEG_0206 0x2345u
#define DOS16_SEG_025F 0x2345u
#define DOS16_SEG_0298 0x2345u
#define DOS16_SEG_029D 0x49F3u
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(2595)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0802, 0716)
DOS16_CALL_FAR(0AF8, 1685)
DOS16_CALL_NEAR(248E)
DOS16_CALL_FAR(0AF8, 0A3F)
DOS16_CALL_NEAR(02A5)
DOS16_CALL_FAR(0AF8, 0254)
DOS16_CALL_FAR(0899, 0104)

static void res_0464_0111(machine *m, cpu *c)
{
    uint16_t bp;

    push16(m, c, c->bp);
    bp = c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x120u);

    /* Pass the input far pointer, stack buffer, and 0FFh to the first call. */
    c->di = les(m, c, c->ss, (uint16_t)(bp + 0x10u));
    push16(m, c, c->es);
    push16(m, c, c->di);
    c->di = (uint16_t)(bp - 0x100u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->ax = 0xFFu;
    push16(m, c, c->ax);
    if (!call_0AF8_0B25(m, c, 0x012Cu))
        return;

    /* If the stored far pointer is nonzero, pass the pointer argument to 0464:2595. */
    c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
    c->ax = rd16(m, c->es, c->di);
    c->ax = or16(c, c->ax, rd16(m, c->es, (uint16_t)(c->di + 2u)));
    if (c->ax != 0u) {
        c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_near_2595(m, c, 0x0141u))
            return;
    }

    c->di = (uint16_t)(bp - 0x100u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(bp - 0x11Fu);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x010Cu;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x0157u))
        return;

    set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0Eu)));
    push16(m, c, c->ax);
    c->di = (uint16_t)(bp - 0x113u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = (uint16_t)(bp - 0x119u);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    if (!call_0802_0716(m, c, 0x016Cu))
        return;

    if (cmp16(c, rd16(m, c->ss, (uint16_t)(bp - 0x113u)), 0u),
        (c->flags & 0x40u) == 0u) {
        /* Use the returned pointer/values in the following field and call sequence. */
        static const struct {
            uint16_t src_off;
            uint16_t dst_disp;
            uint16_t len;
            uint16_t ret_ip;
        } fields[] = {
            { 0u, 0x102u, 2u, 0x018Bu },
            { 2u, 0x104u, 2u, 0x01A4u },
            { 4u, 0x106u, 2u, 0x01BDu },
            { 6u, 0x108u, 2u, 0x01D6u },
            { 8u, 0x109u, 1u, 0x01EFu },
            { 9u, 0x111u, 8u, 0x0208u },
        };
        for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); i++) {
            c->di = les(m, c, c->ss, (uint16_t)(bp - 0x119u));
            if (fields[i].src_off != 0u)
                c->di = add16(c, c->di, fields[i].src_off);
            push16(m, c, c->es);
            push16(m, c, c->di);
            c->di = (uint16_t)(bp - fields[i].dst_disp);
            push16(m, c, c->ss);
            push16(m, c, c->di);
            c->ax = fields[i].len;
            push16(m, c, c->ax);
            if (!call_0AF8_1685(m, c, fields[i].ret_ip))
                return;
        }

        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x102u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x104u)));
        set_al(c, rd8(m, c->ss, (uint16_t)(bp - 0x109u)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0Cu)));
        push16(m, c, c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
        push16(m, c, c->es);
        push16(m, c, c->di);
        if (!call_near_248E(m, c, 0x0222u))
            return;

        c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
        c->di = les(m, c, c->es, c->di);
        wr16(m, c->ss, (uint16_t)(bp - 0x11Eu), c->di);
        wr16(m, c->ss, (uint16_t)(bp - 0x11Cu), c->es);

        c->ax = rd16(m, c->ss, (uint16_t)(bp - 0x106u));
        c->di = les(m, c, c->ss, (uint16_t)(bp - 0x11Eu));
        wr16(m, c->es, (uint16_t)(c->di + 4u), c->ax);

        c->ax = rd16(m, c->ss, (uint16_t)(bp - 0x108u));
        c->di = les(m, c, c->ss, (uint16_t)(bp - 0x11Eu));
        wr16(m, c->es, (uint16_t)(c->di + 6u), c->ax);

        c->di = (uint16_t)(bp - 0x111u);
        push16(m, c, c->ss);
        push16(m, c, c->di);
        c->di = les(m, c, c->ss, (uint16_t)(bp - 0x11Eu));
        c->di = add16(c, c->di, 9u);
        push16(m, c, c->es);
        push16(m, c, c->di);
        c->ax = 8u;
        push16(m, c, c->ax);
        if (!call_0AF8_0A3F(m, c, 0x0261u))
            return;

        wr16(m, c->ss, (uint16_t)(bp - 0x115u), 0x11u);
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x117u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x119u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x115u)));
        set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0Cu)));
        push16(m, c, c->ax);
        set_al(c, rd8(m, c->ss, (uint16_t)(bp + 0x0Au)));
        push16(m, c, c->ax);
        c->di = les(m, c, c->ss, (uint16_t)(bp + 6u));
        push16(m, c, rd16(m, c->es, (uint16_t)(c->di + 2u)));
        push16(m, c, rd16(m, c->es, c->di));
        if (!call_near_02A5(m, c, 0x0289u))
            return;

        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x117u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x119u)));
        push16(m, c, rd16(m, c->ss, (uint16_t)(bp - 0x113u)));
        if (!call_0AF8_0254(m, c, 0x029Au))
            return;

        if (!call_0899_0104(m, c, 0x029Fu))
            return;
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + 0x0Eu);
}

DOS16_HANDLER(pr_res_0464_0111, 0x0111u, res_0464_0111)
