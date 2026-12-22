/* Contract of the routines written on dos16.h: argument checks, a normal return,
 * a refused outside call and an outside call that comes back elsewhere. Needs no
 * game files. What the routines compute is checked by check_dos16_handlers.py. */
#include "poolrad/recovered/dos16_handlers.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    const char *name;
    pr_dos16_handler *run;
    uint16_t entry, argument_bytes;
    unsigned calls;                    /* outside calls when RAM is 0 and every callee returns AL = 1 */
} row;

static const row rows[] = {
    {"OVL_0038_0775", pr_ovl_0038_0775, 0x0775, 10, 4},
    {"OVL_0038_0B1B", pr_ovl_0038_0b1b, 0x0B1B, 10, 2},
    {"OVL_0038_0C4B", pr_ovl_0038_0c4b, 0x0C4B, 10, 2},
    {"OVL_0033_1244", pr_ovl_0033_1244, 0x1244, 0, 6},
    {"OVL_0038_09C0", pr_ovl_0038_09c0, 0x09C0, 10, 1},
    {"OVL_0038_10DE", pr_ovl_0038_10de, 0x10DE, 10, 2},
    {"OVL_009E_0C4F", pr_ovl_009e_0c4f, 0x0C4F, 6, 1},
    {"OVL_009E_0D63", pr_ovl_009e_0d63, 0x0D63, 8, 1},
    {"OVL_03C6_00E3", pr_ovl_03c6_00e3, 0x00E3, 0, 0},
    {"OVL_001C_0BD1", pr_ovl_001c_0bd1, 0x0BD1, 0, 10},
    {"OVL_007D_0B0A", pr_ovl_007d_0b0a, 0x0B0A, 0, 0},
    {"OVL_009E_0CB7", pr_ovl_009e_0cb7, 0x0CB7, 10, 2},
    {"OVL_03C6_0AF8", pr_ovl_03c6_0af8, 0x0AF8, 10, 5},
};

/* Argument bytes that each outside routine removes. */
static const struct { uint16_t seg, off, bytes; } callees[] = {
    {0x00BA, 0x2199, 10}, {0x0AF8, 0x0B0B, 4}, {0x0000, 0x0058, 10}, {0x00B0, 0x002A, 10}, {0x00BA, 0x16EC, 12},
    {0x0000, 0x052B, 6}, {0x0000, 0x071A, 6}, {0x0000, 0x0925, 8}, {0x0000, 0x0996, 8}, {0x0000, 0x09E7, 8},
    {0x0000, 0x0BE7, 4}, {0x0000, 0x0C0F, 4}, {0x0000, 0x0C5F, 4}, {0x0000, 0x0FD2, 4}, {0x002B, 0x0025, 2},
    {0x002B, 0x002A, 2}, {0x002B, 0x002F, 0}, {0x002B, 0x0034, 2}, {0x007C, 0x0057, 4}, {0x03E9, 0x0039, 10},
    {0x0464, 0x1B52, 0}, {0x0AF8, 0x0B98, 4}, {0x0AF8, 0x1366, 12},
    {0x0000, 0x0000, 2}, {0x0000, 0x001F, 10}, {0x0000, 0x02FA, 6}, {0x0000, 0x0810, 0}, {0x0000, 0x0DE3, 4},
    {0x0000, 0x11B4, 0}, {0x00B0, 0x0048, 4}, {0x00B0, 0x0052, 12}, {0x03E9, 0x0025, 8}, {0x0464, 0x2A0D, 4},
    {0x0AF8, 0x023F, 2},
};

typedef struct { unsigned calls, refuse, misreturn; pr_dos16_cpu at_call; } host;
static uint8_t ram[PR_DOS16_RAM_SIZE], snapshot[PR_DOS16_RAM_SIZE];
static unsigned checks, failures;

static void expect(int ok, const char *name, const char *what)
{
    ++checks;
    if (!ok) {
        ++failures;
        printf("FAIL %s: %s\n", name, what);
    }
}
static uint16_t word(uint16_t seg, uint16_t off)
{
    size_t at = ((size_t)seg << 4) + off;
    return (uint16_t)(ram[at] | ram[at + 1u] << 8);
}
static int outside(void *context, uint16_t seg, uint16_t off, uint8_t *memory, pr_dos16_cpu *cpu)
{
    host *h = context;
    ++h->calls;
    if (h->calls == h->refuse) {
        h->at_call = *cpu;
        memcpy(snapshot, memory, sizeof snapshot);
        return 0;
    }
    for (size_t i = 0; i < sizeof callees / sizeof *callees; ++i) {
        if (callees[i].seg != seg || callees[i].off != off)
            continue;
        cpu->ip = word(cpu->ss, cpu->sp);
        cpu->cs = word(cpu->ss, (uint16_t)(cpu->sp + 2u));
        cpu->sp = (uint16_t)(cpu->sp + 4u + callees[i].bytes);
        cpu->ax = 1u;
        if (h->calls == h->misreturn) {
            cpu->ip ^= 1u;
            h->at_call = *cpu;
            memcpy(snapshot, memory, sizeof snapshot);
        }
        return 1;
    }
    expect(0, "stub", "unknown callee");
    return 0;
}
static pr_dos16_cpu start(const row *r)
{
    pr_dos16_cpu cpu = {0};
    memset(ram, 0, sizeof ram);
    cpu.cs = 0xF000u; cpu.ip = r->entry; cpu.ds = 0x3000u; cpu.ss = 0xE000u; cpu.sp = 0x8000u; cpu.bp = 0x4321u; cpu.flags = 2u;
    ram[0xE8000] = 0x78u; ram[0xE8001] = 0x56u;   /* return IP */
    ram[0xE8002] = 0x34u; ram[0xE8003] = 0x12u;   /* return CS */
    ram[0xE800B] = 0x40u;                         /* far pointers 4000:0000 and 5000:0000 */
    ram[0xE800F] = 0x50u;
    return cpu;
}

int main(void)
{
    for (size_t i = 0; i < sizeof rows / sizeof *rows; ++i) {
        const row *r = &rows[i];
        host h = {0};
        pr_dos16_cpu cpu = start(r), before = cpu;
        expect(r->run(NULL, sizeof ram, &cpu, outside, &h) == PR_DOS16_ARGUMENT, r->name, "null RAM");
        expect(r->run(ram, sizeof ram - 1u, &cpu, outside, &h) == PR_DOS16_ARGUMENT, r->name, "RAM size");
        expect(r->run(ram, sizeof ram, NULL, outside, &h) == PR_DOS16_ARGUMENT, r->name, "null CPU");
        expect(r->run(ram, sizeof ram, &cpu, NULL, &h) == PR_DOS16_ARGUMENT, r->name, "null callback");
        ++cpu.ip;
        expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_ARGUMENT, r->name, "entry IP");
        --cpu.ip;
        expect(!memcmp(&cpu, &before, sizeof cpu) && h.calls == 0u, r->name, "argument errors change nothing");

        expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_OK, r->name, "normal status");
        expect(cpu.ip == 0x5678u && cpu.cs == 0x1234u && cpu.bp == 0x4321u &&
               cpu.sp == (uint16_t)(0x8004u + r->argument_bytes), r->name, "normal return");
        expect(h.calls == r->calls, r->name, "number of outside calls");

        for (unsigned k = 1; k <= r->calls; ++k) {
            memset(&h, 0, sizeof h);
            h.refuse = k;
            cpu = start(r);
            expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_CALL_ABORT, r->name, "refused call status");
            expect(h.calls == k && !memcmp(&cpu, &h.at_call, sizeof cpu) && !memcmp(ram, snapshot, sizeof ram), r->name, "refused call state");
            memset(&h, 0, sizeof h);
            h.misreturn = k;
            cpu = start(r);
            expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_TRANSFER, r->name, "transfer status");
            expect(h.calls == k && !memcmp(&cpu, &h.at_call, sizeof cpu) && !memcmp(ram, snapshot, sizeof ram), r->name, "transfer state");
        }
    }
    printf("dos16 handlers: %u checks, %u failed\n", checks, failures);
    return failures != 0u;
}
