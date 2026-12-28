/* Test RES_08AE_160B jump-table default branch: an unknown target word (1613h)
 * at DS:0221h must return PR_DOS16_TRANSFER with no register, flag, or memory
 * change in the default branch; the unchanged START.EXE table returns PR_DOS16_OK. */
#include "poolrad/recovered/dos16_handlers.h"
#include <stdio.h>
#include <string.h>

enum {
    TEST_DS = 0x3000u,
    TEST_SS = 0xE000u,
    TEST_SP = 0x8000u,
    TEST_CS = 0xF000u,
    TEST_ENTRY = 0x160Bu,
    TEST_RET_IP = 0x5678u,
    TEST_RET_CS = 0x1234u,
    TEST_SI = 0x022Du,
    TEST_STREAM = 0x1000u,
    TEST_JTAB = 0x0221u,
    TEST_SAVED_SI = 0x0201u
};

static uint8_t ram[PR_DOS16_RAM_SIZE];
static uint8_t ram_before[PR_DOS16_RAM_SIZE];

static size_t flat(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & (PR_DOS16_RAM_SIZE - 1u);
}

static uint16_t rd16_at(uint16_t seg, uint16_t off)
{
    return (uint16_t)(ram[flat(seg, off)] | (uint16_t)ram[flat(seg, (uint16_t)(off + 1u))] << 8);
}

static void wr16_at(uint16_t seg, uint16_t off, uint16_t v)
{
    ram[flat(seg, off)] = (uint8_t)v;
    ram[flat(seg, (uint16_t)(off + 1u))] = (uint8_t)(v >> 8);
}

static int no_outside_calls(void *context, uint16_t seg, uint16_t off,
                            uint8_t *memory, pr_dos16_cpu *cpu)
{
    (void)context;
    (void)seg;
    (void)off;
    (void)memory;
    (void)cpu;
    return 0;
}

static pr_dos16_cpu setup_state(uint16_t jtab0)
{
    /* START.EXE jump table at DS:0221h: 164Eh 16ACh 16B3h 1645h 162Eh 167Fh. */
    static const uint16_t start_jtab[6] = {
        0x164Eu, 0x16ACu, 0x16B3u, 0x1645u, 0x162Eu, 0x167Fu
    };
    /* Command FAh selects table entry 0 (DS:0221h); FFh 00h 01h 00h sets [SI]=1 and ends. */
    static const uint8_t stream[] = {0xFAu, 0xFFu, 0x00u, 0x01u, 0x00u};
    pr_dos16_cpu cpu = {0};

    memset(ram, 0, sizeof ram);
    for (size_t i = 0; i < 6u; ++i)
        wr16_at(TEST_DS, (uint16_t)(TEST_JTAB + 2u * i), start_jtab[i]);
    wr16_at(TEST_DS, TEST_JTAB, jtab0);
    wr16_at(TEST_DS, (uint16_t)(TEST_SI + 2u), TEST_STREAM);
    memcpy(ram + flat(TEST_DS, TEST_STREAM), stream, sizeof stream);
    wr16_at(TEST_SS, TEST_SP, TEST_RET_IP);
    wr16_at(TEST_SS, (uint16_t)(TEST_SP + 2u), TEST_RET_CS);

    cpu.cs = TEST_CS;
    cpu.ip = TEST_ENTRY;
    cpu.ds = TEST_DS;
    cpu.ss = TEST_SS;
    cpu.sp = TEST_SP;
    cpu.si = TEST_SI;
    cpu.bx = 0xAA55u;
    cpu.flags = 0x0002u;
    return cpu;
}

int main(void)
{
    pr_dos16_cpu cpu;
    pr_dos16_status st;
    int failures = 0;

    /* Overwritten table entry 0 -> 1613h: must return PR_DOS16_TRANSFER. */
    cpu = setup_state(0x1613u);
    memcpy(ram_before, ram, sizeof ram);
    /* The original dispatch prefix saves SI at +1614h. Expect only that RAM write. */
    ram_before[flat(TEST_DS, TEST_SAVED_SI)] = (uint8_t)TEST_SI;
    ram_before[flat(TEST_DS, TEST_SAVED_SI + 1u)] = (uint8_t)(TEST_SI >> 8);
    st = pr_decode_channel_stream_entries_and_save_cursor(ram, sizeof ram, &cpu, no_outside_calls, NULL);
    if (st != PR_DOS16_TRANSFER) {
        printf("FAIL overwritten: status %d != PR_DOS16_TRANSFER (%d)\n", st, PR_DOS16_TRANSFER);
        ++failures;
    }
    /* At +162Ah for FAh: DI=stream+1, BX=0, FLAGS from add bl,bl (0+0 -> PF|ZF, 0x0046). */
    if (cpu.di != TEST_STREAM + 1u || cpu.bx != 0u || cpu.si != TEST_SI ||
        cpu.sp != TEST_SP || cpu.cs != TEST_CS || cpu.ip != TEST_ENTRY ||
        cpu.flags != 0x0046u || memcmp(ram, ram_before, sizeof ram) != 0) {
        printf("FAIL overwritten: unexpected state (di=%04x bx=%04x si=%04x sp=%04x cs=%04x ip=%04x flags=%04x)\n",
               cpu.di, cpu.bx, cpu.si, cpu.sp, cpu.cs, cpu.ip, cpu.flags);
        ++failures;
    }

    /* Unchanged table entry 0 -> 164Eh: must return PR_DOS16_OK. */
    cpu = setup_state(0x164Eu);
    st = pr_decode_channel_stream_entries_and_save_cursor(ram, sizeof ram, &cpu, no_outside_calls, NULL);
    if (st != PR_DOS16_OK) {
        printf("FAIL unchanged: status %d != PR_DOS16_OK (%d)\n", st, PR_DOS16_OK);
        ++failures;
    }
    if (cpu.ip != TEST_RET_IP || cpu.cs != TEST_CS || cpu.sp != (uint16_t)(TEST_SP + 2u) ||
        cpu.si != TEST_SI || rd16_at(TEST_DS, TEST_SI) != 1u ||
        rd16_at(TEST_DS, (uint16_t)(TEST_SI + 2u)) != TEST_STREAM + 5u) {
        printf("FAIL unchanged: unexpected state (ip=%04x cs=%04x sp=%04x si=%04x [si]=%04x [si+2]=%04x)\n",
               cpu.ip, cpu.cs, cpu.sp, cpu.si, rd16_at(TEST_DS, TEST_SI),
               rd16_at(TEST_DS, (uint16_t)(TEST_SI + 2u)));
        ++failures;
    }

    if (failures == 0)
        printf("test_target: PASS (overwritten 1613h -> PR_DOS16_TRANSFER, unchanged 164Eh -> PR_DOS16_OK)\n");
    return failures != 0;
}
