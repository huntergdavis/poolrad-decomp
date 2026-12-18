#include "poolrad/recovered/overlay_u38_handler_19d9.h"
#include "u38_batch1_fixture.h"

enum { SP0 = 0x8000, DS0 = 0x3000, SS0 = 0xE000,
       REC_SEG = 0x4000, REC_OFF = 0x0200,
       OTHER_SEG = 0x5000, OTHER_OFF = 0x0300 };

typedef struct {
    unsigned mode;
    unsigned count;
    int abort;
    int transfer;
    pr_u38_19d9_target targets[4];
} fixture;

static pr_u38_101d_cpu setup(unsigned mode)
{
    pr_u38_101d_cpu cpu = u38b1_cpu(0x19D9u, SP0, DS0, SS0);
    /* Entry stack (before prologue): sp+0/2=ret, sp+4=arg0, sp+6=arg1, sp+8=arg2,
     * sp+10=arg3, sp+12=arg4. After prologue (push bp; mov bp,sp; sub sp,2):
     * bp=entry_sp, [bp+8]=arg1=other_off, [bp+A]=arg2=other_seg,
     * [bp+C]=arg3=rec_off, [bp+E]=arg4=rec_seg. */
    u38b1_put16(SS0, SP0 + 6u, OTHER_OFF);   /* [bp+0x8] other offset */
    u38b1_put16(SS0, SP0 + 8u, OTHER_SEG);   /* [bp+0xA] other segment */
    u38b1_put16(SS0, SP0 + 10u, REC_OFF);    /* [bp+0xC] record offset */
    u38b1_put16(SS0, SP0 + 12u, REC_SEG);    /* [bp+0xE] record segment */
    /* Seed distinct non-zero bytes around the two read offsets so a wrong
     * offset is detected. */
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x11Au)] = 0xA5u;
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x11Bu)] = mode == 0 ? 0x00u : 0x01u;
    u38b1_ram[u38b1_at(REC_SEG, REC_OFF + 0x11Cu)] = 0x5Au;
    u38b1_ram[u38b1_at(OTHER_SEG, OTHER_OFF + 0x02u)] = 0x3Cu;
    u38b1_ram[u38b1_at(OTHER_SEG, OTHER_OFF + 0x03u)] = 0x42u;
    u38b1_ram[u38b1_at(OTHER_SEG, OTHER_OFF + 0x04u)] = 0xC3u;
    u38b1_put16(0xF000u, 0x19F1u, 0x00B0u); /* 008E segment fixup */
    return cpu;
}

static uint16_t arg_bytes(pr_u38_19d9_target target)
{
    switch (target) {
    case PR_U38_19D9_PROBE_008E: return 4u;
    case PR_U38_19D9_GATED_APPEND_001F: return 10u;
    }
    return 0u;
}

static int call(void *context, pr_u38_19d9_target target,
                uint8_t *ram, size_t size, pr_u38_101d_cpu *cpu)
{
    fixture *f = context;
    U38B1_CHECK(ram == u38b1_ram && size == sizeof u38b1_ram);
    U38B1_CHECK(f->count < 4u);
    f->targets[f->count++] = target;
    if (f->abort) return 0;
    cpu->flags = 0x7202u;
    if (target == PR_U38_19D9_PROBE_008E) {
        /* Verify pushed argument: AX with record byte at +0x11B in AL.
         * Stack at far call entry (after lcall pushes CS:IP):
         *   sp+0: caller CS (pushed by lcall)
         *   sp+2: return IP (pushed by lcall)
         *   sp+4: pushed AX (argument) */
        uint16_t pushed_ax = u38b1_get16(cpu->ss, (uint16_t)(cpu->sp + 4u));
        uint8_t expected_rec_byte = (f->mode == 0) ? 0x00u : 0x01u;
        U38B1_CHECK((pushed_ax & 0xFFu) == expected_rec_byte);
        U38B1_CHECK((pushed_ax & 0xFF00u) == (cpu->ax & 0xFF00u)); /* AH preserved */
        cpu->ax = (cpu->ax & 0xFF00u) | expected_rec_byte;
    } else if (target == PR_U38_19D9_GATED_APPEND_001F) {
        /* Verify pushed arguments. The call_gated_append helper pushes a far
         * call frame (caller CS, return IP) on top of the 5 argument words.
         * Stack at callback entry (sp points to return IP):
         *   sp+0: return IP
         *   sp+2: caller CS
         *   sp+4: arg5 = 1 (pushed last)
         *   sp+6: arg4 = other_byte
         *   sp+8: arg3 = 0x4E (key)
         *   sp+10: arg2 = rec_off
         *   sp+12: arg1 = rec_seg (pushed first) */
        uint16_t pushed_rec_seg = u38b1_get16(cpu->ss, (uint16_t)(cpu->sp + 12u));
        uint16_t pushed_rec_off = u38b1_get16(cpu->ss, (uint16_t)(cpu->sp + 10u));
        uint16_t pushed_key = u38b1_get16(cpu->ss, (uint16_t)(cpu->sp + 8u));
        uint16_t pushed_other_byte = u38b1_get16(cpu->ss, (uint16_t)(cpu->sp + 6u));
        uint16_t pushed_one = u38b1_get16(cpu->ss, (uint16_t)(cpu->sp + 4u));
        U38B1_CHECK(pushed_rec_seg == REC_SEG);
        U38B1_CHECK(pushed_rec_off == REC_OFF);
        U38B1_CHECK((pushed_key & 0xFFu) == 0x4Eu);  /* key in AL, AH preserved */
        U38B1_CHECK((pushed_other_byte & 0xFFu) == 0x42u);
        U38B1_CHECK(pushed_one == 0x0001u);
        cpu->ax = (cpu->ax & 0xFF00u) | 0x5Au;  /* arbitrary non-zero return */
    }
    u38b1_return(cpu, arg_bytes(target));
    if (f->transfer) cpu->ip = 0x0123u;
    return 1;
}

static void sequence(const fixture *f, const pr_u38_19d9_target *expected,
                     unsigned count)
{
    U38B1_CHECK(f->count == count);
    for (unsigned i = 0; i < count; ++i)
        U38B1_CHECK(f->targets[i] == expected[i]);
}

int main(void)
{
    static const pr_u38_19d9_target probe_only[] = {PR_U38_19D9_PROBE_008E};
    static const pr_u38_19d9_target full[] = {PR_U38_19D9_PROBE_008E,
                                              PR_U38_19D9_GATED_APPEND_001F};

    for (unsigned mode = 0; mode < 2u; ++mode) {
        fixture f = {.mode = mode};
        pr_u38_101d_cpu cpu = setup(mode);
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_19D9_OK);
        u38b1_returned(&cpu, SP0);
        if (mode == 0) sequence(&f, full, 2u);
        else sequence(&f, probe_only, 1u);
    }

    {
        fixture f = {.abort = 1};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_19D9_CALL_ABORT);
        U38B1_CHECK(f.count == 1u);
    }
    {
        fixture f = {.transfer = 1};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_19D9_TRANSFER);
        U38B1_CHECK(cpu.ip == 0x0123u);
    }
    {
        fixture f = {0};
        pr_u38_101d_cpu cpu = setup(0);
        U38B1_CHECK(pr_u38_handler_19d9(NULL, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_19D9_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram - 1u, &cpu,
                                        call, &f) == PR_U38_19D9_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram, NULL,
                                        call, &f) == PR_U38_19D9_ARGUMENT);
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        NULL, &f) == PR_U38_19D9_ARGUMENT);
        cpu.ip = 0u;
        U38B1_CHECK(pr_u38_handler_19d9(u38b1_ram, sizeof u38b1_ram, &cpu,
                                        call, &f) == PR_U38_19D9_ARGUMENT);
    }

    puts("U38 +19D9: two routes, abort, transfer, and argument checks passed");
    return 0;
}