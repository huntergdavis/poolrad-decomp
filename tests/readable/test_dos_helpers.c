#include "poolrad/readable/dos_helpers.h"

#include <stdio.h>

static uint8_t memory[1u << 20];

#define REQUIRE(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "DOS helper test failed at line %u: %s\n", (unsigned)__LINE__, #condition); \
        return 1; \
    } \
} while (0)

/* Rank 1: retain AH and FLAGS while pushing the whole AX. */
static int test_push_byte_arg(void)
{
    machine m = { .ram = memory };
    cpu c = { .ax = 0xAB00u, .ss = 0x1000u, .sp = 0x200u, .flags = 0x0845u };
    push_byte_arg(&m, &c, 0x67u);
    REQUIRE(c.ax == 0xAB67u && c.flags == 0x0845u && c.sp == 0x1FEu);
    REQUIRE(rd16(&m, c.ss, c.sp) == 0xAB67u);
    return 0;
}

/* Rank 2: retain DI and push CS before the offset even across stack wrap. */
static int test_push_cs_pointer(void)
{
    machine m = { .ram = memory };
    cpu c = { .ax = 0xABCDu, .cs = 0xDEADu, .ss = 0x2000u, .sp = 2u, .flags = 0x0041u };
    push_cs_pointer(&m, &c, 0xBEEFu);
    REQUIRE(c.di == 0xBEEFu && c.sp == 0xFFFEu && c.ax == 0xABCDu && c.flags == 0x0041u);
    REQUIRE(rd16(&m, c.ss, 0) == 0xDEADu && rd16(&m, c.ss, c.sp) == 0xBEEFu);
    return 0;
}

/* Rank 3: subtract the displacement from BP and push SS:DI. */
static int test_push_local_address(void)
{
    machine m = { .ram = memory };
    cpu c = { .bp = 1u, .sp = 0x42u, .ss = 0x3000u, .es = 0xAAAAu, .flags = 0x0805u };
    push_local_address(&m, &c, 3u);
    REQUIRE(c.bp == 1u && c.di == 0xFFFEu && c.sp == 0x3Eu && c.es == 0xAAAAu && c.flags == 0x0805u);
    REQUIRE(rd16(&m, c.ss, 0x40u) == 0x3000u && rd16(&m, c.ss, 0x3Eu) == 0xFFFEu);
    return 0;
}

/* Rank 4: compute the wrapped offset without changing CPU state. */
static int test_frame_below(void)
{
    cpu c = { .bp = 2u, .di = 0x5555u, .flags = 0x0800u };
    REQUIRE(frame_below(&c, 5u) == 0xFFFDu);
    REQUIRE(c.bp == 2u && c.di == 0x5555u && c.flags == 0x0800u);
    return 0;
}

/* Rank 5: use the same frame calculation before the ordered pointer push. */
static int test_push_local_address_below(void)
{
    machine m = { .ram = memory };
    cpu c = { .bp = 0x32u, .sp = 0x82u, .ss = 0x4000u, .flags = 0x0441u };
    push_local_address_below(&m, &c, 0x10u);
    REQUIRE(c.di == 0x22u && c.bp == 0x32u && c.sp == 0x7Eu && c.flags == 0x0441u);
    REQUIRE(rd16(&m, c.ss, 0x80u) == 0x4000u && rd16(&m, c.ss, 0x7Eu) == 0x22u);
    return 0;
}

/* Rank 6: the first push may overwrite the slot before the second read. */
static int test_push_frame_far_pointer(void)
{
    machine m = { .ram = memory };
    cpu c = { .bp = 0xF00u, .sp = 0x1002u, .ss = 0x5000u, .di = 0x4444u, .flags = 0x0841u };
    wr16(&m, c.ss, 0x1000u, 0x7777u);
    wr16(&m, c.ss, 0x1002u, 0xBCDEu);
    push_frame_far_pointer(&m, &c, 0x100u);
    REQUIRE(c.sp == 0x0FFEu && c.di == 0x4444u && c.flags == 0x0841u);
    REQUIRE(rd16(&m, c.ss, 0x1000u) == 0xBCDEu && rd16(&m, c.ss, 0x0FFEu) == 0xBCDEu);
    return 0;
}

int main(void)
{
    return test_push_byte_arg() || test_push_cs_pointer() || test_push_local_address() ||
           test_frame_below() || test_push_local_address_below() || test_push_frame_far_pointer();
}
