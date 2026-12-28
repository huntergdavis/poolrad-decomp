/* OVL_0068_0989, GAME.OVR unit 68h [0989h,0D4Ch).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "internal.h"
#ifdef POOLRAD_TYPED_MAPS
#include "route.h"
#endif

DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_FAR(03D5, 0039)
DOS16_CALL_FAR(0709, 0D68)
DOS16_CALL_FAR(0075, 002A)
DOS16_CALL_FAR(0085, 0039)
DOS16_CALL_FAR(008C, 0025)
DOS16_CALL_NEAR(068D)
DOS16_CALL_FAR(03D5, 002A)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(0085, 0052)
DOS16_CALL_FAR(00BA, 0767)
DOS16_CALL_FAR(00BA, 290B)
DOS16_CALL_FAR(03E9, 0034)
DOS16_CALL_FAR(00BA, 2B5E)
DOS16_CALL_FAR(03F1, 0137)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_DONE = 0x02,
    LOC_KEY = 0x03,
    LOC_EXTENDED = 0x04,
    LOC_FLAG_2E = 0x2E,
    LOC_STR_33 = 0x33,
    LOC_STR_37 = 0x37,
    LOC_STR_3B = 0x3B
};

static bool read_prompt_key(machine *m, cpu *c, uint16_t ds_off, uint16_t r_2a)
{
    c->di = ds_off;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 0);
    push_local_address_below(m, c, LOC_EXTENDED);
    if (!call_03C5_002A(m, c, r_2a))
        return false;
    return true;
}

static bool push_prompt_and_read_key(machine *m, cpu *c, uint16_t ds_off,
                                     uint16_t r_b0b, uint16_t r_2a)
{
    push_local_address_below(m, c, LOC_STR_33);
    push_cs_pointer(m, c, 0x097A);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    if (!read_prompt_key(m, c, ds_off, r_2a))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_KEY), get_al(c));
    return true;
}

static void toggle_594_bit1(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, rd16(m, c->es, (uint16_t)(c->di + 0x0594)), 1);
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x0594), c->ax);
}

static bool handle_l_key(machine *m, cpu *c, uint16_t r_25)
{
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = or16(c, rd16(m, c->es, (uint16_t)(c->di + 0x0594)), 2);
    c->di = les(m, c, c->ds, 0x49D6);
    wr16(m, c->es, (uint16_t)(c->di + 0x0594), c->ax);
    push_byte_arg(m, c, 1);
    push_byte_arg(m, c, 2);
    if (!call_008C_0025(m, c, r_25))
        return false;
    c->ax = rd16(m, c->ds, 0x49E5);
    wr16(m, c->ds, 0x49ED, c->ax);
    wr8(m, c->ss, frame_below(c, LOC_DONE), 1);
    return true;
}

static bool rotate_dir(machine *m, cpu *c, uint16_t delta, bool call_8ae,
                       uint16_t r_8ae, uint16_t r_2a, uint16_t r_39)
{
    set_al(c, rd8(m, c->ds, PR_PARTY_FACING));
    set_ah(c, 0);
    if (delta == 2) {
        c->ax = inc16(c, c->ax);
        c->ax = inc16(c, c->ax);
    } else {
        c->ax = add16(c, c->ax, delta);
    }
    cwd(c);
    c->cx = 8;
    idiv16(c, c->cx);
    uint16_t tmp = c->dx;
    c->dx = c->ax;
    c->ax = tmp;
    wr8(m, c->ds, PR_PARTY_FACING, get_al(c));

    if (call_8ae) {
        push16(m, c, rd16(m, c->ds, 0x2628));
        if (!call_08AE_00DC(m, c, r_8ae))
            return false;
    }

    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    if (!call_map_wall_nibble(m, c, r_2a))
        return false;
    wr8(m, c->ds, PR_FACING_MAP_NIBBLE, get_al(c));

    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    return call_03D5_0039(m, c, r_39);
}

static bool handle_mode1_normal_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
    set_al(c, key);

    cmp8(c, key, 'A');
    if (key == 'A') {
        c->di = les(m, c, c->ds, 0x49D2);
        uint16_t w1f6 = rd16(m, c->es, (uint16_t)(c->di + 0x01F6));
        cmp16(c, w1f6, 0);
        if (w1f6 == 0) {
            uint8_t cur = rd8(m, c->ds, 0x6AAC);
            cmp8(c, cur, 0);
            set_al(c, 0);
            if (cur == 0)
                c->ax = inc16(c, c->ax);
            wr8(m, c->ds, 0x6AAC, get_al(c));
            push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
            push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
            push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
            return call_03D5_0039(m, c, 0x0A12);
        }
        push_local_address_below(m, c, LOC_STR_3B);
        push_cs_pointer(m, c, 0x097B);
        if (!call_0AF8_0B0B(m, c, 0x0A23))
            return false;
        push_byte_arg(m, c, 0x0E);
        return call_0709_0D68(m, c, 0x0A2B);
    }

    cmp8(c, key, 'C');
    if (key == 'C') {
        c->di = les(m, c, c->ds, 0x5D92);
        uint8_t flag = rd8(m, c->es, (uint16_t)(c->di + 0x010C));
        cmp8(c, flag, 0);
        if (flag == 0)
            return call_0075_002A(m, c, 0x0A42);
        return true;
    }

    cmp8(c, key, 'V');
    if (key == 'V') {
        push_local_address_below(m, c, LOC_FLAG_2E);
        return call_0085_0039(m, c, 0x0A52);
    }

    cmp8(c, key, 'E');
    if (key == 'E') {
        wr8(m, c->ss, frame_below(c, LOC_DONE), 1);
        return true;
    }

    cmp8(c, key, 'S');
    if (key == 'S') {
        toggle_594_bit1(m, c);
        return true;
    }

    cmp8(c, key, 'L');
    if (key == 'L')
        return handle_l_key(m, c, 0x0A9D);
    return true;
}

static bool handle_mode1_extended_key(machine *m, cpu *c)
{
    uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
    set_al(c, key);

    cmp8(c, key, 'H');
    if (key == 'H') {
        if (!call_near_068D(m, c, 0x0AB5))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_DONE), 1);
        return true;
    }
    cmp8(c, key, 'P');
    if (key == 'P')
        return rotate_dir(m, c, 4, false, 0, 0x0AE3, 0x0AF7);
    cmp8(c, key, 'K');
    if (key == 'K')
        return rotate_dir(m, c, 6, true, 0x0B19, 0x0B2A, 0x0B3E);
    cmp8(c, key, 'M');
    if (key == 'M')
        return rotate_dir(m, c, 2, true, 0x0B5E, 0x0B6F, 0x0B83);

    push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_KEY)));
    if (!call_0085_0052(m, c, 0x0B8E))
        return false;
    push16(m, c, rd16(m, c->ds, 0x5D94));
    push16(m, c, rd16(m, c->ds, 0x5D92));
    return call_00BA_0767(m, c, 0x0B9B);
}

static bool run_mode1_loop(machine *m, cpu *c)
{
    wr8(m, c->ss, frame_below(c, LOC_DONE), 0);
    for (;;) {
        if (!push_prompt_and_read_key(m, c, 0x04B6, 0x09B7, 0x09D5))
            return false;

        uint8_t ext = rd8(m, c->ss, frame_below(c, LOC_EXTENDED));
        cmp8(c, ext, 0);
        if (ext == 0) {
            if (!handle_mode1_normal_key(m, c))
                return false;
        } else {
            if (!handle_mode1_extended_key(m, c))
                return false;
        }

        if (!call_00BA_290B(m, c, 0x0BA0))
            return false;
        uint8_t done = rd8(m, c->ss, frame_below(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    return true;
}

static bool draw_mode2_banner(machine *m, cpu *c, uint8_t a1, uint8_t a2,
                              uint16_t r_b0b, uint16_t r_34)
{
    push_local_address_below(m, c, LOC_STR_37);
    push_cs_pointer(m, c, 0x0984);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_byte_arg(m, c, a1);
    push_byte_arg(m, c, a2);
    return call_03E9_0034(m, c, r_34);
}

static bool run_mode2_loop(machine *m, cpu *c)
{
    uint8_t prev = rd8(m, c->ds, 0x49F9);
    cmp8(c, prev, 2);
    if (prev < 2) {
        if (!draw_mode2_banner(m, c, 0, 9, 0x0BD0, 0x0BDB))
            return false;
        if (!draw_mode2_banner(m, c, 1, 0x0A, 0x0BEA, 0x0BF5))
            return false;
        if (!draw_mode2_banner(m, c, 2, 0x0B, 0x0C04, 0x0C0F))
            return false;
        if (!call_00BA_2B5E(m, c, 0x0C14))
            return false;
    }

    wr8(m, c->ss, frame_below(c, LOC_DONE), 0);
    for (;;) {
        if (!push_prompt_and_read_key(m, c, 0x04DF, 0x0C27, 0x0C45))
            return false;

        uint8_t ext = rd8(m, c->ss, frame_below(c, LOC_EXTENDED));
        cmp8(c, ext, 0);
        if (ext == 0) {
            uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
            set_al(c, key);
            cmp8(c, key, 'C');
            if (key == 'C') {
                if (!call_0075_002A(m, c, 0x0C5A))
                    return false;
            } else if (cmp8(c, key, 'V'), key == 'V') {
                push_local_address_below(m, c, LOC_FLAG_2E);
                if (!call_0085_0039(m, c, 0x0C6A))
                    return false;
            } else if (cmp8(c, key, 'E'), key == 'E') {
                wr8(m, c->ss, frame_below(c, LOC_DONE), 1);
            } else if (cmp8(c, key, 'S'), key == 'S') {
                toggle_594_bit1(m, c);
            } else if (cmp8(c, key, 'L'), key == 'L') {
                if (!handle_l_key(m, c, 0x0CB5))
                    return false;
            }
        } else {
            wr8(m, c->ss, frame_below(c, LOC_DONE), 1);
            uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
            set_al(c, key);
            cmp8(c, key, 'H');
            if (key == 'H') {
                wr8(m, c->ds, PR_PARTY_FACING, 0);
            } else if (cmp8(c, key, 'M'), key == 'M') {
                wr8(m, c->ds, PR_PARTY_FACING, 2);
            } else if (cmp8(c, key, 'P'), key == 'P') {
                wr8(m, c->ds, PR_PARTY_FACING, 4);
            } else if (cmp8(c, key, 'K'), key == 'K') {
                wr8(m, c->ds, PR_PARTY_FACING, 6);
            } else {
                push_byte_arg(m, c, rd8(m, c->ss, frame_below(c, LOC_KEY)));
                if (!call_0085_0052(m, c, 0x0CFD))
                    return false;
                push16(m, c, rd16(m, c->ds, 0x5D94));
                push16(m, c, rd16(m, c->ds, 0x5D92));
                if (!call_00BA_0767(m, c, 0x0D0A))
                    return false;
                wr8(m, c->ss, frame_below(c, LOC_DONE), 0);
            }
        }

        if (!call_00BA_290B(m, c, 0x0D13))
            return false;
        uint8_t done = rd8(m, c->ss, frame_below(c, LOC_DONE));
        cmp8(c, done, 0);
        if (done != 0)
            break;
    }
    return true;
}

#ifdef POOLRAD_TYPED_MAPS
static uint8_t key_read(void *ctx, MapKeyField field)
{
    MapBoundary *b = ctx;
    switch (field) {
    case KEY_MODE: return b->route->ds[0x49fa];
    case KEY_SAVED: return b->key;
    case KEY_EXTENDED: return b->ext;
    case KEY_DONE: return b->done;
    case KEY_MESSAGE_CLEAR: return b->route->ds[PR_IS_MESSAGE_AREA_CLEARED];
    default: b->route->status = PR_MAP_UNBOUND; return 0;
    }
}
static void key_write(void *ctx, MapKeyField field, uint8_t value)
{
    MapBoundary *b = ctx;
    switch (field) {
    case KEY_SAVED: b->key = value; break;
    case KEY_DONE: b->done = value; break;
    case KEY_PREVIOUS_MODE: b->route->ds[0x49f9] = value; break;
    case KEY_MESSAGE_CLEAR: b->route->ds[PR_IS_MESSAGE_AREA_CLEARED] = value; break;
    default: b->route->status = PR_MAP_UNBOUND;
    }
}
static void reset_counter(void *ctx)
{
    uint8_t *p = ((MapBoundary *)ctx)->route->w1 + 0x592;
    p[0] = p[1] = 0;
}
/* The nested input reader can observe parent values, not an anonymous
 * copy of a guest frame. Keep the arguments live through completion. */
static bool key_service(void *ctx, MapKeySet set, MapKeyCall op, uint8_t arg, uint8_t *out)
{
    MapBoundary *b = ctx;
    const pr_map_binding *h = &b->route->binding;
    const pr_map_services *s = h->services;
    (void)arg;
    if (set != MAP_GRID || b->route->status != PR_MAP_RETURNED) return false;
    switch (op) {
    case KEY_PROMPT:
        return map_completed(b, s->load(h->context, b->prompt, map_literal(b, 0x097a)));
    case KEY_INPUT: {
        uint8_t *frame = b->machine->ram + 16u * b->edge->ss + b->edge->bp;
        pr_map_input_locals parent = {frame - LOC_KEY, frame - LOC_DONE};
        *parent.key = b->key;
        *parent.decision = b->done;
        if (!map_completed(b, s->input(h->context, b->prompt, b->route->ds + 0x04b6,
                           13, 10, 15, 1, 0, frame - LOC_EXTENDED, parent, out))) return false;
        b->key = *parent.key;
        b->done = *parent.decision;
        b->ext = frame[-LOC_EXTENDED];
        return b->ext && *out == 'H';
    }
    case KEY_DISPLAY: return map_completed(b, s->display(h->context));
    case KEY_CLEAR_MESSAGE: return map_completed(b, s->clear(h->context, 1, 17, 38, 22));
    default: return false;
    }
}

static bool bound_keys(machine *m, cpu *c)
{
    MapBoundary b = {.machine=m, .edge=c, .route=m->context};
    uint8_t *frame = m->ram + 16u * c->ss + c->bp;
    b.key = frame[-LOC_KEY];
    b.done = frame[-LOC_DONE];
    MapKeyOps ops = {.ctx=&b, .read=key_read, .write=key_write,
        .clear_counter=reset_counter, .call=key_service};
    uint8_t key;
    if (!map_dispatch_exploration_keys(&ops, &key)) return false;
    /* These two parent cells were exposed to the nested reader. */
    frame[-LOC_KEY] = b.key;
    frame[-LOC_DONE] = b.done;
    set_al(c, key);
    return true;
}
#endif

static bool body(machine *m, cpu *c)
{
#ifdef POOLRAD_TYPED_MAPS
    if (m->call == map_area_call) {
        if (bound_keys(m, c)) return true;
        if (m->status == PR_DOS16_OK) m->status = PR_DOS16_CALL_ABORT;
        return false;
    }
#endif
    c->di = les(m, c, c->ds, 0x49D6);
    c->ax = xor16(c, c->ax, c->ax);
    wr16(m, c->es, (uint16_t)(c->di + 0x0592), c->ax);

    set_al(c, rd8(m, c->ds, 0x49FA));
    uint8_t mode = get_al(c);
    cmp8(c, mode, 1);
    if (mode == 1) {
        if (!run_mode1_loop(m, c))
            return false;
    } else {
        cmp8(c, mode, 2);
        if (mode >= 2) {
            cmp8(c, mode, 4);
            if (mode <= 4) {
                if (!run_mode2_loop(m, c))
                    return false;
            }
        }
    }

    set_al(c, rd8(m, c->ds, 0x49FA));
    wr8(m, c->ds, 0x49F9, get_al(c));
    uint8_t init_flag = rd8(m, c->ds, PR_IS_MESSAGE_AREA_CLEARED);
    cmp8(c, init_flag, 0);
    if (init_flag == 0) {
        push_byte_arg(m, c, 1);
        push_byte_arg(m, c, 0x11);
        push_byte_arg(m, c, 0x26);
        push_byte_arg(m, c, 0x16);
        if (!call_03F1_0137(m, c, 0x0D3A))
            return false;
        wr8(m, c->ds, PR_IS_MESSAGE_AREA_CLEARED, 1);
    }

    set_al(c, rd8(m, c->ss, frame_below(c, LOC_KEY)));
    wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    set_al(c, rd8(m, c->ss, frame_below(c, LOC_RESULT)));
    return true;
}

static void ovl_0068_0989(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x3C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0068_0989, 0x0989u, ovl_0068_0989)
