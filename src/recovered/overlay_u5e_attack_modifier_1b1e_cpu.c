/* GAME.OVR U5E [1B1E,1BD8); docs/re/U5E_ATTACK_MODIFIER_1B1E_CPU.md. */
#include "poolrad/recovered/overlay_u5e_attack_modifier_1b1e_cpu.h"

#define MASK (PR_RES_2E03_RAM_SIZE - 1u)

typedef struct {
    uint8_t *ram;
    pr_res_2e03_cpu *cpu;
} attack_frame;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static size_t local(const pr_res_2e03_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static void load_far(attack_frame *frame, uint16_t segment, uint16_t offset)
{
    frame->cpu->di = word_at(frame->ram, physical(segment, offset));
    frame->cpu->es = word_at(frame->ram, physical(segment, (uint16_t)(offset + 2u)));
}

static void load_argument(attack_frame *frame, unsigned offset)
{
    load_far(frame, frame->cpu->ss, (uint16_t)(frame->cpu->bp + offset));
}

static uint16_t subtract_flags(pr_res_2e03_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (left < right) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static uint16_t sign_extend(uint8_t value)
{
    return (uint16_t)(value | ((value & 0x80u) != 0u ? 0xFF00u : 0u));
}

static void push_word(attack_frame *frame, uint16_t value)
{
    pr_res_2e03_cpu *cpu = frame->cpu;
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    frame->ram[at] = (uint8_t)value;
    frame->ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(attack_frame *frame)
{
    pr_res_2e03_cpu *cpu = frame->cpu;
    const uint16_t value = word_at(frame->ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_pointer(attack_frame *frame, int offset)
{
    push_word(frame, word_at(frame->ram, local(frame->cpu, offset + 2)));
    push_word(frame, word_at(frame->ram, local(frame->cpu, offset)));
}

static int enter_far(attack_frame *frame, uint16_t site, uint16_t target)
{
    pr_res_2e03_cpu *cpu = frame->cpu;
    const uint8_t *ram = frame->ram;
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != target)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(frame, cpu->cs);
    push_word(frame, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = target;
    return 1;
}

static int set_linked_threshold(attack_frame *frame)
{
    pr_res_2e03_cpu *cpu = frame->cpu;
    uint8_t table;

    load_argument(frame, 14u);
    load_far(frame, cpu->es, (uint16_t)(cpu->di + 0xCCu));
    cpu->di = (uint16_t)(frame->ram[physical(cpu->es, (uint16_t)(cpu->di + 0x2Eu))] << 4u);
    table = frame->ram[physical(cpu->ds, (uint16_t)(cpu->di + 0x558Eu))];

    /* The resident result can alias the index and change the table slot.
     * XOR AH clears CF, DEC preserves it, and CWD supplies the high word. */
    cpu->ax = subtract_flags(cpu, table, 1u, 0xFFFFu, 0x8000u);
    cpu->flags &= (uint16_t)~0x0001u;
    cpu->dx = (cpu->ax & 0x8000u) != 0u ? 0xFFFFu : 0u;
    cpu->cx = 3u;
    if (cpu->dx >= cpu->cx) {
        cpu->ip = 0x1B66u;
        return 0;
    }

    /* On success only the quotient byte survives the next AX/DX/FLAGS
     * assignments. A nonzero table byte makes the high word zero. */
    frame->ram[local(cpu, -1)] = (uint8_t)(cpu->ax / cpu->cx);
    return 1;
}

static void increase_attack(attack_frame *frame, unsigned amount)
{
    pr_res_2e03_cpu *cpu = frame->cpu;
    uint8_t value;

    cpu->dx = sign_extend(frame->ram[local(cpu, -1)]);
    cpu->ax = (uint16_t)(sign_extend(frame->ram[local(cpu, -2)]) - cpu->dx);
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    if (cpu->ax == 0u || (cpu->ax & 0x8000u) != 0u)
        return;

    frame->ram[local(cpu, -2)] = (uint8_t)cpu->ax;
    load_argument(frame, 6u);
    value = frame->ram[physical(cpu->es, cpu->di)];
    cpu->ax = (uint16_t)(value + amount);

    /* XOR AH clears CF before the two INCs. Both the final INC and ADD
     * have word SZP and no word overflow here. AF reflects the last op. */
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
    if ((amount == 2u && (value & 0x0Fu) == 0x0Eu) ||
        (amount == 3u && (value & 0x0Fu) >= 0x0Du))
        cpu->flags |= 0x0010u;
    load_argument(frame, 6u);
    frame->ram[physical(cpu->es, cpu->di)] = (uint8_t)cpu->ax;
}

pr_u5e_1b1e_status pr_u5e_attack_modifier_1b1e_cpu(
    uint8_t *ram, size_t size, pr_res_2e03_cpu *cpu,
    pr_u5e_1b1e_roll roll, void *context)
{
    attack_frame frame = {ram, cpu};
    uint16_t caller;
    pr_res_2e03_status status;

    if (!ram || size != PR_RES_2E03_RAM_SIZE || !cpu || cpu->ip != 0x1B1Eu)
        return PR_U5E_1B1E_ARGUMENT;

    caller = cpu->cs;
    push_word(&frame, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    push_pointer(&frame, 14);
    push_pointer(&frame, 10);
    if (!enter_far(&frame, 0x1B30u, 0x255Bu))
        return PR_U5E_1B1E_CODE;
    if (!roll || roll(context, ram, size, cpu))
        return PR_U5E_1B1E_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1B35u)
        return PR_U5E_1B1E_TRANSFER;
    ram[local(cpu, -2)] = (uint8_t)cpu->ax;

    push_pointer(&frame, 14);
    if (!enter_far(&frame, 0x1B3Eu, 0x2E03u))
        return PR_U5E_1B1E_CODE;
    status = pr_res_00ba_link_check_2e03_cpu(ram, size, cpu);
    if (status == PR_RES_2E03_TRANSFER)
        return PR_U5E_1B1E_TRANSFER;
    if (status != PR_RES_2E03_RETURNED)
        return PR_U5E_1B1E_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1B43u)
        return PR_U5E_1B1E_TRANSFER;

    if ((uint8_t)cpu->ax != 0u) {
        if (!set_linked_threshold(&frame))
            return PR_U5E_1B1E_DIVIDE_ERROR;
    } else {
        ram[local(cpu, -1)] = ram[local(cpu, -2)];
    }
    increase_attack(&frame, 2u);
    increase_attack(&frame, 3u);

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(&frame);
    cpu->ip = pop_word(&frame);
    cpu->cs = pop_word(&frame);
    cpu->sp = (uint16_t)(cpu->sp + 12u);
    return PR_U5E_1B1E_RETURNED;
}
