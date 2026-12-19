/* GAME.OVR U38: readable translation of [1CAD,1E63).
 *
 * Publishes the target (the far pointer at +0Ah of the caller record's +108h
 * node) in DS:6826, shows the literal at +1C8D for the caller, and compares
 * the two actors' getter values through resident 1A29.  When resident 2199
 * finds key 7Fh for the caller, it scans the target's +C8h list (links at
 * +2Ah) for a marked node (+34h) carrying 76h at +2Fh, +30h or +31h; the first
 * such node shows the literal at +1C96, runs the reverse comparison and makes
 * the caller the published target.  Finally U9E entry 7 rolls for the target;
 * a zero result shows the literal at +1CA3 through the near notice at +0058.
 *
 * Every string goes through SYSTEM StrLoad, which pops only the literal
 * pointer: the temporary's pointer stays on the stack as an argument of the
 * next call (16EC or +0058). */
#include "poolrad/recovered/overlay_u38_handler_1cad.h"
#include "overlay_u38_batch1_internal.h"

#define TARGET_PTR 0x6826u
#define NODE_LIST 0xC8u
#define NODE_LINK 0x2Au
#define NODE_MARK 0x34u
#define TAG_VALUE 0x76u

typedef struct {
    uint8_t *ram;
    size_t ram_size;
    pr_u38_101d_cpu *cpu;
    pr_u38_1cad_call call;
    void *context;
} host;

static pr_u38_1cad_status call_far(const host *h, pr_u38_1cad_target target,
                                   uint16_t segment_fixup)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    uint16_t caller_cs = cpu->cs;
    uint16_t return_ip = (uint16_t)(segment_fixup + 2u);
    u38b1_enter_far(h->ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!h->call(h->context, target, h->ram, h->ram_size, cpu))
        return PR_U38_1CAD_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_1CAD_TRANSFER;
    return PR_U38_1CAD_OK;
}

static void push_al(const host *h, uint8_t al)
{
    h->cpu->ax = (uint16_t)((h->cpu->ax & 0xFF00u) | al);
    u38b1_push16(h->ram, h->cpu, h->cpu->ax);
}

/* PUSH [bp+0Eh]; PUSH [bp+0Ch]: the caller's record. */
static void push_record(const host *h)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    u38b1_push16(h->ram, cpu, u38b1_read16(h->ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(h->ram, cpu, u38b1_read16(h->ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
}

/* PUSH [6828h]; PUSH [6826h]: the published target, re-read from memory. */
static void push_target(const host *h)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    u38b1_push16(h->ram, cpu, u38b1_read16(h->ram, cpu->ds, (uint16_t)(TARGET_PTR + 2u)));
    u38b1_push16(h->ram, cpu, u38b1_read16(h->ram, cpu->ds, TARGET_PTR));
}

/* LEA DI,[bp-temp]; PUSH SS; PUSH DI; MOV DI,literal; PUSH CS; PUSH DI;
 * CALL StrLoad. */
static pr_u38_1cad_status load_literal(const host *h, uint8_t temp_neg,
                                       uint16_t literal, uint16_t fixup)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    cpu->di = (uint16_t)(cpu->bp - temp_neg);
    u38b1_push16(h->ram, cpu, cpu->ss);
    u38b1_push16(h->ram, cpu, cpu->di);
    cpu->di = literal;
    u38b1_push16(h->ram, cpu, cpu->cs);
    u38b1_push16(h->ram, cpu, cpu->di);
    return call_far(h, PR_U38_1CAD_STRLOAD_0B0B, fixup);
}

/* Push one getter value (AX of U3C6 :005C or :0061 on an actor). */
static pr_u38_1cad_status push_getter(const host *h, int of_target,
                                      pr_u38_1cad_target getter, uint16_t fixup)
{
    pr_u38_1cad_status status;
    if (of_target) push_target(h); else push_record(h);
    status = call_far(h, getter, fixup);
    if (status != PR_U38_1CAD_OK) return status;
    u38b1_push16(h->ram, h->cpu, h->cpu->ax);
    return PR_U38_1CAD_OK;
}

/* 1A29(a.5C, a.61, b.5C, b.61, 4, 2Dh) with fixups for the five calls. */
static pr_u38_1cad_status compare(const host *h, int target_first,
                                  const uint16_t fixup[5])
{
    pr_u38_1cad_status status;
    status = push_getter(h, target_first, PR_U38_1CAD_GETTER_005C, fixup[0]);
    if (status != PR_U38_1CAD_OK) return status;
    status = push_getter(h, target_first, PR_U38_1CAD_GETTER_0061, fixup[1]);
    if (status != PR_U38_1CAD_OK) return status;
    status = push_getter(h, !target_first, PR_U38_1CAD_GETTER_005C, fixup[2]);
    if (status != PR_U38_1CAD_OK) return status;
    status = push_getter(h, !target_first, PR_U38_1CAD_GETTER_0061, fixup[3]);
    if (status != PR_U38_1CAD_OK) return status;
    push_al(h, 0x04u);
    push_al(h, 0x2Du);
    return call_far(h, PR_U38_1CAD_COMPARE_1A29, fixup[4]);
}

static uint16_t local16(const host *h, uint16_t neg)
{
    return u38b1_read16(h->ram, h->cpu->ss, (uint16_t)(h->cpu->bp - neg));
}

/* LES DI,[bp-4]: the current list node. */
static void load_node(const host *h)
{
    h->cpu->di = local16(h, 4u);
    h->cpu->es = local16(h, 2u);
}

static uint8_t node_byte(const host *h, uint16_t field)
{
    return u38b1_read8(h->ram, h->cpu->es, (uint16_t)(h->cpu->di + field));
}

/* LES DI,[bp-4]; CMP BYTE ES:[DI+field],76h; result: equal. */
static int node_tagged(const host *h, uint16_t field)
{
    load_node(h);
    (void)u38b1_sub(h->cpu, node_byte(h, field), TAG_VALUE, 8u);
    return node_byte(h, field) == TAG_VALUE;
}

static const uint16_t first_compare[5] = {0x1CFBu, 0x1D07u, 0x1D15u, 0x1D23u, 0x1D2Fu};
static const uint16_t match_compare[5] = {0x1DCFu, 0x1DDDu, 0x1DE9u, 0x1DF5u, 0x1E01u};

static pr_u38_1cad_status scan_target_list(const host *h)
{
    pr_u38_101d_cpu *cpu = h->cpu;
    uint8_t *ram = h->ram;
    pr_u38_1cad_status status;
    uint16_t off;
    uint16_t seg;

    /* +1D4B: matched = 0; node = target->+C8h. */
    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), 0u);
    cpu->di = u38b1_read16(ram, cpu->ds, TARGET_PTR);
    cpu->es = u38b1_read16(ram, cpu->ds, (uint16_t)(TARGET_PTR + 2u));
    cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + NODE_LIST));
    cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + NODE_LIST + 2u));
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), cpu->ax);
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), cpu->dx);

    for (;;) {
        /* +1D63: stop at nil or once a node has matched. */
        off = local16(h, 4u);
        seg = local16(h, 2u);
        cpu->ax = u38b1_logic(cpu, (uint16_t)(off | seg), 16u);
        if (cpu->ax == 0u)
            return PR_U38_1CAD_OK;
        (void)u38b1_sub(cpu, u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)), 0u, 8u);
        if (u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)) != 0u)
            return PR_U38_1CAD_OK;

        /* +1D77: marked node with a 76h tag at +2Fh, +30h or +31h. */
        load_node(h);
        (void)u38b1_sub(cpu, node_byte(h, NODE_MARK), 0u, 8u);
        if (node_byte(h, NODE_MARK) != 0u &&
            (node_tagged(h, 0x2Fu) || node_tagged(h, 0x30u) || node_tagged(h, 0x31u))) {
            /* +1DA2: 16EC(target, literal +1C96, 0Ch, 0). */
            push_target(h);
            status = load_literal(h, 0x16u, 0x1C96u, 0x1DB7u);
            if (status != PR_U38_1CAD_OK) return status;
            push_al(h, 0x0Cu);
            push_al(h, 0x00u);
            status = call_far(h, PR_U38_1CAD_DISPLAY_16EC, 0x1DC2u);
            if (status != PR_U38_1CAD_OK) return status;

            /* +1DC4: reverse comparison, target first. */
            status = compare(h, 1, match_compare);
            if (status != PR_U38_1CAD_OK) return status;

            /* +1E03: matched = 1; the caller becomes the target. */
            u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), 1u);
            cpu->ax = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
            cpu->dx = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
            u38b1_write16(ram, cpu->ds, TARGET_PTR, cpu->ax);
            u38b1_write16(ram, cpu->ds, (uint16_t)(TARGET_PTR + 2u), cpu->dx);
        }

        /* +1E14: follow the live +2Ah link. */
        load_node(h);
        cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + NODE_LINK));
        cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + NODE_LINK + 2u));
        u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), cpu->ax);
        u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), cpu->dx);
    }
}

pr_u38_1cad_status pr_u38_handler_1cad(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1cad_call call, void *context)
{
    host h;
    pr_u38_1cad_status status;
    uint16_t caller_cs;
    uint16_t off;
    uint16_t seg;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x1CADu)
        return PR_U38_1CAD_ARGUMENT;
    h.ram = ram;
    h.ram_size = ram_size;
    h.cpu = cpu;
    h.call = call;
    h.context = context;

    /* +1CAD: PUSH BP; MOV BP,SP; SUB SP,16h. */
    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x0016u, 16u);

    /* +1CB3: DS:6826 = (record->+108h node)->+0Ah far pointer. */
    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
    off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
    seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
    cpu->di = off;
    cpu->es = seg;
    cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au));
    cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu));
    u38b1_write16(ram, cpu->ds, TARGET_PTR, cpu->ax);
    u38b1_write16(ram, cpu->ds, (uint16_t)(TARGET_PTR + 2u), cpu->dx);

    /* +1CCA: 16EC(record, literal +1C8D, 0Ah, 0); 19DE(12h). */
    push_record(&h);
    status = load_literal(&h, 0x12u, 0x1C8Du, 0x1CDDu);
    if (status != PR_U38_1CAD_OK) return status;
    push_al(&h, 0x0Au);
    push_al(&h, 0x00u);
    status = call_far(&h, PR_U38_1CAD_DISPLAY_16EC, 0x1CE8u);
    if (status != PR_U38_1CAD_OK) return status;
    push_al(&h, 0x12u);
    status = call_far(&h, PR_U38_1CAD_RES_19DE, 0x1CF0u);
    if (status != PR_U38_1CAD_OK) return status;

    /* +1CF2: comparison, caller first. */
    status = compare(&h, 0, first_compare);
    if (status != PR_U38_1CAD_OK) return status;

    /* +1D31: AL = 2199(record, 7Fh, &[bp-9]); non-zero scans the list. */
    push_record(&h);
    push_al(&h, 0x7Fu);
    cpu->di = (uint16_t)(cpu->bp - 9u);
    u38b1_push16(ram, cpu, cpu->ss);
    u38b1_push16(ram, cpu, cpu->di);
    status = call_far(&h, PR_U38_1CAD_LOOKUP_2199, 0x1D42u);
    if (status != PR_U38_1CAD_OK) return status;
    (void)u38b1_logic(cpu, (uint8_t)cpu->ax, 8u);           /* OR AL,AL */
    if ((uint8_t)cpu->ax != 0u) {
        status = scan_target_list(&h);
        if (status != PR_U38_1CAD_OK) return status;
    }

    /* +1E28: AL = U9E entry 7(target, 1, 0). */
    push_target(&h);
    push_al(&h, 0x01u);
    push_al(&h, 0x00u);
    status = call_far(&h, PR_U38_1CAD_ROLL_0043, 0x1E39u);
    if (status != PR_U38_1CAD_OK) return status;
    (void)u38b1_logic(cpu, (uint8_t)cpu->ax, 8u);           /* OR AL,AL */
    if ((uint8_t)cpu->ax == 0u) {
        /* +1E3F: +0058(target, 7, literal +1CA3) via PUSH CS; CALL 0058. */
        push_target(&h);
        push_al(&h, 0x07u);
        status = load_literal(&h, 0x13u, 0x1CA3u, 0x1E57u);
        if (status != PR_U38_1CAD_OK) return status;
        caller_cs = cpu->cs;
        u38b1_push16(ram, cpu, cpu->cs);
        u38b1_push16(ram, cpu, 0x1E5Du);
        cpu->ip = (uint16_t)PR_U38_1CAD_NOTICE_0058;
        if (!call(context, PR_U38_1CAD_NOTICE_0058, ram, ram_size, cpu))
            return PR_U38_1CAD_CALL_ABORT;
        if (cpu->cs != caller_cs || cpu->ip != 0x1E5Du)
            return PR_U38_1CAD_TRANSFER;
    }

    /* +1E5D: MOV SP,BP; POP BP; RETF 0Ah. */
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1CAD_OK;
}
