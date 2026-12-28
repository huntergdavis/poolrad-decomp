/* OVL_0068_0D6D, GAME.OVR unit 68h [0D6Dh,10A7h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "internal.h"
#ifdef POOLRAD_TYPED_MAPS
#include "route.h"
#endif

DOS16_CALL_FAR(03D5, 002F)
DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(0236)
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0AF8, 0B98)
DOS16_CALL_NEAR(05EE)
DOS16_CALL_FAR(0AF8, 0C10)
DOS16_CALL_NEAR(0000)
DOS16_CALL_FAR(03C5, 002A)
DOS16_CALL_NEAR(0294)
#define call_near_bash_door call_near_0294
DOS16_CALL_NEAR(04DF)
DOS16_CALL_NEAR(0648)
DOS16_CALL_NEAR(073B)
DOS16_CALL_FAR(08AE, 00DC)
DOS16_CALL_FAR(00BA, 290B)
DOS16_CALL_NEAR(0818)
DOS16_CALL_FAR(03D0, 002F)
DOS16_CALL_FAR(0464, 2595)

/* Negative stack-frame local offsets, used as (uint16_t)(c->bp - LOC_*). */
enum {
    LOC_RESULT = 0x01,
    LOC_EXTENDED = 0x02,
    LOC_STR_2B = 0x2B,
    LOC_KEY = 0x2C,
    LOC_STR_35 = 0x35,
    LOC_STR_12C = 0x12C
};

static bool append_cs_to_menu(machine *m, cpu *c, uint16_t cs_off,
                              uint16_t r_b0b, uint16_t r_b98, uint16_t r_b25)
{
    push_local_address_below(m, c, LOC_STR_12C);
    push_local_address_below(m, c, LOC_STR_2B);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_cs_pointer(m, c, cs_off);
    if (!call_0AF8_0B98(m, c, r_b98))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool init_menu_prefix(machine *m, cpu *c, uint16_t r_b25)
{
    wr8(m, c->ss, frame_below(c, LOC_STR_2B), 0);
    uint8_t flag = rd8(m, c->ds, PR_IS_BASH_MENU_OPTION_ENABLED);
    cmp8(c, flag, 0);
    if (flag == 0)
        return true;

    push_cs_pointer(m, c, 0x0D4C);
    push_local_address_below(m, c, LOC_STR_2B);
    c->ax = 0x0028;
    push16(m, c, c->ax);
    return call_0AF8_0B25(m, c, r_b25);
}

static bool read_menu_key(machine *m, cpu *c, uint16_t r_b0b, uint16_t r_2a)
{
    push_local_address_below(m, c, LOC_STR_35);
    push_cs_pointer(m, c, 0x0D64);
    if (!call_0AF8_0B0B(m, c, r_b0b))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    push_byte_arg(m, c, 0x0D);
    push_byte_arg(m, c, 0x0A);
    push_byte_arg(m, c, 0x0F);
    push_byte_arg(m, c, 0);
    push_byte_arg(m, c, 0);
    push_local_address_below(m, c, LOC_EXTENDED);
    if (!call_03C5_002A(m, c, r_2a))
        return false;
    return true;
}

static bool prompt_key(machine *m, cpu *c, uint16_t r_b0b, uint16_t r_2a)
{
    if (!read_menu_key(m, c, r_b0b, r_2a))
        return false;
    wr8(m, c->ss, frame_below(c, LOC_KEY), get_al(c));
    return true;
}

static bool handle_case_2(machine *m, cpu *c)
{
    if (!init_menu_prefix(m, c, 0x0DD3))
        return false;

    uint8_t flag = rd8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 6);
        if (!call_near_0236(m, c, 0x0DE1))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!append_cs_to_menu(m, c, 0x0D51, 0x0DF5, 0x0DFF, 0x0E0D))
                return false;
        }
    }

    flag = rd8(m, c->ds, 0x6DE0);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 0x1F);
        if (!call_near_05EE(m, c, 0x0E1B))
            return false;
        c->ax = or16(c, c->ax, c->dx);
        if (c->ax != 0) {
            if (!append_cs_to_menu(m, c, 0x0D57, 0x0E2F, 0x0E39, 0x0E47))
                return false;
        }
    }

    if (!append_cs_to_menu(m, c, 0x0D5E, 0x0E57, 0x0E61, 0x0E6F))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    push_cs_pointer(m, c, 0x0D5E);
    if (!call_0AF8_0C10(m, c, 0x0E7E))
        return false;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        return call_near_0000(m, c, 0x0E90);
    }

    if (!prompt_key(m, c, 0x0EA1, 0x0EBF))
        return false;
    uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 'B');
    if (key == 'B') {
        if (!call_near_bash_door(m, c, 0x0ECD))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    } else if (cmp8(c, key, 'P'), key == 'P') {
        if (!call_near_04DF(m, c, 0x0EDA))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    } else if (cmp8(c, key, 'K'), key == 'K') {
        if (!call_near_0648(m, c, 0x0EE7))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    }
    return true;
}

static bool handle_case_3(machine *m, cpu *c)
{
    if (!init_menu_prefix(m, c, 0x0F12))
        return false;

    uint8_t flag = rd8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 6);
        if (!call_near_0236(m, c, 0x0F20))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!append_cs_to_menu(m, c, 0x0D51, 0x0F34, 0x0F3E, 0x0F4C))
                return false;
        }
    }

    flag = rd8(m, c->ds, 0x6DE0);
    cmp8(c, flag, 0);
    if (flag != 0) {
        push_byte_arg(m, c, 5);
        if (!call_near_0236(m, c, 0x0F5A))
            return false;
        set_al(c, or8(c, get_al(c), get_al(c)));
        if (get_al(c) != 0) {
            if (!append_cs_to_menu(m, c, 0x0D57, 0x0F6E, 0x0F78, 0x0F86))
                return false;
        }
    }

    if (!append_cs_to_menu(m, c, 0x0D5E, 0x0F96, 0x0FA0, 0x0FAE))
        return false;
    push_local_address_below(m, c, LOC_STR_2B);
    push_cs_pointer(m, c, 0x0D5E);
    if (!call_0AF8_0C10(m, c, 0x0FBD))
        return false;
    if (/* FLAGS: ZF returned by 0AF8:0C10 (equality) */ flag_z(c)) {
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
        push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
        return call_near_0000(m, c, 0x0FCF);
    }

    if (!prompt_key(m, c, 0x0FE0, 0x0FFE))
        return false;
    uint8_t key = rd8(m, c->ss, frame_below(c, LOC_KEY));
    set_al(c, key);
    cmp8(c, key, 'B');
    if (key == 'B') {
        if (!call_near_bash_door(m, c, 0x100C))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    } else if (cmp8(c, key, 'P'), key == 'P') {
        wr8(m, c->ds, PR_IS_LOCK_PICKING_AVAILABLE, 0);
    } else if (cmp8(c, key, 'K'), key == 'K') {
        if (!call_near_0648(m, c, 0x1024))
            return false;
        wr8(m, c->ss, frame_below(c, LOC_RESULT), get_al(c));
    }
    return true;
}

static bool handle_mode_1(machine *m, cpu *c)
{
    c->di = les(m, c, c->ds, 0x49D6);
    uint16_t cnt = rd16(m, c->es, (uint16_t)(c->di + 0x0592));
    cmp16(c, cnt, 0x00FF);
    if (cnt >= 0x00FF) {
        c->di = les(m, c, c->ds, 0x49D6);
        c->ax = xor16(c, c->ax, c->ax);
        wr16(m, c->es, (uint16_t)(c->di + 0x0592), c->ax);
        return true;
    }

    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_Y));
    push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_FACING));
    if (!call_map_effective_door_state(m, c, 0x0DA3))
        return false;

    uint8_t res = get_al(c);
    cmp8(c, res, 1);
    if (res == 1) {
        wr8(m, c->ss, frame_below(c, LOC_RESULT), 1);
    } else {
        cmp8(c, res, 2);
        if (res == 2) {
            if (!handle_case_2(m, c))
                return false;
        } else {
            cmp8(c, res, 3);
            if (res == 3) {
                if (!handle_case_3(m, c))
                    return false;
            }
        }
    }

    uint8_t done = rd8(m, c->ss, frame_below(c, LOC_RESULT));
    cmp8(c, done, 0);
    if (done != 0) {
        if (!call_near_073B(m, c, 0x1031))
            return false;
    } else {
        push16(m, c, rd16(m, c->ds, 0x2622));
        if (!call_08AE_00DC(m, c, 0x103C))
            return false;
    }
    return call_00BA_290B(m, c, 0x1041);
}

#ifdef POOLRAD_TYPED_MAPS
static uint8_t move_read(void *ctx, MapMoveByte field)
{
    MapBoundary *b = ctx;
    switch (field) {
    case MOVE_MODE: return b->route->ds[0x49fa];
    case MOVE_RESULT: return b->result;
    case MOVE_BASH_ENABLED: return b->route->ds[PR_IS_BASH_MENU_OPTION_ENABLED];
    case MOVE_PICK_ENABLED: return b->route->ds[PR_IS_LOCK_PICKING_AVAILABLE];
    case MOVE_KNOCK_ENABLED: return b->route->ds[0x6de0];
    default: b->route->status = PR_MAP_UNBOUND; return 0;
    }
}
static void move_write(void *ctx, MapMoveByte field, uint8_t value)
{
    MapBoundary *b = ctx;
    switch (field) {
    case MOVE_RESULT: b->result = value; break;
    case MOVE_PICK_ENABLED: b->route->ds[PR_IS_LOCK_PICKING_AVAILABLE] = value; break;
    case MOVE_FIRST_MARKER: b->route->ds[0x6b00] = value; break;
    case MOVE_SECOND_MARKER: b->route->ds[0x6b05] = value; break;
    default: b->route->status = PR_MAP_UNBOUND;
    }
}
static uint16_t move_counter(void *ctx)
{
    uint8_t *p = ((MapBoundary *)ctx)->route->w1 + 0x592;
    return p[0] | (uint16_t)p[1] << 8;
}
static void reset_counter(void *ctx)
{
    uint8_t *p = ((MapBoundary *)ctx)->route->w1 + 0x592;
    p[0] = p[1] = 0;
}
static void begin_menu(void *ctx, MapDoorMenu menu)
{
    MapBoundary *b = ctx;
    if (menu != MENU_FIELD_TWO && menu != MENU_FIELD_THREE)
        b->route->status = PR_MAP_UNBOUND;
    b->menu[0] = 0;
}
static bool offer(void *ctx, MapMenuPart part)
{
    MapBoundary *b = ctx;
    const pr_map_binding *h = &b->route->binding;
    const pr_map_services *s = h->services;
    if (b->route->status != PR_MAP_RETURNED) return false;
    if (part == OFFER_BASH)
        return map_completed(b, s->assign(h->context, b->menu, map_literal(b, 0x0d4c), 40));
    if (part != OFFER_PICK && part != OFFER_KNOCK && part != OFFER_END) return false;
    const uint8_t *text = map_literal(b, part == OFFER_PICK ? 0x0d51 :
                                        part == OFFER_KNOCK ? 0x0d57 : 0x0d5e);
    return map_completed(b, s->load(h->context, b->work, b->menu)) &&
           map_completed(b, s->append(h->context, b->work, text)) &&
           map_completed(b, s->assign(h->context, b->menu, b->work, 40));
}
static bool only_end(void *ctx, bool *equal)
{
    MapBoundary *b = ctx;
    const pr_map_binding *h = &b->route->binding;
    return map_completed(b, h->services->compare(h->context, b->menu,
                         map_literal(b, 0x0d5e), equal));
}
static bool move_service(void *ctx, MapMoveCall op, uint8_t *out)
{
    MapBoundary *b = ctx;
    const pr_map_binding *h = &b->route->binding;
    const pr_map_services *s = h->services;
    uint8_t *ds = b->route->ds;
    if (b->route->status != PR_MAP_RETURNED) return false;
    switch (op) {
    case MOVE_CHECK_PICK: return map_eligible(b->route, 6, out);
    case MOVE_CHECK_KNOCK: return map_eligible(b->route, 5, out);
    case MOVE_FIND_KNOCK: {
        pr_u68_far node;
        if (!map_find_knock(b->route, &node)) return false;
        *out = node.offset || node.segment;
        return true;
    }
    case MOVE_PROMPT: {
        uint8_t *frame = b->machine->ram + 16u * b->edge->ss + b->edge->bp;
        if (!map_completed(b, s->load(h->context, b->prompt, map_literal(b, 0x0d64)))) return false;
        /* A nested input service can update these caller-owned bytes even
         * on refusal. Lend them directly, as for the exploration prompt. */
        pr_map_input_locals parent = {frame - LOC_KEY, frame - LOC_RESULT};
        *parent.decision = b->result;
        if (!map_completed(b, s->input(h->context, b->prompt, b->menu, 13, 10, 15,
                                       0, 0, frame - LOC_EXTENDED, parent, out))) return false;
        *parent.key = *out;
        b->result = *parent.decision;
        return true; /* The movement policy selects B/P/K or leaves the menu. */
    }
    case MOVE_BLOCKED:
        return map_completed(b, s->resident(h->context, ds[0x2622] | (uint16_t)ds[0x2623] << 8));
    case MOVE_GRID_DISPLAY: return map_completed(b, s->display(h->context));
    case MOVE_FINISH_BUFFER: return map_completed(b, s->finish(h->context, ds + 0x6abe));
    case MOVE_RELEASE_FIRST:
    case MOVE_RELEASE_SECOND:
        return map_completed(b, s->release(h->context,
                             ds + (op == MOVE_RELEASE_FIRST ? 0x6b01 : 0x6b06)));
    default: return false;
    }
}
static bool bound_move(machine *m, cpu *c)
{
    MapBoundary b = {.machine=m, .edge=c, .route=m->context};
    MapMoveOps ops = {&b, move_read, move_write, move_counter, reset_counter,
                      begin_menu, offer, only_end, move_service, NULL};
    return map_dispatch_movement(&ops);
}
#endif

static bool body(machine *m, cpu *c)
{
#ifdef POOLRAD_TYPED_MAPS
    if (m->call == map_area_call) {
        if (bound_move(m, c)) return true;
        if (m->status == PR_DOS16_OK) m->status = PR_DOS16_CALL_ABORT;
        return false;
    }
#endif
    wr8(m, c->ss, frame_below(c, LOC_RESULT), 0);
    set_al(c, rd8(m, c->ds, 0x49FA));
    uint8_t mode = get_al(c);
    cmp8(c, mode, 1);
    if (mode == 1) {
        if (!handle_mode_1(m, c))
            return false;
    } else {
        cmp8(c, mode, 2);
        if (mode >= 2) {
            cmp8(c, mode, 4);
            if (mode <= 4) {
                c->di = les(m, c, c->ds, 0x49D6);
                uint16_t cnt = rd16(m, c->es, (uint16_t)(c->di + 0x0592));
                cmp16(c, cnt, 0x00FF);
                if (cnt < 0x00FF) {
                    if (!call_near_0818(m, c, 0x1069))
                        return false;
                    if (!call_00BA_290B(m, c, 0x106E))
                        return false;
                } else {
                    c->di = les(m, c, c->ds, 0x49D6);
                    c->ax = xor16(c, c->ax, c->ax);
                    wr16(m, c->es, (uint16_t)(c->di + 0x0592), c->ax);
                }
            }
        }
    }

    c->di = 0x6ABE;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_03D0_002F(m, c, 0x1085))
        return false;
    c->di = 0x6B01;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_2595(m, c, 0x108F))
        return false;
    c->di = 0x6B06;
    push16(m, c, c->ds);
    push16(m, c, c->di);
    if (!call_0464_2595(m, c, 0x1099))
        return false;

    wr8(m, c->ds, 0x6B00, 0xFF);
    wr8(m, c->ds, 0x6B05, 0xFF);
    return true;
}

static void ovl_0068_0d6d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 0x012C);
    if (!body(m, c))
        return;
    c->sp = c->bp;
    c->bp = pop16(m, c);
    retf(m, c, 0);
}

DOS16_HANDLER(pr_ovl_0068_0d6d, 0x0D6Du, ovl_0068_0d6d)
