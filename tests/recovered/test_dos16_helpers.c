/* sbb16, shr8 and idiv16 of dos16.h against fixed results. The expected values come from
 * Unicorn's SBB AX,BX, SHR AL,CL and IDIV BX. A divide error has to change nothing. */
#include "../../src/recovered/dos16.h"
#include <stdio.h>

/* flags: CF 1, PF 4, AF 10h, ZF 40h, SF 80h, OF 800h */
static const struct { uint16_t a, b, carry, result, flags; } sbb_table[] = {
    {0x0000, 0x0000, 0, 0x0000, 0x0044},
    {0x0000, 0x0000, 1, 0xFFFF, 0x0095},
    {0x0010, 0x0000, 1, 0x000F, 0x0014},
    {0x0010, 0x0001, 0, 0x000F, 0x0014},
    {0x000F, 0x0007, 1, 0x0007, 0x0000},
    {0x8000, 0x0000, 1, 0x7FFF, 0x0814},
    {0x8000, 0x0001, 0, 0x7FFF, 0x0814},
    {0x8000, 0x7FFF, 1, 0x0000, 0x0854},
    {0x7FFF, 0xFFFF, 0, 0x8000, 0x0885},
    {0x7FFF, 0xFFFF, 1, 0x7FFF, 0x0015},
    {0x0000, 0xFFFF, 0, 0x0001, 0x0011},
    {0x0000, 0xFFFF, 1, 0x0000, 0x0055},
    {0xFFFF, 0xFFFF, 0, 0x0000, 0x0044},
    {0xFFFF, 0xFFFF, 1, 0xFFFF, 0x0095},
    {0x0005, 0x0005, 0, 0x0000, 0x0044},
    {0x0005, 0x0005, 1, 0xFFFF, 0x0095},
    {0x1234, 0xFEDC, 1, 0x1357, 0x0011},
    {0x7FFF, 0x8000, 1, 0xFFFE, 0x0881},
    {0x8000, 0x8000, 0, 0x0000, 0x0044},
    {0xFFFF, 0x7FFF, 0, 0x8000, 0x0084},
};
/* mask: the flags that the processor defines (no AF; OF for one-bit shifts only; all kept for a count of 0) */
static const struct { uint8_t a, n, result; uint16_t flags, mask; } shr_table[] = {
    {0x00,  1, 0x00, 0x0044, 0x08C5},
    {0x01,  1, 0x00, 0x0045, 0x08C5},
    {0x02,  1, 0x01, 0x0000, 0x08C5},
    {0x03,  1, 0x01, 0x0001, 0x08C5},
    {0x7F,  1, 0x3F, 0x0005, 0x08C5},
    {0x80,  1, 0x40, 0x0800, 0x08C5},
    {0x81,  1, 0x40, 0x0801, 0x08C5},
    {0xFF,  1, 0x7F, 0x0801, 0x08C5},
    {0x10,  1, 0x08, 0x0000, 0x08C5},
    {0x55,  1, 0x2A, 0x0001, 0x08C5},
    {0xFF,  0, 0xFF, 0x0000, 0x08D5},
    {0xFF,  2, 0x3F, 0x0005, 0x00C5},
    {0x80,  7, 0x01, 0x0000, 0x00C5},
    {0x80,  8, 0x00, 0x0045, 0x00C5},
    {0xFF,  8, 0x00, 0x0045, 0x00C5},
    {0xFF,  9, 0x00, 0x0044, 0x00C5},
    {0x40,  7, 0x00, 0x0045, 0x00C5},
    {0xFF, 32, 0xFF, 0x0000, 0x08D5},
    {0xFF, 33, 0x7F, 0x0801, 0x08C5},
    {0xC0,  2, 0x30, 0x0004, 0x00C5},
};
static const struct { uint16_t dx, ax, v, quotient, rest; } idiv_table[] = {
    {0x0000, 0x0064, 0x0007, 0x000E, 0x0002},
    {0x0000, 0x0064, 0xFFF9, 0xFFF2, 0x0002},
    {0xFFFF, 0xFF9C, 0x0007, 0xFFF2, 0xFFFE},
    {0xFFFF, 0xFF9C, 0xFFF9, 0x000E, 0xFFFE},
    {0x0000, 0x0000, 0x0005, 0x0000, 0x0000},
    {0x0000, 0x0003, 0x0005, 0x0000, 0x0003},
    {0xFFFF, 0xFFFD, 0x0005, 0x0000, 0xFFFD},
    {0x0000, 0x7FFF, 0x0001, 0x7FFF, 0x0000},
    {0x0000, 0xFFFF, 0x0002, 0x7FFF, 0x0001}, /* the largest quotient */
    {0x0000, 0x8000, 0x0001, 0x8000, 0x0000}, /* divide error */
    {0xFFFF, 0x8000, 0x0001, 0x8000, 0x0000},
    {0xFFFF, 0x7FFF, 0x0001, 0x7FFF, 0xFFFF}, /* divide error */
    {0x0000, 0x8000, 0xFFFF, 0x8000, 0x0000},
    {0xFFFF, 0x8000, 0xFFFF, 0x8000, 0xFFFF}, /* divide error */
    {0x3FFF, 0xFFFF, 0x7FFF, 0xFFFF, 0x3FFF}, /* divide error */
    {0x4000, 0x0000, 0x8000, 0x8000, 0x0000},
    {0x8000, 0x0000, 0xFFFF, 0x0000, 0x8000}, /* divide error */
    {0x8000, 0x0000, 0x0001, 0x0000, 0x8000}, /* divide error */
    {0x1234, 0x5678, 0x4321, 0x456C, 0x1F8C},
    {0xEDCB, 0xA988, 0x4321, 0xBA94, 0xE074},
    {0x0000, 0x0005, 0x0000, 0x0005, 0x0000}, /* divide error */
    {0xFFFF, 0xFFFF, 0x8000, 0x0000, 0xFFFF},
};

unsigned test_dos16_helpers(unsigned *checks);
unsigned test_dos16_helpers(unsigned *checks)
{
    unsigned failures = 0;
    for (unsigned other = 0; other < 2u; ++other) { /* other flags clear, then set */
        const uint16_t kept = other ? 0x0702u : 0x0002u, status = other ? 0x08D4u : 0u;
        for (size_t i = 0; i < sizeof sbb_table / sizeof *sbb_table; ++i) {
            cpu c = {0};
            c.flags = (uint16_t)(kept | status | sbb_table[i].carry);
            const uint16_t r = sbb16(&c, sbb_table[i].a, sbb_table[i].b);
            ++*checks;
            if (r != sbb_table[i].result || c.flags != (uint16_t)(kept | sbb_table[i].flags)) {
                ++failures;
                printf("FAIL sbb16 row %u: %04X, flags %04X\n", (unsigned)i, (unsigned)r, (unsigned)c.flags);
            }
        }
        for (size_t i = 0; i < sizeof shr_table / sizeof *shr_table; ++i) {
            cpu c = {0};
            const bool none = (shr_table[i].n & 31u) == 0u;
            const uint16_t want = none ? status : shr_table[i].flags, mask = shr_table[i].mask;
            c.flags = (uint16_t)(kept | status);
            const uint8_t r = shr8(&c, shr_table[i].a, shr_table[i].n);
            ++*checks;
            if (r != shr_table[i].result || (c.flags & mask) != want || (c.flags & 0x0702u) != kept) {
                ++failures;
                printf("FAIL shr8 row %u: %02X, flags %04X\n", (unsigned)i, (unsigned)r, (unsigned)c.flags);
            }
        }
        for (size_t i = 0; i < sizeof idiv_table / sizeof *idiv_table; ++i) {
            cpu c = {0};
            c.flags = (uint16_t)(kept | status);
            c.dx = idiv_table[i].dx;
            c.ax = idiv_table[i].ax;
            idiv16(&c, idiv_table[i].v);
            ++*checks;
            if (c.ax != idiv_table[i].quotient || c.dx != idiv_table[i].rest || c.flags != (uint16_t)(kept | status)) {
                ++failures;
                printf("FAIL idiv16 row %u: %04X rest %04X\n", (unsigned)i, (unsigned)c.ax, (unsigned)c.dx);
            }
        }
    }
    return failures;
}
