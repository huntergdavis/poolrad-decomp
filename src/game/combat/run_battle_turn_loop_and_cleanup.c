/* OVL_002F_007A, GAME.OVR unit 2Fh [007Ah,0131h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"
#include "ds_names.h"

DOS16_CALL_FAR(003B, 0025)
DOS16_CALL_FAR(00BA, 23DB)
DOS16_CALL_FAR(0068, 0025)
DOS16_CALL_NEAR(0131)
DOS16_CALL_NEAR(01F6)
DOS16_CALL_NEAR(0880)
DOS16_CALL_NEAR(0000)

enum {
    DS_49D6 = 0x49D6u,
    DS_5D96 = 0x5D96u,
    DS_5D98 = 0x5D98u,
    DS_6814 = 0x6814u,
    DS_6815 = 0x6815u,
    DS_6B84 = 0x6B84u,
    DS_6B86 = 0x6B86u,
    ES_DI_0104 = 0x0104u,
    ES_DI_0106 = 0x0106u,
    ES_DI_0596 = 0x0596u,
    LOC_01 = 1u,
    LOC_05 = 5u
};

static bool is_local_ptr_nonzero(machine *m, cpu *c, uint16_t off)
{
    c->ax = rd16(m, c->ss, off);
    c->ax = or16(c, c->ax, rd16(m, c->ss, (uint16_t)(off + 2u)));
    return c->ax != 0u;
}

static void store_local_ptr(machine *m, cpu *c, uint16_t off)
{
    wr16(m, c->ss, off, c->ax);
    wr16(m, c->ss, (uint16_t)(off + 2u), c->dx);
}

static void push_local_ptr_val(machine *m, cpu *c, uint16_t off)
{
    /* Push segment word (off+2) then offset word (off). */
    push16(m, c, rd16(m, c->ss, (uint16_t)(off + 2u)));
    push16(m, c, rd16(m, c->ss, off));
}

static void push_local_addr(machine *m, cpu *c, uint16_t off)
{
    /* Load SS:off into SS:DI and push SS then DI. */
    c->di = off;
    push16(m, c, c->ss);
    push16(m, c, c->di);
}

static void ovl_002f_007a(machine *m, cpu *c)
{
    /* Writes DS:49F3h and DS:6B84h/6B86h, calls 003B:0025h, loops while byte [bp-1] is 0, then calls 0000h. */
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 6u);

    wr8(m, c->ds, PR_GAME_MODE, 5u);
    c->ax = 0x0066u;
    c->dx = dos16_seg(m, c, 0x0089u);
    wr16(m, c->ds, DS_6B84, c->ax);
    wr16(m, c->ds, DS_6B86, c->dx);
    if (!call_003B_0025(m, c, 0x0097u))
        return;

    /* Set byte [bp-1] to 1 if byte DS:6814h is 0 or byte DS:6815h is 0; otherwise 0. */
    wr8(m, c->ss, (uint16_t)(c->bp - LOC_01), 0u);
    uint8_t val_6814 = rd8(m, c->ds, DS_6814);
    cmp8(c, val_6814, 0u);
    if (val_6814 == 0u) {
        wr8(m, c->ss, (uint16_t)(c->bp - LOC_01), 1u);
    } else {
        uint8_t val_6815 = rd8(m, c->ds, DS_6815);
        cmp8(c, val_6815, 0u);
        if (val_6815 == 0u)
            wr8(m, c->ss, (uint16_t)(c->bp - LOC_01), 1u);
    }

    for (;;) {
        uint8_t val_loc1 = rd8(m, c->ss, (uint16_t)(c->bp - LOC_01));
        cmp8(c, val_loc1, 0u);
        if (val_loc1 != 0u)
            break;

        if (!call_00BA_23DB(m, c, 0x00B8u))
            return;
        c->ax = rd16(m, c->ds, DS_5D96);
        c->dx = rd16(m, c->ds, DS_5D98);
        store_local_ptr(m, c, (uint16_t)(c->bp - LOC_05));

        /* Pass far pointer [bp-5] to 0068:0025h and advance it from ES:[DI+0104h/0106h] until 0:0. */
        while (is_local_ptr_nonzero(m, c, (uint16_t)(c->bp - LOC_05))) {
            push_local_ptr_val(m, c, (uint16_t)(c->bp - LOC_05));
            if (!call_0068_0025(m, c, 0x00D8u))
                return;
            c->di = les(m, c, c->ss, (uint16_t)(c->bp - LOC_05));
            c->ax = rd16(m, c->es, (uint16_t)(c->di + ES_DI_0104));
            c->dx = rd16(m, c->es, (uint16_t)(c->di + ES_DI_0106));
            store_local_ptr(m, c, (uint16_t)(c->bp - LOC_05));
        }

        /* Clear word ES:[DI+0596h] via [DS:49D6h], then pass &[bp-5] to 0131h. */
        c->di = les(m, c, c->ds, DS_49D6);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + ES_DI_0596), c->ax);

        push_local_addr(m, c, (uint16_t)(c->bp - LOC_05));
        if (!call_near_0131(m, c, 0x0101u))
            return;

        /* Pass [bp-5] to 01F6h and &[bp-5] to 0131h while [bp-5] is nonzero. */
        while (is_local_ptr_nonzero(m, c, (uint16_t)(c->bp - LOC_05))) {
            push_local_ptr_val(m, c, (uint16_t)(c->bp - LOC_05));
            if (!call_near_01F6(m, c, 0x0113u))
                return;
            push_local_addr(m, c, (uint16_t)(c->bp - LOC_05));
            if (!call_near_0131(m, c, 0x011Cu))
                return;
        }

        /* Pass &[bp-1] to 0880h. */
        push_local_addr(m, c, (uint16_t)(c->bp - LOC_01));
        if (!call_near_0880(m, c, 0x0127u))
            return;
    }

    if (!call_near_0000(m, c, 0x012Du))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_run_battle_turn_loop_and_cleanup, 0x007Au, ovl_002f_007a)
