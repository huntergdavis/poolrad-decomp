#include "dos16.h" /* OVL_005E_2879: Step 4 stable address. */

/* Traverses the links from DS:5D96 and accumulates values from offsets 32h and 11Bh; the DS:6E2F update is conditional. Field meanings UNKNOWN. */
static void ovl_005e_2879(machine *m, cpu *c)
{
    uint16_t bp, total_addr, carried_addr, ptr_addr;

    push16(m, c, c->bp);
    c->bp = c->sp;
    bp = c->bp;
    c->sp = (uint16_t)(c->sp - 8u);
    total_addr = (uint16_t)(bp - 2u);
    carried_addr = (uint16_t)(bp - 4u);
    ptr_addr = (uint16_t)(bp - 8u);

    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, total_addr, c->ax);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->ss, carried_addr, c->ax);

    c->ax = rd16(m, c->ds, 0x5D96u);
    c->dx = rd16(m, c->ds, 0x5D98u);
    wr16(m, c->ss, ptr_addr, c->ax);
    wr16(m, c->ss, (uint16_t)(ptr_addr + 2u), c->dx);

    for (;;) {
        c->ax = rd16(m, c->ss, ptr_addr);
        c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(ptr_addr + 2u)));
        if (c->ax == 0u)
            break;

        c->di = les(m, c, c->ss, ptr_addr);
        uint8_t byte_10e = rd8(m, c->es, (uint16_t)(c->di + 0x10Eu));
        cmp8(c, byte_10e, 1u);
        if (byte_10e == 1u) {
            c->di = les(m, c, c->ss, ptr_addr);
            uint8_t byte_10d = rd8(m, c->es, (uint16_t)(c->di + 0x10Du));
            cmp8(c, byte_10d, 0u);
            if (byte_10d != 0u) {
                c->di = les(m, c, c->ss, ptr_addr);
                set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x11Bu)));
                set_ah(c, xor8(c, get_ah(c), get_ah(c)));
                c->ax = add16(c, c->ax, rd16(m, c->ss, carried_addr));
                wr16(m, c->ss, carried_addr, c->ax);
            }
            c->di = les(m, c, c->ss, ptr_addr);
            set_al(c, rd8(m, c->es, (uint16_t)(c->di + 0x32u)));
            set_ah(c, xor8(c, get_ah(c), get_ah(c)));
            c->ax = add16(c, c->ax, rd16(m, c->ss, total_addr));
            wr16(m, c->ss, total_addr, c->ax);
        }

        c->di = les(m, c, c->ss, ptr_addr);
        c->ax = rd16(m, c->es, (uint16_t)(c->di + 0x104u));
        c->dx = rd16(m, c->es, (uint16_t)(c->di + 0x106u));
        wr16(m, c->ss, ptr_addr, c->ax);
        wr16(m, c->ss, (uint16_t)(ptr_addr + 2u), c->dx);
    }

    uint16_t total = rd16(m, c->ss, total_addr);
    cmp16(c, total, 0u);
    if (total != 0u) {
        c->ax = 0x14u;
        mul16(c, rd16(m, c->ss, carried_addr));
        c->dx = xor16(c, c->dx, c->dx);
        div16(c, rd16(m, c->ss, total_addr));
        c->si = c->ax;
        c->ax = shl16(c, c->ax, 1u);
        c->ax = shl16(c, c->ax, 1u);
        c->ax = add16(c, c->ax, c->si);
        wr8(m, c->ds, 0x6E2Fu, get_al(c));
    }

    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_publish_scaled_party_byte_ratio, 0x2879u, ovl_005e_2879)
