/* Test the access contracts independently of caller setup and data. */
#include "pair_frame.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint8_t ram[PR_DOS16_RAM_SIZE];

static void check(uint16_t ss, uint16_t off, FrameAccess mode)
{
    machine m = {.ram = ram};
    cpu c = {.ss = ss};
    Frame f = {&m, &c, mode};
    size_t base = (size_t)ss << 4;
    /* 16-bit offset boundary, with and without a simultaneous 20-bit wrap. */
    memset(ram, 0, sizeof ram);
    for (unsigned i = 0; i < 4; ++i) {
        ram[base + (uint16_t)(off + i)] = 0xa0 + i;
        ram[(base + off + i) % sizeof ram] = 0x10 + i;
    }
    stack_les(&f, off);
    bool physical = mode == FRAME_PHYSICAL;
    assert(c.di == (physical || off != 0xffff ? 0x1110 : 0xa110));
    uint16_t segment = 0x1312;
    if (!physical && off == 0xfffd) segment = 0xa312;
    if (!physical && off >= 0xfffe) segment = 0xa3a2;
    assert(c.es == segment);

    /* A MOV pair need not read back as the same far pointer via LES. */
    memset(ram, 0, sizeof ram);
    write_word(&f, ss, off, 0x1234);
    write_word(&f, ss, (uint16_t)(off + 2), 0x5678);
    assert(read_word(&f, ss, off) == 0x1234);
    assert(read_word(&f, ss, (uint16_t)(off + 2)) == 0x5678);
    stack_les(&f, off);
    assert(c.di == 0x1234);
    assert(c.es == (physical && off >= 0xfffe ? 0 : 0x5678));
    if (off == 0xfffd || off == 0xffff) {
        uint8_t high = off == 0xfffd ? 0x56 : 0x12;
        assert(ram[base] == (physical ? 0 : high));
        assert(ram[(base + 0x10000) % sizeof ram] == (physical ? high : 0));
    }
}

int main(void)
{
    const uint16_t offsets[] = {0xfffc, 0xfffd, 0xfffe, 0xffff, 0};
    for (size_t i = 0; i < sizeof offsets / sizeof offsets[0]; ++i) {
        check(0x7000, offsets[i], FRAME_DOS16);
        check(0x7000, offsets[i], FRAME_PHYSICAL);
        check(0xf000, offsets[i], FRAME_DOS16);
        check(0xf000, offsets[i], FRAME_PHYSICAL);
    }
    puts("stack LES and separate MOVs: 20 addressing controls");
    return 0;
}
