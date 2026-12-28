/* SUPERSEDED for OVL_001E_0928 by src/game/spells/temple_stone_to_flesh.c; kept for its own tests and audits. */ /* GAME.OVR U1E [0249,02CF), [02ED,03C6), [0401,04F8), [0510,072E),
 * [0751,081E), [083A,090A), and [0928,09B5).
 * Evidence: docs/re/U1E_CURE_BLINDNESS_0249_CPU.md, docs/re/U1E_CURE_DISEASE_02ED_CPU.md,
 * docs/re/U1E_TREAT_WOUNDS_0401_CPU.md, docs/re/U1E_RAISE_DEAD_0510_CPU.md,
 * docs/re/U1E_NEUTRALIZE_POISON_0751_CPU.md,
 * docs/re/U1E_REMOVE_CURSE_083A_CPU.md, and docs/re/U1E_STONE_TO_FLESH_0928_CPU.md. */
#include "poolrad/recovered/overlay_u1e_stone_to_flesh_0928_cpu.h"

#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define RAM_MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static size_t frame(const pr_system_leaf_cpu *cpu, int displacement)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + displacement));
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static void write_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static void push_word(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write_word(ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t pop_word(const uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    const uint16_t word = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return word;
}

static uint16_t subtract_flags(pr_system_leaf_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (left < right)
        flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u)
        flags |= 0x0010u;
    if (result == 0u)
        flags |= 0x0040u;
    if ((result & sign) != 0u)
        flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u)
        flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static int equal_after_cmp(pr_system_leaf_cpu *cpu, uint8_t left, uint8_t right)
{
    return subtract_flags(cpu, left, right, 0xFFu, 0x80u) == 0u;
}

static void load_far(const uint8_t *ram, pr_system_leaf_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & RAM_MASK);
}

static size_t field(const pr_system_leaf_cpu *cpu, uint16_t offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static size_t member_field(const uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t offset)
{
    load_far(ram, cpu, physical(cpu->ds, 0x5D92u));
    return field(cpu, offset);
}

static pr_u1e_0928_status expected_return(const pr_system_leaf_cpu *cpu,
                                         uint16_t segment, uint16_t offset)
{
    if (cpu->cs != segment || cpu->ip != offset)
        return PR_U1E_0928_TRANSFER;
    return PR_U1E_0928_RETURNED;
}

static int enter_far_call(uint8_t *ram, pr_system_leaf_cpu *cpu,
                          uint16_t site, uint16_t destination, uint16_t entry)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || read_word(ram, (at + 1u) & RAM_MASK) != destination)
        return 0;
    segment = read_word(ram, (at + 3u) & RAM_MASK);
    if (entry != 0u) {
        const size_t stub = physical(segment, destination);
        if (ram[stub] != 0xEAu || read_word(ram, (stub + 1u) & RAM_MASK) != entry)
            return 0;
        segment = read_word(ram, (stub + 3u) & RAM_MASK);
        destination = entry;
    }
    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = destination;
    return 1;
}

static pr_u1e_0928_status load_prompt(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                     uint16_t site, uint16_t literal, uint16_t local)
{
    const uint16_t caller = cpu->cs;

    cpu->di = (uint16_t)(cpu->bp - local);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = literal;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, site, 0x0B0Bu, 0u))
        return PR_U1E_0928_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, (uint16_t)(site + 5u));
}

static pr_u1e_0928_status call_ui(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                 pr_u1e_0928_host_call host, void *context,
                                 uint16_t site, uint16_t destination)
{
    const uint16_t caller = cpu->cs;
    const uint16_t next = (uint16_t)(site + 3u);
    const size_t at = physical(caller, site);

    push_word(ram, cpu, caller);
    cpu->ip = site;
    if (ram[at] != 0xE8u ||
        read_word(ram, (at + 1u) & RAM_MASK) != (uint16_t)(destination - next))
        return PR_U1E_0928_CODE;
    push_word(ram, cpu, next);
    cpu->ip = destination;
    if (!host || host(context, site, ram, size, cpu))
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, next);
}

static pr_u1e_0928_status return_service(const uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U1E_0928_RETURNED;
}

pr_u1e_0928_status pr_u1e_stone_to_flesh_0928_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_u1e_0928_host_call host, void *context)
{
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x0928u)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x114u); /* CMP replaces the SUB flags. */
    ram[frame(cpu, -0x104)] = 0u;
    ram[frame(cpu, -0x105)] = 0x59u;
    if (!equal_after_cmp(cpu, ram[member_field(ram, cpu, 0x10Cu)], 7u)) {
        status = load_prompt(ram, size, cpu, 0x0950u, 0x090Au, 0x114u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, host, context, 0x0956u, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
        status = load_prompt(ram, size, cpu, 0x096Fu, 0x0919u, 0x114u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        cpu->ax = 0x07D0u;
        push_word(ram, cpu, cpu->ax);
        status = call_ui(ram, size, cpu, host, context, 0x0979u, 0x00BFu);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u) &&
            equal_after_cmp(cpu, ram[member_field(ram, cpu, 0x10Cu)], 7u)) {
            ram[physical(cpu->es, (uint16_t)(cpu->di + 0x10Cu))] = 0u;
            ram[member_field(ram, cpu, 0x10Du)] = 1u;
            ram[member_field(ram, cpu, 0x11Bu)] = 1u;
        }
    }

    return return_service(ram, cpu);
}

static void read_inventory_link(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t offset)
{
    cpu->ax = read_word(ram, field(cpu, offset));
    cpu->dx = read_word(ram, field(cpu, (uint16_t)(offset + 2u)));
    write_word(ram, frame(cpu, -5), cpu->ax);
    write_word(ram, frame(cpu, -3), cpu->dx);
}

static pr_u1e_0928_status scan_inventory(uint8_t *ram, pr_system_leaf_cpu *cpu,
                                        size_t remaining)
{
    load_far(ram, cpu, physical(cpu->ds, 0x5D92u));
    read_inventory_link(ram, cpu, 0x00C8u);
    for (;;) {
        cpu->ax = (uint16_t)(read_word(ram, frame(cpu, -5)) |
                             read_word(ram, frame(cpu, -3)));
        /* The guard or the post-loop CMP supersedes the OR flags. */
        if (cpu->ax == 0u || !equal_after_cmp(cpu, ram[frame(cpu, -1)], 0u))
            return PR_U1E_0928_RETURNED;
        if (remaining == 0u) {
            cpu->ip = 0x0871u;
            return PR_U1E_083A_LIMIT;
        }
        --remaining;

        load_far(ram, cpu, frame(cpu, -5));
        if (!equal_after_cmp(cpu, ram[field(cpu, 0x36u)], 0u))
            ram[frame(cpu, -1)] = 1u;
        load_far(ram, cpu, frame(cpu, -5));
        read_inventory_link(ram, cpu, 0x002Au);
    }
}

static void push_member(uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    push_word(ram, cpu, read_word(ram, physical(cpu->ds, 0x5D94u)));
    push_word(ram, cpu, read_word(ram, physical(cpu->ds, 0x5D92u)));
}

static void push_member_key(uint8_t *ram, pr_system_leaf_cpu *cpu, uint8_t key)
{
    push_member(ram, cpu);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | key);
    push_word(ram, cpu, cpu->ax);
}

static pr_u1e_0928_status call_sidecar_lookup(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                             unsigned loopbacks, uint16_t site, uint16_t cursor)
{
    const uint16_t caller = cpu->cs;
    pr_res_2199_cpu inner;
    pr_res_2199_status status;

    cpu->di = (uint16_t)(cpu->bp - cursor);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, site, 0x2199u, 0u))
        return PR_U1E_0928_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (resident lookup)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_res_00ba_2199_cpu(ram, size, &inner, loopbacks);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_RES_2199_LIMIT)
        return PR_U1E_083A_LIMIT;
    if (status != PR_RES_2199_OK)
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, (uint16_t)(site + 5u));
}

static pr_u1e_0928_status find_sidecar(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                      unsigned loopbacks, uint16_t site, uint8_t key, uint16_t cursor)
{
    push_member_key(ram, cpu, key);
    return call_sidecar_lookup(ram, size, cpu, loopbacks, site, cursor);
}

pr_u1e_0928_status pr_u1e_remove_curse_083a_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_083a_io *io)
{
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x083Au)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x11Au); /* CMP replaces the SUB flags. */
    ram[frame(cpu, -0x109)] = 0u;
    ram[frame(cpu, -0x10A)] = 0x59u;
    ram[frame(cpu, -1)] = 0u;
    status = scan_inventory(ram, cpu, io->inventory_visits);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    if (equal_after_cmp(cpu, ram[frame(cpu, -1)], 0u)) {
        status = find_sidecar(ram, size, cpu, io->sidecar_loopbacks, 0x08A8u, 0x24u, 9u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        /* OR AL,AL has the same stored flags as this comparison with zero. */
        if (equal_after_cmp(cpu, (uint8_t)cpu->ax, 0u)) {
            status = load_prompt(ram, size, cpu, 0x08BCu, 0x081Eu, 0x119u);
            if (status != PR_U1E_0928_RETURNED)
                return status;
            status = call_ui(ram, size, cpu, io->host, io->context, 0x08C2u, 0x0013u);
            if (status != PR_U1E_0928_RETURNED)
                return status;
            ram[frame(cpu, -0x10A)] = (uint8_t)cpu->ax;
        }
    }

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x10A)], 0x59u)) {
        status = load_prompt(ram, size, cpu, 0x08DBu, 0x082Du, 0x117u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        cpu->ax = 0x0DACu;
        push_word(ram, cpu, cpu->ax);
        status = call_ui(ram, size, cpu, io->host, io->context, 0x08E5u, 0x00BFu);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x10A)] = (uint8_t)cpu->ax;
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x10A)], 0x59u)) {
            const uint16_t caller = cpu->cs;
            cpu->ax = read_word(ram, physical(cpu->ds, 0x5D92u));
            cpu->dx = read_word(ram, physical(cpu->ds, 0x5D94u));
            write_word(ram, physical(cpu->ds, 0x6C95u), cpu->ax);
            write_word(ram, physical(cpu->ds, 0x6C97u), cpu->dx);
            if (!enter_far_call(ram, cpu, 0x0901u, 0x004Du, 0u))
                return PR_U1E_0928_CODE;
            if (!io->host || io->host(io->context, 0x0901u, ram, size, cpu))
                return PR_U1E_0928_CALLEE_STOP;
            status = expected_return(cpu, caller, 0x0906u);
            if (status != PR_U1E_0928_RETURNED)
                return status;
        }
    }
    return return_service(ram, cpu);
}

static pr_u1e_0928_status call_sidecar_release(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                              const pr_u9e_0026_limits *limits, uint16_t site)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_0026_cpu inner;
    pr_u9e_0026_status status;

    cpu->ax = 0u;
    cpu->dx = 0u;
    (void)equal_after_cmp(cpu, 0u, 0u); /* XOR AX,AX and XOR DX,DX. */
    push_word(ram, cpu, cpu->dx);
    push_word(ram, cpu, cpu->ax);
    if (!enter_far_call(ram, cpu, site, 0x002Au, 0x0026u))
        return PR_U1E_0928_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (sidecar release)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_u9e_list_release_0026_cpu(ram, size, &inner, limits, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_U9E_0026_TRANSFER)
        return PR_U1E_0928_TRANSFER;
    if (status == PR_U9E_0026_LIMIT)
        return PR_U1E_SERVICE_LIMIT;
    if (status != PR_U9E_0026_OK)
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, (uint16_t)(site + 5u));
}

static pr_u1e_0928_status release_sidecar(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                         const pr_u9e_0026_limits *limits,
                                         uint16_t site, uint8_t key)
{
    push_member_key(ram, cpu, key);
    return call_sidecar_release(ram, size, cpu, limits, site);
}

pr_u1e_0928_status pr_u1e_neutralize_poison_0751_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_0751_io *io)
{
    static const struct {
        uint16_t site;
        uint8_t key;
    } releases[] = {{0x07E4u, 0x37u}, {0x07FAu, 0x16u}, {0x0810u, 0x0Fu}};
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x0751u)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x118u, 0xFFFFu, 0x8000u);
    ram[frame(cpu, -0x106)] = 0u;
    ram[frame(cpu, -0x104)] = 0u;
    ram[frame(cpu, -0x105)] = 0x59u;
    status = find_sidecar(ram, size, cpu, io->sidecar_loopbacks, 0x0777u, 0x37u, 4u);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    /* The following CMP supersedes OR AL,AL's flags. */
    if ((uint8_t)cpu->ax != 0u)
        ram[frame(cpu, -0x106)] = 1u;
    if (equal_after_cmp(cpu, ram[frame(cpu, -0x106)], 0u)) {
        status = load_prompt(ram, size, cpu, 0x0797u, 0x072Eu, 0x117u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, io->host, io->context, 0x079Du, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
        status = load_prompt(ram, size, cpu, 0x07B6u, 0x073Fu, 0x118u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        cpu->ax = 0x03E8u;
        push_word(ram, cpu, cpu->ax);
        status = call_ui(ram, size, cpu, io->host, io->context, 0x07C0u, 0x00BFu);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
            ram[physical(cpu->ds, 0x681Fu)] = 1u;
            for (size_t i = 0u; i < sizeof(releases) / sizeof(releases[0]); ++i) {
                status = release_sidecar(ram, size, cpu, &io->release,
                                         releases[i].site, releases[i].key);
                if (status != PR_U1E_0928_RETURNED)
                    return status;
            }
            ram[physical(cpu->ds, 0x681Fu)] = 0u;
        }
    }
    return return_service(ram, cpu);
}

pr_u1e_0928_status pr_u1e_cure_blindness_0249_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_sidecar_service_io *io)
{
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x0249u)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x114u, 0xFFFFu, 0x8000u);
    ram[frame(cpu, -0x104)] = 0u;
    ram[frame(cpu, -0x105)] = 0x59u;
    status = find_sidecar(ram, size, cpu, io->sidecar_loopbacks, 0x026Au, 0x21u, 4u);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    /* OR AL,AL has the same stored flags as this comparison with zero. */
    if (equal_after_cmp(cpu, (uint8_t)cpu->ax, 0u)) {
        status = load_prompt(ram, size, cpu, 0x027Eu, 0x022Cu, 0x113u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, io->host, io->context, 0x0284u, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }
    if (!equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u))
        return return_service(ram, cpu);

    status = load_prompt(ram, size, cpu, 0x029Du, 0x023Au, 0x114u);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    cpu->ax = 0x03E8u;
    push_word(ram, cpu, cpu->ax);
    status = call_ui(ram, size, cpu, io->host, io->context, 0x02A7u, 0x00BFu);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
        status = release_sidecar(ram, size, cpu, &io->release, 0x02C6u, 0x21u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
    }
    return return_service(ram, cpu);
}

static void push_disease_key(uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    push_member(ram, cpu);
    cpu->di = ram[frame(cpu, -0x106)];
    (void)equal_after_cmp(cpu, 0u, 0u); /* XOR AH,AH supersedes any INC flags. */
    cpu->ax = ram[physical(cpu->ds, (uint16_t)(0x0113u + cpu->di))];
    push_word(ram, cpu, cpu->ax);
}

static pr_u1e_0928_status lookup_diseases(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                         const pr_u1e_02ed_io *io)
{
    for (size_t visit = 0u;; ++visit) {
        pr_u1e_0928_status status;

        if (visit == io->lookup_visits) {
            cpu->ip = visit == 0u ? 0x030Eu : 0x030Au;
            return PR_U1E_SERVICE_LIMIT;
        }
        if (visit != 0u)
            ++ram[frame(cpu, -0x106)];
        push_disease_key(ram, cpu);
        status = call_sidecar_lookup(ram, size, cpu, io->sidecars.sidecar_loopbacks, 0x0328u, 4u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        if ((uint8_t)cpu->ax != 0u)
            ram[frame(cpu, -0x107)] = 1u;
        /* CMP supersedes the lookup result's OR flags. */
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x106)], 6u))
            return PR_U1E_0928_RETURNED;
    }
}

static pr_u1e_0928_status release_diseases(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                          const pr_u1e_02ed_io *io)
{
    for (size_t visit = 0u;; ++visit) {
        pr_u1e_0928_status status;

        if (visit == io->release_visits) {
            cpu->ip = visit == 0u ? 0x0396u : 0x0392u;
            return PR_U1E_SERVICE_LIMIT;
        }
        if (visit != 0u)
            ++ram[frame(cpu, -0x106)];
        push_disease_key(ram, cpu);
        status = call_sidecar_release(ram, size, cpu, &io->sidecars.release, 0x03B1u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        if (equal_after_cmp(cpu, ram[frame(cpu, -0x106)], 6u))
            return PR_U1E_0928_RETURNED;
    }
}

pr_u1e_0928_status pr_u1e_cure_disease_02ed_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_02ed_io *io)
{
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x02EDu)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x118u, 0xFFFFu, 0x8000u);
    ram[frame(cpu, -0x107)] = 0u;
    ram[frame(cpu, -0x104)] = 0u;
    ram[frame(cpu, -0x105)] = 0x59u;
    ram[frame(cpu, -0x106)] = 1u;
    status = lookup_diseases(ram, size, cpu, io);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    if (equal_after_cmp(cpu, ram[frame(cpu, -0x107)], 0u)) {
        status = load_prompt(ram, size, cpu, 0x034Fu, 0x02CFu, 0x118u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, io->sidecars.host, io->sidecars.context, 0x0355u, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }
    if (!equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u))
        return return_service(ram, cpu);

    status = load_prompt(ram, size, cpu, 0x036Eu, 0x02E0u, 0x114u);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    cpu->ax = 0x03E8u;
    push_word(ram, cpu, cpu->ax);
    status = call_ui(ram, size, cpu, io->sidecars.host, io->sidecars.context, 0x0378u, 0x00BFu);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    if (equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u)) {
        ram[physical(cpu->ds, 0x681Fu)] = 1u;
        ram[frame(cpu, -0x106)] = 1u;
        status = release_diseases(ram, size, cpu, io);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[physical(cpu->ds, 0x681Fu)] = 0u;
    }
    return return_service(ram, cpu);
}

typedef struct {
    uint16_t literal, local, fee;
    uint16_t load_site, payment_site, roll_site, heal_site;
    uint8_t bonus;
} wound_treatment;

static void push_low_byte(uint8_t *ram, pr_system_leaf_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u1e_0928_status roll_treatment_dice(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                             unsigned calls, uint16_t site, uint8_t dice)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu inner;
    pr_u9e_entry8_compose_status status;

    push_low_byte(ram, cpu, dice);
    push_low_byte(ram, cpu, 8u);
    if (!enter_far_call(ram, cpu, site, 0x0048u, 0x0DE3u))
        return PR_U1E_0928_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_u9e_entry8_fullstate_compose_0de3(ram, size, &inner, calls);
    memcpy(cpu, &inner, sizeof inner);
    if (status == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        status == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U1E_0928_TRANSFER;
    if (status == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U1E_SERVICE_LIMIT;
    if (status != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U1E_0928_CALLEE_STOP;
    return expected_return(cpu, caller, (uint16_t)(site + 5u));
}

static void add_treatment_bonus(pr_system_leaf_cpu *cpu, uint8_t bonus)
{
    const uint16_t amount = (uint8_t)cpu->ax;

    /* XOR AH,AH clears CF before INC; ADD on this range also has no
     * carry or signed overflow. AF records a carry out of the low nibble. */
    cpu->ax = (uint16_t)(amount + bonus);
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    if (((amount ^ bonus ^ cpu->ax) & 0x0010u) != 0u)
        cpu->flags |= 0x0010u;
}

static pr_u1e_0928_status apply_treatment(uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
                                         const pr_u1e_0401_io *io, const wound_treatment *tier,
                                         uint8_t dice)
{
    pr_u1e_0928_status status;
    uint16_t caller;

    status = load_prompt(ram, size, cpu, tier->load_site, tier->literal, tier->local);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    cpu->ax = tier->fee;
    push_word(ram, cpu, cpu->ax);
    status = call_ui(ram, size, cpu, io->host, io->context, tier->payment_site, 0x00BFu);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    ram[frame(cpu, -2)] = (uint8_t)cpu->ax;
    if (!equal_after_cmp(cpu, ram[frame(cpu, -2)], 0x59u))
        return PR_U1E_0928_RETURNED;

    status = roll_treatment_dice(ram, size, cpu, io->roll_system_calls, tier->roll_site, dice);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    if (tier->bonus != 0u)
        add_treatment_bonus(cpu, tier->bonus);
    ram[frame(cpu, -1)] = (uint8_t)cpu->ax;
    push_member(ram, cpu);
    push_low_byte(ram, cpu, ram[frame(cpu, -1)]);
    push_low_byte(ram, cpu, 0u);
    caller = cpu->cs;
    if (!enter_far_call(ram, cpu, tier->heal_site, 0x0089u, 0u))
        return PR_U1E_0928_CODE;
    if (!io->host || io->host(io->context, tier->heal_site, ram, size, cpu))
        return PR_U1E_0928_CALLEE_STOP;
    status = expected_return(cpu, caller, (uint16_t)(tier->heal_site + 5u));
    if (status == PR_U1E_0928_RETURNED)
        ram[frame(cpu, -3)] = (uint8_t)cpu->ax;
    return status;
}

pr_u1e_0928_status pr_u1e_treat_wounds_0401_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_0401_io *io)
{
    static const wound_treatment tiers[] = {
        {0x03C6u, 0x15u, 100u, 0x0418u, 0x0422u, 0x0434u, 0x044Bu, 0u},
        {0x03D8u, 0x17u, 350u, 0x0464u, 0x046Eu, 0x0480u, 0x049Au, 1u},
        {0x03ECu, 0x18u, 600u, 0x04B2u, 0x04BCu, 0x04CEu, 0x04EAu, 3u},
    };
    uint8_t selector;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x0401u)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x18u); /* CMP supersedes the SUB flags. */
    selector = ram[frame(cpu, 6)];
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | selector);
    for (uint8_t tier = 1u; tier <= sizeof(tiers) / sizeof(tiers[0]); ++tier) {
        if (equal_after_cmp(cpu, selector, tier)) {
            pr_u1e_0928_status status = apply_treatment(ram, size, cpu, io, &tiers[tier - 1u], tier);
            if (status != PR_U1E_0928_RETURNED)
                return status;
            break;
        }
    }
    (void)return_service(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return PR_U1E_0928_RETURNED;
}

static size_t revival_member_field(const uint8_t *ram, pr_system_leaf_cpu *cpu,
                                   uint16_t offset)
{
    load_far(ram, cpu, frame(cpu, -0x10D));
    return field(cpu, offset);
}

static uint8_t revival_class_level(const uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    cpu->ax = ram[frame(cpu, -0x109)];
    load_far(ram, cpu, frame(cpu, -0x10D));
    cpu->di = (uint16_t)(cpu->di + cpu->ax);
    return ram[field(cpu, 0x96u)];
}

static void apply_revival_penalty(uint8_t *ram, pr_system_leaf_cpu *cpu)
{
    const size_t constitution = revival_member_field(ram, cpu, 0x14u);
    uint8_t hp, baseline, divisor, loss, con;

    if (ram[constitution] != 0u)
        --ram[constitution];
    hp = ram[revival_member_field(ram, cpu, 0x32u)];
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | hp);
    baseline = ram[revival_member_field(ram, cpu, 0xB1u)];
    if (hp > baseline) {
        cpu->dx = baseline;
        cpu->ax = (uint16_t)(hp - baseline);
        ram[frame(cpu, -0x107)] = (uint8_t)cpu->ax;
    } else {
        ram[frame(cpu, -0x107)] = 0u;
    }
    ram[frame(cpu, -0x108)] = 0u;
    con = ram[revival_member_field(ram, cpu, 0x14u)];
    (void)subtract_flags(cpu, con, 14u, 0xFFu, 0x80u);
    if (con < 14u)
        return;

    ram[frame(cpu, -0x109)] = 0u;
    for (;;) {
        uint8_t level = revival_class_level(ram, cpu);
        if (level != 0u && level < 0x80u) {
            if (ram[frame(cpu, -0x109)] == 2u) {
                uint32_t product;
                cpu->dx = revival_class_level(ram, cpu);
                con = ram[revival_member_field(ram, cpu, 0x14u)];
                product = (uint32_t)(uint16_t)(con - 14u) * cpu->dx;
                cpu->ax = (uint16_t)product;
                cpu->dx = (uint16_t)(product >> 16u);
                level = (uint8_t)cpu->ax;
            } else {
                con = ram[revival_member_field(ram, cpu, 0x14u)];
                level = revival_class_level(ram, cpu);
                cpu->ax = (con > 15u) ? (uint16_t)(2u * level) : level;
                level = (uint8_t)cpu->ax;
            }
            ram[frame(cpu, -0x108)] += level;
        }
        if (ram[frame(cpu, -0x109)] == 7u)
            break;
        ++ram[frame(cpu, -0x109)];
    }

    divisor = ram[frame(cpu, -0x108)];
    if (divisor != 0u) {
        loss = ram[frame(cpu, -0x107)];
        cpu->cx = divisor;
        cpu->ax = (uint16_t)(loss / divisor);
        cpu->dx = (uint16_t)(loss % divisor);
        ram[frame(cpu, -0x107)] = (uint8_t)cpu->ax;
    }

    con = ram[revival_member_field(ram, cpu, 0x14u)];
    if (con >= 17u) {
        uint8_t level = ram[revival_member_field(ram, cpu, 0x98u)];
        (void)subtract_flags(cpu, level, 0u, 0xFFu, 0x80u);
        if (level == 0u || level >= 0x80u)
            return;
    }
    loss = ram[frame(cpu, -0x107)];
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | loss);
    const size_t hp_field = revival_member_field(ram, cpu, 0x32u);
    ram[hp_field] = (uint8_t)subtract_flags(cpu, ram[hp_field], loss, 0xFFu, 0x80u);
}

pr_u1e_0928_status pr_u1e_raise_dead_0510_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu, const pr_u1e_0510_io *io)
{
    static const struct {
        uint16_t site;
        uint8_t key;
    } releases[] = {{0x05C1u, 0x20u}, {0x05D7u, 0x37u}};
    pr_u1e_0928_status status;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !io || cpu->ip != 0x0510u)
        return PR_U1E_0928_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 0x11Au); /* CMP supersedes the SUB flags. */
    cpu->ax = read_word(ram, physical(cpu->ds, 0x5D92u));
    cpu->dx = read_word(ram, physical(cpu->ds, 0x5D94u));
    write_word(ram, frame(cpu, -0x10D), cpu->ax);
    write_word(ram, frame(cpu, -0x10B), cpu->dx);
    ram[frame(cpu, -0x106)] = 0u;
    ram[frame(cpu, -0x104)] = 0u;
    ram[frame(cpu, -0x105)] = 0x59u;
    const uint8_t member_status = ram[revival_member_field(ram, cpu, 0x10Cu)];
    if (member_status == 6u || member_status == 1u)
        ram[frame(cpu, -0x106)] = 1u;

    if (equal_after_cmp(cpu, ram[frame(cpu, -0x106)], 0u)) {
        status = load_prompt(ram, size, cpu, 0x0564u, 0x04F8u, 0x11Au);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        status = call_ui(ram, size, cpu, io->host, io->context, 0x056Au, 0x0013u);
        if (status != PR_U1E_0928_RETURNED)
            return status;
        ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    }
    if (!equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u))
        return return_service(ram, cpu);

    status = load_prompt(ram, size, cpu, 0x0586u, 0x0505u, 0x118u);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    cpu->ax = 0x157Cu;
    push_word(ram, cpu, cpu->ax);
    status = call_ui(ram, size, cpu, io->host, io->context, 0x0590u, 0x00BFu);
    if (status != PR_U1E_0928_RETURNED)
        return status;
    ram[frame(cpu, -0x105)] = (uint8_t)cpu->ax;
    if (!equal_after_cmp(cpu, ram[frame(cpu, -0x105)], 0x59u) ||
        equal_after_cmp(cpu, ram[frame(cpu, -0x106)], 0u))
        return return_service(ram, cpu);

    ram[physical(cpu->ds, 0x681Fu)] = 1u;
    for (size_t i = 0u; i < sizeof(releases) / sizeof(releases[0]); ++i) {
        push_word(ram, cpu, read_word(ram, frame(cpu, -0x10B)));
        push_word(ram, cpu, read_word(ram, frame(cpu, -0x10D)));
        push_low_byte(ram, cpu, releases[i].key);
        status = call_sidecar_release(ram, size, cpu, &io->release, releases[i].site);
        if (status != PR_U1E_0928_RETURNED)
            return status;
    }
    ram[physical(cpu->ds, 0x681Fu)] = 0u;
    ram[revival_member_field(ram, cpu, 0x11Bu)] = 1u;
    ram[revival_member_field(ram, cpu, 0x10Cu)] = 0u;
    ram[revival_member_field(ram, cpu, 0x10Du)] = 1u;
    apply_revival_penalty(ram, cpu);
    return return_service(ram, cpu);
}
