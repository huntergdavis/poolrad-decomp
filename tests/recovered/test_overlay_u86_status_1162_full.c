/* Minimal compile-gate smoke test for the U86 +1162 full-state model. */
#include "poolrad/recovered/overlay_u86_status_1162_full.h"

#include <stdio.h>
#include <string.h>

#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "check failed at line %d: %s\n", __LINE__, #expr); \
    return 1; \
} } while (0)

static uint8_t ram[PR_U86_1162_FULL_RAM_SIZE];

static size_t phys(uint16_t seg, uint16_t off) { return (((size_t)seg << 4) + off) & (PR_U86_1162_FULL_RAM_SIZE - 1u); }
static void put16(uint16_t seg, uint16_t off, uint16_t v) { ram[phys(seg, off)] = (uint8_t)v; ram[phys(seg, (uint16_t)(off + 1u))] = (uint8_t)(v >> 8); }
static uint16_t get16(uint16_t seg, uint16_t off) { return (uint16_t)(ram[phys(seg, off)] | (ram[phys(seg, (uint16_t)(off + 1u))] << 8)); }

typedef struct {
    int n, abort_at, redirect;
    pr_u86_1162_full_call call[2];
    uint16_t cs[2], ip[2], sp[2], w[2][6];
} hooks_t;

static int hook(void *c, uint8_t *r, size_t size, pr_u86_1162_full_cpu *cpu, pr_u86_1162_full_call call)
{
    hooks_t *h = c; int i;
    (void)r; (void)size;
    if (h->n < 2) {
        h->call[h->n] = call; h->cs[h->n] = cpu->cs; h->ip[h->n] = cpu->ip; h->sp[h->n] = cpu->sp;
        for (i = 0; i < 6; i++) h->w[h->n][i] = get16(cpu->ss, (uint16_t)(cpu->sp + 2 * i));
    }
    h->n++;
    if (h->abort_at == h->n) return 0;
    if (h->redirect) put16(cpu->ss, cpu->sp, 0x9999u);
    if (call == PR_U86_1162_FULL_0B0B) {          /* the lcall callee's own retf 4 */
        cpu->ip = get16(cpu->ss, cpu->sp);
        cpu->cs = get16(cpu->ss, (uint16_t)(cpu->sp + 2u));
        cpu->sp = (uint16_t)(cpu->sp + 8u);   /* retf 4: return frame + 4 */
    }
    return 1;
}

static void setup(pr_u86_1162_full_cpu *cpu, hooks_t *h)
{
    memset(ram, 0, sizeof ram); memset(h, 0, sizeof *h); memset(cpu, 0, sizeof *cpu);
    put16(0xE000u, 0x8000u, 0x1234u); put16(0xE000u, 0x8002u, 0xD000u);
    ram[phys(0x3000u, 0x681Bu)] = 0x5Au;
    cpu->ax = 0xAAAAu; cpu->bp = 0x7777u; cpu->sp = 0x8000u; cpu->cs = 0x6000u;
    put16(cpu->cs, 0x1183u, 0x0B0Bu); put16(cpu->cs, 0x1185u, 0x0AF8u);
    put16(cpu->cs, 0x1189u, 0xF738u);
    cpu->ds = 0x3000u; cpu->es = 0x1111u; cpu->ss = 0xE000u; cpu->flags = 0x0002u;
}

int main(void)
{
    pr_u86_1162_full_cpu cpu; hooks_t h;
    setup(&cpu, &h);
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_OK && h.n == 2);
    /* the string load: raw lcall frame, then CS:1150 and SS:[bp-0x12] */
    CHECK(h.call[0] == PR_U86_1162_FULL_0B0B && h.cs[0] == 0x0AF8u && h.ip[0] == 0x0B0Bu && h.sp[0] == 0x7FD6u);
    CHECK(h.w[0][0] == 0x1187u && h.w[0][1] == 0x6000u && h.w[0][2] == 0x1150u && h.w[0][3] == 0x6000u && h.w[0][4] == 0x7FECu && h.w[0][5] == 0xE000u);
    /* the local routine: return +118B, CS, the kept string pointer, then the four zero bytes and DS:[0x681B] (AH carried) */
    CHECK(h.call[1] == PR_U86_1162_FULL_08C3 && h.cs[1] == 0x6000u && h.ip[1] == 0x08C3u && h.sp[1] == 0x7FDAu);
    CHECK(h.w[1][0] == 0x118Bu && h.w[1][1] == 0x6000u && h.w[1][2] == 0x7FECu && h.w[1][3] == 0xE000u && h.w[1][4] == 0xAA00u && h.w[1][5] == 0xAA00u);
    CHECK(get16(0xE000u, 0x7FEAu) == 0xAA5Au && get16(0xE000u, 0x7FE8u) == 0xAA00u);
    CHECK(cpu.ip == 0x1234u && cpu.cs == 0xD000u && cpu.sp == 0x8004u && cpu.bp == 0x7777u);
    CHECK(cpu.ax == 0xAA00u && cpu.di == 0x1150u && cpu.es == 0x1111u && cpu.flags == 0x0002u);
    setup(&cpu, &h);
    put16(cpu.cs, 0x1183u, 0x0B2Bu); put16(cpu.cs, 0x1185u, 0x131Cu);
    put16(cpu.cs, 0x1189u, 0x0100u);
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_OK);
    CHECK(h.cs[0] == 0x131Cu && h.ip[0] == 0x0B2Bu && h.w[0][0] == 0x1187u);
    CHECK(h.cs[1] == 0x6000u && h.ip[1] == 0x128Bu && h.w[1][0] == 0x118Bu);
    CHECK(cpu.cs == 0xD000u && cpu.ip == 0x1234u && cpu.sp == 0x8004u);
    /* Odd stack with SS=CS aliases both call operands. */
    setup(&cpu, &h);
    cpu.ss = cpu.cs;
    cpu.sp = 0x11ADu;
    put16(cpu.ss, 0x11ADu, 0x1234u);
    put16(cpu.ss, 0x11AFu, 0xD000u);
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_OK);
    CHECK(h.cs[0] == 0x0AF8u && h.ip[0] == 0x0B0Bu && h.w[0][0] == 0x1187u);
    CHECK(h.cs[1] == 0x6000u && h.ip[1] == 0x718Bu && h.w[1][0] == 0x118Bu);
    CHECK(cpu.cs == 0xD000u && cpu.ip == 0x1234u && cpu.sp == 0x11B1u);
    /* aborts and foreign returns */
    setup(&cpu, &h); h.abort_at = 1;
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_CALL_ABORT && cpu.cs == 0x0AF8u && cpu.ip == 0x0B0Bu && cpu.sp == 0x7FD6u);
    setup(&cpu, &h); h.abort_at = 2;
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_CALL_ABORT && cpu.ip == 0x08C3u && cpu.sp == 0x7FDAu);
    setup(&cpu, &h); h.redirect = 1;
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_TRANSFER && cpu.ip == 0x9999u);
    CHECK(pr_u86_status_1162_full(NULL, sizeof ram, &cpu, hook, &h) == PR_U86_1162_FULL_ARGUMENT);
    CHECK(pr_u86_status_1162_full(ram, sizeof ram - 1u, &cpu, hook, &h) == PR_U86_1162_FULL_ARGUMENT);
    CHECK(pr_u86_status_1162_full(ram, sizeof ram, &cpu, NULL, &h) == PR_U86_1162_FULL_ARGUMENT);
    puts("overlay_u86_status_1162_full: ok");
    return 0;
}
