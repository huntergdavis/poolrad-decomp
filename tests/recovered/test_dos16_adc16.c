/* adc16 of dos16.h against fixed results. The expected values come from Unicorn's
 * ADC AX,BX, with the other status flags clear and set beforehand. */
#include "../../src/recovered/dos16.h"
#include <stdio.h>

static const struct { uint16_t a, b, carry, result, flags; } table[] = { /* flags: CF 1, PF 4, AF 10h, ZF 40h, SF 80h, OF 800h */
    {0x0000, 0x0000, 0, 0x0000, 0x0044},
    {0x0000, 0x0000, 1, 0x0001, 0x0000},
    {0x000F, 0x0000, 1, 0x0010, 0x0010}, /* half carry from the carry alone */
    {0x000F, 0x0001, 0, 0x0010, 0x0010},
    {0x0008, 0x0007, 0, 0x000F, 0x0004},
    {0x0008, 0x0007, 1, 0x0010, 0x0010},
    {0x7FFF, 0x0000, 1, 0x8000, 0x0894}, /* overflow from the carry alone */
    {0x7FFF, 0x0001, 0, 0x8000, 0x0894},
    {0x7FFF, 0x7FFF, 1, 0xFFFF, 0x0894},
    {0x8000, 0x8000, 0, 0x0000, 0x0845},
    {0x8000, 0x8000, 1, 0x0001, 0x0801},
    {0x8000, 0x7FFF, 1, 0x0000, 0x0055},
    {0x8000, 0xFFFF, 0, 0x7FFF, 0x0805},
    {0x8000, 0xFFFF, 1, 0x8000, 0x0095}, /* the carry undoes the overflow */
    {0xFFFF, 0x0000, 0, 0xFFFF, 0x0084},
    {0xFFFF, 0x0000, 1, 0x0000, 0x0055},
    {0xFFFF, 0x0001, 0, 0x0000, 0x0055},
    {0xFFFF, 0xFFFF, 0, 0xFFFE, 0x0091},
    {0xFFFF, 0xFFFF, 1, 0xFFFF, 0x0095}, /* b + carry wraps to 0 */
    {0x1234, 0xFEDC, 1, 0x1111, 0x0015},
};

unsigned test_dos16_adc16(unsigned *checks);
unsigned test_dos16_adc16(unsigned *checks)
{
    unsigned failures = 0;
    for (size_t i = 0; i < sizeof table / sizeof *table; ++i)
        for (unsigned other = 0; other < 2u; ++other) { /* other flags clear, then set */
            const uint16_t kept = other ? 0x0702u : 0x0002u;
            cpu c = {0};
            c.flags = (uint16_t)(kept | (other ? 0x08D4u : 0u) | table[i].carry);
            const uint16_t r = adc16(&c, table[i].a, table[i].b);
            ++*checks;
            if (r != table[i].result || c.flags != (uint16_t)(kept | table[i].flags)) {
                ++failures;
                printf("FAIL adc16 %04X + %04X + %u: %04X, flags %04X\n", (unsigned)table[i].a, (unsigned)table[i].b, (unsigned)table[i].carry, (unsigned)r, (unsigned)c.flags);
            }
        }
    return failures;
}
