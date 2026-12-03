#include "poolrad/recovered/overlay_u38_handler_1168_cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(expr) do {                                                        \
    if (!(expr)) {                                                              \
        fprintf(stderr, "U38 +1168 line %d: %s\n", __LINE__, #expr);               \
        exit(1);                                                                \
    }                                                                           \
} while (0)

enum {
    OV = 0x2000, DS0 = 0x1000, SS0 = 0x3000, SP0 = 0x8000,
    A = 0x4000, B = 0x5000, STUB = 0x6000, HEAP = 0x7000,
    U9E = 0x8000, SYS = 0x9000, RES = 0x4100, RECORD = 0x0100,
    OLD = 0x0400
};
static uint8_t ram[PR_U38_001F_RAM_SIZE];

static size_t at(uint16_t seg, uint16_t off)
{
    return ((size_t)seg << 4u) + off;
}

static void put16(uint16_t seg, uint16_t off, uint16_t value)
{
    size_t p = at(seg, off);
    ram[p] = (uint8_t)value;
    ram[p + 1u] = (uint8_t)(value >> 8u);
}

static uint16_t word(uint16_t seg, uint16_t off)
{
    size_t p = at(seg, off);
    return (uint16_t)(ram[p] | ((uint16_t)ram[p + 1u] << 8u));
}

static pr_u38_001f_cpu setup(uint8_t gate, uint8_t field, int found)
{
    const pr_u38_001f_cpu cpu = {
        .ax = 0xA534u, .bp = 0x7777u, .sp = SP0, .cs = OV, .ip = 0x1168u,
        .ds = DS0, .ss = SS0, .flags = 0x0202u
    };

    memset(ram, 0, sizeof ram);
    put16(OV, 0x11ADu, STUB);
    put16(OV, 0x11C1u, RES);
    put16(OV, 0x11D6u, RES);
    put16(OV, 0x11F1u, STUB);
    ram[at(OV, 0x004Au)] = 0x9Au;
    put16(OV, 0x004Bu, 0x0052u);
    put16(OV, 0x004Du, STUB);
    ram[at(STUB, 0x0052u)] = 0xEAu;
    put16(STUB, 0x0053u, 0x0E52u);
    put16(STUB, 0x0055u, U9E);
    ram[at(U9E, 0x0E5Cu)] = 0x9Au;
    put16(U9E, 0x0E5Du, 0x023Fu);
    put16(U9E, 0x0E5Fu, SYS);
    put16(DS0, 0x4406u, HEAP);
    put16(DS0, 0x440Au, HEAP + 0x100u);
    put16(DS0, 0x440Eu, HEAP);
    put16(DS0, 0x4414u, 0x00A9u);
    put16(DS0, 0x4416u, SYS);

    ram[at(DS0, 0x681Fu)] = gate;
    ram[at(DS0, 0x6819u)] = 0xFFu;
    ram[at(DS0, 0x49F3u)] = 0xFFu;
    ram[at(A, RECORD + 3u)] = 0x67u;
    ram[at(B, RECORD + 0x011Bu)] = field;
    if (found) {
        put16(B, RECORD + 0x7Fu, OLD);
        put16(B, RECORD + 0x81u, B);
        ram[at(B, OLD)] = 0x1Fu;
    }

    put16(SS0, SP0, 0x0100u);
    put16(SS0, SP0 + 2u, 0x9FE0u);
    put16(SS0, SP0 + 4u, 0xABCDu);
    put16(SS0, SP0 + 6u, RECORD);
    put16(SS0, SP0 + 8u, A);
    put16(SS0, SP0 + 10u, RECORD);
    put16(SS0, SP0 + 12u, B);
    return cpu;
}

typedef struct { unsigned calls; uint8_t mode; int transfer; } host;

static int call(void *context, pr_u38_1168_target target,
                uint8_t *memory, size_t size, pr_u38_001f_cpu *cpu)
{
    host *h = context;
    uint16_t sp = cpu->sp;
    CHECK(memory == ram && size == sizeof ram);
    CHECK(cpu->ss == SS0 && word(SS0, sp + 2u) == OV);
    if (target == PR_U38_1168_EFFECT_1344) {
        CHECK(h->calls == 0u && cpu->cs == STUB && cpu->ip == 0x007Fu);
        CHECK(word(SS0, sp) == 0x11AFu && word(SS0, sp + 4u) == 0u);
        CHECK(word(SS0, sp + 6u) == 0u && word(SS0, sp + 8u) == 1u);
        CHECK(word(SS0, sp + 10u) == RECORD && word(SS0, sp + 12u) == B);
        CHECK(ram[at(DS0, 0x6819u)] == 0u);
        ram[at(DS0, 0x49F3u)] = h->mode;
        put16(DS0, 0x5D92u, 0x5678u);
        put16(DS0, 0x5D94u, 0x1234u);
        cpu->sp += 14u;
    } else {
        CHECK(target == PR_U38_1168_LOAD_PIECES_0767 && h->calls == 1u);
        CHECK(cpu->cs == RES && cpu->ip == 0x0767u);
        CHECK(word(SS0, sp) == 0x11C3u && word(SS0, sp + 4u) == 0x5678u);
        CHECK(word(SS0, sp + 6u) == 0x1234u);
        cpu->sp += 8u;
    }
    ++h->calls;
    cpu->cs = OV;
    cpu->ip = h->transfer ? 0x0123u : word(SS0, sp);
    return 0;
}

static void returned(const pr_u38_001f_cpu *cpu)
{
    CHECK(cpu->cs == 0x9FE0u && cpu->ip == 0x0100u &&
          cpu->sp == SP0 + 14u && cpu->bp == 0x7777u);
}

static void appended_gate_node(void)
{
    CHECK(ram[at(HEAP, 0)] == 0x2Cu && word(HEAP, 1) == 0x000Au);
    CHECK(ram[at(HEAP, 3)] == 0x67u && ram[at(HEAP, 4)] == 1u);
}

int main(void)
{
    host h = {0u, 5u, 0};
    pr_u38_1168_io io = {64u, 64u, 64u, &h, call};
    pr_u38_001f_cpu c;

    c = setup(1u, 255u, 0);
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_RETURNED);
    CHECK(h.calls == 0u && word(DS0, 0x440Eu) == HEAP && (c.flags & 0x08D5u) == 0x0044u);
    returned(&c);

    c = setup(0u, 1u, 1);
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_RETURNED);
    CHECK(h.calls == 0u && word(B, OLD + 7u) == HEAP && word(HEAP, 7u) == 0u);
    CHECK((uint8_t)c.ax == 1u && (c.flags & 0x08D5u) == 0u);
    appended_gate_node();
    returned(&c);

    c = setup(0u, 0u, 0);
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_RETURNED);
    CHECK(h.calls == 0u && at(word(HEAP, 7u), word(HEAP, 5u)) == at(HEAP, 0x10u));
    CHECK(ram[at(HEAP, 0x10u)] == 0x1Fu && word(HEAP, 0x11u) == 0u);
    CHECK(ram[at(HEAP, 0x13u)] == 0xFFu && ram[at(HEAP, 0x14u)] == 0u);
    appended_gate_node();
    returned(&c);

    c = setup(0u, 2u, 0);
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_RETURNED);
    CHECK(h.calls == 1u && (c.flags & 0x08D5u) == 0x0044u);
    returned(&c);

    h = (host){0u, 4u, 0};
    c = setup(0u, 2u, 0);
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_RETURNED);
    CHECK(h.calls == 2u);
    returned(&c);

    h = (host){0u, 4u, 1};
    c = setup(0u, 2u, 0);
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_TRANSFER);
    CHECK(h.calls == 1u && c.cs == OV && c.ip == 0x0123u);
    c = setup(0u, 2u, 0);
    io.call = NULL;
    CHECK(pr_u38_handler_1168_cpu(ram, sizeof ram, &c, &io) == PR_U38_1168_CALLEE_STOP);
    CHECK(c.cs == STUB && c.ip == 0x007Fu && word(c.ss, c.sp) == 0x11AFu);
    puts("U38 +1168: five return routes and two explicit stops passed");
    return 0;
}
