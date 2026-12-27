/* Test only. The stored DOS16 rows stop at callbacks; the CPU audit
 * instead executes the retained dice/RNG chain and both 0109 calls. */
#include "internal.h"
#include "poolrad/recovered/overlay_u68_movement_flag_04df_cpu.h"
#include "poolrad/recovered/overlay_u68_map_update_0109_cpu.h"
#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"
#include <string.h>

DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_NEAR(0109)

enum { MEMBER = -5, SAVED = -10, SUCCESS = -6, RESULT = -1 };

typedef struct {
    machine *m;
    cpu *c;
    pr_u68_04df_status stop;
    int last;
} PickFrame;

static bool can_try(void *context)
{
    PickFrame *f = context;
    cpu *c = f->c;
    c->ax = or16(c, frame_word(f->m, c, MEMBER), frame_word(f->m, c, MEMBER + 2));
    if (!c->ax) return false;
    uint8_t done = frame_byte(f->m, c, SUCCESS);
    cmp8(c, done, 0);
    return !done;
}

static bool returned(PickFrame *f, bool ok, uint16_t cs, uint16_t ip)
{
    if (!ok) f->stop = PR_U68_04DF_CALLEE;
    else if (f->c->cs != cs || f->c->ip != ip) f->stop = PR_U68_04DF_TRANSFER;
    return f->stop == PR_U68_04DF_OK;
}

static bool roll(void *context, uint8_t dice, uint8_t sides, uint8_t *value)
{
    PickFrame *f = context;
    machine *m = f->m;
    cpu *c = f->c;
    c->di = les(m, c, c->ss, frame_address(c, MEMBER));
    frame_store16(m, c, SAVED, c->di);
    frame_store16(m, c, SAVED + 2, c->es);
    PUSH_BYTE_ARGS(m, c, dice, sides);
    if (m->call) {
        if (!call_00B0_0048(m, c, 0x0518)) return false;
    } else {
        uint16_t cs = c->cs;
        c->ip = 0x0513;
        uint16_t stub = rd16(m, cs, 0x0516);
        if (rd8(m, cs, 0x0513) != 0x9a || rd16(m, cs, 0x0514) != 0x48 ||
            rd8(m, stub, 0x48) != 0xea || rd16(m, stub, 0x49) != 0x0de3) {
            f->stop = PR_U68_04DF_CODE;
            return false;
        }
        push16(m, c, cs);
        push16(m, c, 0x0518);
        c->cs = rd16(m, stub, 0x4b);
        c->ip = 0x0de3;
        pr_u9e_entry8_compose_cpu chain;
        memcpy(&chain, c, sizeof chain);
        f->last = pr_u9e_entry8_fullstate_compose_0de3(m->ram, PR_DOS16_RAM_SIZE, &chain, 256);
        memcpy(c, &chain, sizeof chain);
        if (!returned(f, f->last == PR_U9E_ENTRY8_COMPOSE_RETURNED, cs, 0x0518)) return false;
    }
    *value = get_al(c);
    return true;
}

static uint8_t member_byte(PickFrame *f, uint16_t offset)
{
    cpu *c = f->c;
    c->di = les(f->m, c, c->ss, frame_address(c, SAVED));
    return rd8(f->m, c->es, c->di + offset);
}

static uint8_t threshold(void *context)
{
    PickFrame *f = context;
    uint8_t limit = member_byte(f, 0x78);
    cmp8(f->c, get_al(f->c), limit);
    return limit;
}

static bool busy(void *context)
{
    PickFrame *f = context;
    uint8_t value = member_byte(f, 0x10c);
    cmp8(f->c, value, 0);
    return value != 0;
}

static void succeed(void *context)
{
    PickFrame *f = context;
    frame_store8(f->m, f->c, SUCCESS, 1);
}

/* The composed CPU reads each link word as one physical operand.
 * Its start offset wraps independently; its high byte advances on
 * the 20-bit bus, not back to offset zero in the same segment. */
static uint16_t link_word(const machine *m, uint16_t segment, uint16_t offset)
{
    size_t at = dos16_at(segment, offset);
    size_t high = (at + 1) & (PR_DOS16_RAM_SIZE - 1);
    return (uint16_t)(m->ram[at] | ((uint16_t)m->ram[high] << 8));
}

static void advance(void *context)
{
    PickFrame *f = context;
    cpu *c = f->c;
    if (f->m->call) {
        /* The separate DOS16 callback contract wraps each byte offset. */
        dos16_les_di_read_ax_dx(f->m, c, c->ss, frame_address(c, MEMBER), 0x104, 0x106);
    } else {
        c->di = les(f->m, c, c->ss, frame_address(c, MEMBER));
        c->ax = link_word(f->m, c->es, (uint16_t)(c->di + 0x104));
        c->dx = link_word(f->m, c->es, (uint16_t)(c->di + 0x106));
    }
    frame_store16(f->m, c, MEMBER, c->ax);
    frame_store16(f->m, c, MEMBER + 2, c->dx);
}

static bool clear_and_check(void *context)
{
    PickFrame *f = context;
    wr8(f->m, f->c->ds, PR_IS_LOCK_PICKING_AVAILABLE, 0);
    uint8_t value = frame_byte(f->m, f->c, SUCCESS);
    cmp8(f->c, value, 0);
    return value != 0;
}

static bool mark(void *context, bool adjacent)
{
    PickFrame *f = context;
    cpu *c = f->c;
    machine *m = f->m;
    if (!adjacent) {
        for (int i = 0; i < 3; ++i)
            push_byte_arg(m, c, rd8(m, c->ds, PR_PARTY_MAP_X + i));
    } else {
        for (int i = 0; i < 2; ++i) {
            c->di = rd8(m, c->ds, PR_PARTY_FACING);
            uint16_t table = i ? 0x273f : 0x2736;
            int8_t delta = (int8_t)rd8(m, c->ds, c->di + table);
            int8_t position = (int8_t)rd8(m, c->ds, PR_PARTY_MAP_X + i);
            c->dx = (uint16_t)delta;
            (void)add16(c, (uint16_t)position, c->dx);
            c->ax = (uint16_t)map_adjacent_coordinate(position, delta);
            push16(m, c, c->ax);
        }
        uint8_t facing = rd8(m, c->ds, PR_PARTY_FACING);
        c->dx = add16(c, facing, 4) / 8;
        c->cx = 8;
        c->ax = map_opposite_facing(facing);
        /* Callback checker: IDIV leaves ADD flags. Full chain: the next
         * 0109 rewrites arithmetic flags before returning. */
        push16(m, c, c->ax);
    }
    uint16_t back = adjacent ? 0x059e : 0x0560;
    if (m->call) return call_near_0109(m, c, back);
    uint16_t cs = c->cs;
    push16(m, c, cs);
    push16(m, c, back);
    c->ip = 0x0109;
    pr_u68_0109_cpu state;
    memcpy(&state, c, sizeof state);
    f->last = pr_u68_map_update_0109_cpu(m->ram, PR_DOS16_RAM_SIZE, &state);
    memcpy(c, &state, sizeof state);
    return returned(f, f->last == PR_U68_0109_OK, cs, back);
}

static void run(PickFrame *f, const unsigned *cap)
{
    cpu *c = f->c;
    machine *m = f->m;
    ENTER_FRAME(m, c, 10);
    frame_store8(m, c, SUCCESS, 0);
    c->ax = rd16(m, c->ds, 0x5d96);
    c->dx = rd16(m, c->ds, 0x5d98);
    frame_store16(m, c, MEMBER, c->ax);
    frame_store16(m, c, MEMBER + 2, c->dx);
    MapPickOps ops = {f, can_try, roll, threshold, busy, succeed, advance, clear_and_check, mark};
    MapPickStop stop = map_try_door_p_action(&ops, cap);
    if (stop == MAP_PICK_LIMIT) {
        c->ip = 0x04f6;
        f->stop = PR_U68_04DF_LIMIT;
    }
    if (stop != MAP_PICK_DONE) return;
    frame_store8(m, c, RESULT, frame_byte(m, c, SUCCESS));
    set_al(c, frame_byte(m, c, RESULT));
    LEAVE_FRAME(m, c, 0);
}

static void callbacks(machine *m, cpu *c)
{
    PickFrame f = {m, c, PR_U68_04DF_OK, -1};
    run(&f, NULL);
}

DOS16_HANDLER(typed_pick_callbacks, 0x04df, callbacks)

static pr_u68_04df_status bridge(uint8_t *ram, size_t size, cpu *c, unsigned cap, int *last)
{
    if (last) *last = -1;
    if (!ram || !c || size != PR_DOS16_RAM_SIZE || c->ip != 0x04df) return PR_U68_04DF_ARGUMENT;
    machine mem = {ram, NULL, NULL, PR_DOS16_OK};
    PickFrame f = {&mem, c, PR_U68_04DF_OK, -1};
    run(&f, &cap);
    if (last) *last = f.last;
    return f.stop;
}

pr_u68_04df_status typed_pick_cpu(uint8_t *ram, size_t size, pr_u68_04df_cpu *state, unsigned cap, int *last)
{
    cpu local;
    _Static_assert(sizeof local == sizeof *state, "14-word CPU");
    if (state) memcpy(&local, state, sizeof local);
    pr_u68_04df_status status = bridge(ram, size, state ? &local : NULL, cap, last);
    if (state) memcpy(state, &local, sizeof local);
    return status;
}
