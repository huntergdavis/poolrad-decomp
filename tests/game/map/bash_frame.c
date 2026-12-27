/* Test frames only. Stored cases inject all calls. The composed build
 * instead executes the existing nested CPU models at guarded call sites. */
#include "pair_frame.h"
#include "poolrad/recovered/overlay_u3bd_lookup_fullstate.h"
#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"
#include <string.h>

typedef struct {
    Frame f;
    bool special;
    uint8_t type;
    unsigned remaining, dice_limit;
    pr_u68_roll_gate_cpu_report *report;
    pr_u68_roll_gate_cpu_status stop;
} Bash;

#ifdef PAIR_PHYSICAL
static bool composed(Bash *b, uint16_t off, uint16_t back)
{
    Frame *f = &b->f;
    cpu *c = f->c;
    uint8_t *ram = f->m->ram;
    uint16_t caller = c->cs;
    pr_u68_roll_gate_cpu_report *r = b->report;
    r->status = -1;
    b->stop = PR_U68_ROLL_CPU_CODE;
    if (off == 0x0109) {
        r->callee = PR_U68_ROLL_CPU_MAP;
        push(f, caller); /* PUSH CS precedes the near CALL guard. */
        c->ip = back - 3;
        if (rd8(f->m, caller, c->ip) != 0xe8 ||
            (uint16_t)(back + read_word(f, caller, back - 2)) != off) return false;
        push(f, back);
        c->ip = off;
        pr_u68_0109_cpu state;
        memcpy(&state, c, sizeof state);
        r->status = pr_u68_map_update_0109_cpu(ram, PR_DOS16_RAM_SIZE, &state);
        memcpy(c, &state, sizeof state);
    } else {
        bool field = off == 0x2f;
        r->callee = field ? PR_U68_ROLL_CPU_FIELD : PR_U68_ROLL_CPU_DICE;
        c->ip = back - 5;
        if (rd8(f->m, caller, c->ip) != 0x9a || read_word(f, caller, back - 4) != off) return false;
        uint16_t stub = read_word(f, caller, back - 2);
        uint16_t entry = field ? 0x0350 : 0x0de3;
        if (rd8(f->m, stub, off) != 0xea || read_word(f, stub, off + 1) != entry) return false;
        uint16_t target = read_word(f, stub, off + 3);
        push(f, caller);
        push(f, back);
        c->cs = target;
        c->ip = entry;
        if (field) {
            pr_u3bd_lookup_cpu state;
            memcpy(&state, c, sizeof state);
            r->status = pr_u3bd_field_0350_fullstate(ram, PR_DOS16_RAM_SIZE, &state);
            memcpy(c, &state, sizeof state);
        } else {
            pr_u9e_entry8_compose_cpu state;
            memcpy(&state, c, sizeof state);
            r->status = pr_u9e_entry8_fullstate_compose_0de3(ram, PR_DOS16_RAM_SIZE, &state, b->dice_limit);
            memcpy(c, &state, sizeof state);
            /* The retained composition pins undefined XOR AF only here. */
            if (r->status == PR_U9E_ENTRY8_COMPOSE_LIMIT) c->flags &= (uint16_t)~0x10;
        }
    }
    if (r->status) b->stop = PR_U68_ROLL_CPU_CALLEE;
    else if (c->cs != caller || c->ip != back) b->stop = PR_U68_ROLL_CPU_TRANSFER;
    else b->stop = PR_U68_ROLL_CPU_OK;
    return b->stop == PR_U68_ROLL_CPU_OK;
}
#endif

static bool invoke(Bash *b, uint16_t seg, uint16_t off, uint16_t back)
{
    Frame *f = &b->f;
#ifdef PAIR_PHYSICAL
    if (b->report) return composed(b, off, back);
#endif
    if (seg) return outside(f, seg, off, back);
    cpu *c = f->c;
    uint16_t cs = c->cs, bp = c->bp;
    push(f, cs);
    push(f, back);
    c->ip = off;
    if (!f->m->call(f->m->context, 0, off, f->m->ram, c))
        f->m->status = PR_DOS16_CALL_ABORT;
    else if (c->cs != cs || c->ip != back || c->bp != bp)
        f->m->status = PR_DOS16_TRANSFER;
    return f->m->status == PR_DOS16_OK;
}

static void load_pointer(Frame *f, unsigned distance)
{
    cpu *c = f->c;
    uint16_t at = c->bp - distance;
    c->di = read_word(f, c->ss, at);
#ifdef PAIR_PHYSICAL
    /* LES reads one four-byte operand, unlike the two member-link MOVs. */
    size_t p = dos16_at(c->ss, at);
    c->es = f->m->ram[(p + 2) & 0xfffff] | f->m->ram[(p + 3) & 0xfffff] << 8;
#else
    c->es = read_word(f, c->ss, at + 2);
#endif
}

static bool found(void *ctx)
{
    Bash *b = ctx;
    cpu *c = b->f.c;
    uint8_t value = frame_byte(b->f.m, c, -6);
    cmp8(c, value, 0);
    return value != 0;
}

static bool pending(void *ctx)
{
    Bash *b = ctx;
    Frame *f = &b->f;
    cpu *c = f->c;
    uint16_t off = read_word(f, c->ss, c->bp - 5);
    c->ax = or16(c, off, read_word(f, c->ss, c->bp - 3));
    return c->ax && !found(ctx);
}

static pr_u68_roll_gate_status select_member(void *ctx)
{
    Bash *b = ctx;
    Frame *f = &b->f;
    cpu *c = f->c;
    load_pointer(f, 5);
    write_word(f, c->ss, c->bp - 10, c->di);
    write_word(f, c->ss, c->bp - 8, c->es);
    return PR_U68_ROLL_OK;
}

static void party(Frame *f)
{
    byte_arg(f, rd8(f->m, f->c->ds, PR_PARTY_MAP_X));
    byte_arg(f, rd8(f->m, f->c->ds, PR_PARTY_MAP_Y));
    byte_arg(f, rd8(f->m, f->c->ds, PR_PARTY_FACING));
}

static bool field(void *ctx, uint8_t *result)
{
    Bash *b = ctx;
    party(&b->f);
    if (!invoke(b, 0x03d5, 0x002f, 0x02d9)) return false;
    *result = get_al(b->f.c);
    b->special = *result == 3;
    return true;
}

static uint8_t member_byte(void *ctx, uint16_t offset)
{
    Bash *b = ctx;
    Frame *f = &b->f;
    cpu *c = f->c;
    load_pointer(f, 10);
    uint8_t value = rd8(f->m, c->es, (uint16_t)(c->di + offset));
    set_al(c, value);
    /* Only the last comparison survives at a roll or loop limit. */
    uint8_t bound;
    if (offset == PR_U68_ROLL_TYPE_OFFSET) {
        b->type = value;
        if (b->special) bound = value >= 0x12 && value <= 0x18 ? value : 0x19;
        else if (value < 3 || value >= 0x12) bound = 0x12;
        else bound = value <= 7 ? 7 : value <= 15 ? 15 : 17;
    } else if (b->special) {
        bound = value >= 0x5b && value <= 0x63 ? 0x63 : 0x64;
    } else {
        bound = value <= 0x32 ? 0x32 : value <= 0x63 ? 0x63 : 0x64;
    }
    cmp8(c, value, bound);
    return value;
}

static void disable(void *ctx)
{
    Bash *b = ctx;
    wr8(b->f.m, b->f.c->ds, PR_IS_BASH_MENU_OPTION_ENABLED, 0);
}

static bool roll(void *ctx, MapBashRule check, uint8_t *result)
{
    Bash *b = ctx;
    static const uint16_t special[] = {0, 0x305, 0x31e, 0x342, 0x35f, 0x378, 0, 0x391};
    static const uint16_t ordinary[] = {0, 0x3c7, 0x3e5, 0x402};
    static const uint16_t subtype[] = {0, 0, 0, 0x42a, 0x447, 0x460};
    uint16_t back = (b->special ? special : b->type == 0x12 ? subtype : ordinary)[check.limit];
    byte_arg(&b->f, 1);
    byte_arg(&b->f, check.sides);
    if (!invoke(b, 0x00b0, 0x0048, back)) return false;
    *result = get_al(b->f.c);
    cmp8(b->f.c, *result, check.limit);
    return true;
}

static void succeed(void *ctx)
{
    Bash *b = ctx;
    frame_store8(b->f.m, b->f.c, -6, 1);
}

static void save_cursor(Frame *f)
{
    cpu *c = f->c;
    write_word(f, c->ss, c->bp - 5, c->ax);
    write_word(f, c->ss, c->bp - 3, c->dx);
}

static pr_u68_roll_gate_status advance(void *ctx)
{
    Bash *b = ctx;
    Frame *f = &b->f;
    cpu *c = f->c;
    load_pointer(f, 5);
    c->ax = read_word(f, c->es, (uint16_t)(c->di + 0x104));
    c->dx = read_word(f, c->es, (uint16_t)(c->di + 0x106));
    save_cursor(f);
    if (b->report) {
        if (!b->remaining) {
            c->ip = 0x02ab;
            b->stop = PR_U68_ROLL_CPU_LIMIT;
            return PR_U68_ROLL_CAPACITY;
        }
        --b->remaining;
    }
    return PR_U68_ROLL_OK;
}

static void adjacent_axis(Frame *f, uint16_t table, uint16_t coordinate)
{
    cpu *c = f->c;
    c->di = rd8(f->m, c->ds, PR_PARTY_FACING);
    c->dx = (uint16_t)map_bash_signed_byte(rd8(f->m, c->ds, c->di + table));
    uint16_t position = (uint16_t)map_bash_signed_byte(rd8(f->m, c->ds, coordinate));
    c->ax = add16(c, position, c->dx);
    push(f, c->ax);
}

static pr_u68_roll_gate_status mark(void *ctx, bool adjacent)
{
    Bash *b = ctx;
    Frame *f = &b->f;
    cpu *c = f->c;
    if (!adjacent) {
        party(f);
    } else {
        adjacent_axis(f, 0x2736, PR_PARTY_MAP_X);
        adjacent_axis(f, 0x273f, PR_PARTY_MAP_Y);
        uint16_t sum = add16(c, rd8(f->m, c->ds, PR_PARTY_FACING), 4);
        c->cx = 8;
        c->dx = sum / 8;
        c->ax = sum % 8;
        push(f, c->ax);
    }
    return invoke(b, 0, 0x109, adjacent ? 0x04d2 : 0x0494) ? PR_U68_ROLL_OK : PR_U68_ROLL_HOOK;
}

static void run(Bash *b)
{
    Frame *f = &b->f;
    cpu *c = f->c;
    const MapBashOps ops = {b, pending, select_member, field, member_byte, disable,
                            roll, succeed, advance, found, mark};
    push(f, c->bp);
    c->bp = c->sp;
    c->sp = sub16(c, c->sp, 10);
    frame_store8(f->m, c, -6, 0);
    c->ax = read_word(f, c->ds, 0x5d96);
    c->dx = read_word(f, c->ds, 0x5d98);
    save_cursor(f);
    if (map_bash_sequence(&ops, NULL) != PR_U68_ROLL_OK) return;
    frame_store8(f->m, c, -1, frame_byte(f->m, c, -6));
    set_al(c, frame_byte(f->m, c, -1));
    c->sp = c->bp;
    finish(f);
}

static void callbacks(machine *m, cpu *c)
{
    Bash b = {.f = {m, c}};
    run(&b);
}

DOS16_HANDLER(typed_bash, 0x0294, callbacks)

#ifdef PAIR_PHYSICAL
pr_u68_roll_gate_cpu_status typed_bash_cpu(uint8_t *ram, size_t size, pr_u68_roll_gate_cpu *state,
                                          unsigned cap, unsigned dice, pr_u68_roll_gate_cpu_report *report)
{
    pr_u68_roll_gate_cpu_report local;
    if (!report) report = &local;
    *report = (pr_u68_roll_gate_cpu_report){PR_U68_ROLL_CPU_NONE, -1};
    if (!state || !ram || size != PR_DOS16_RAM_SIZE || state->ip != 0x294 ||
        state->sp < 0x40 || state->sp > 0xfffc) return PR_U68_ROLL_CPU_ARGUMENT;
    machine m = {.ram = ram};
    cpu c;
    memcpy(&c, state, sizeof c);
    Bash b = {.f = {&m, &c}, .remaining = cap, .dice_limit = dice, .report = report};
    run(&b);
    memcpy(state, &c, sizeof c);
    return b.stop;
}
#endif
