/* RES_0709_0000, START.EXE segment 709h [0000h,0071h).
 * Written by Gemini Helium from the disassembly; checked by check_dos16_handlers.py. */
#include "dos16.h"

static bool write_port_pair(machine *m, cpu *c, uint16_t index_port, uint8_t index, uint16_t index_site,
                            uint16_t data_port, uint8_t value, uint16_t data_site)
{
    set_al(c, index);
    c->dx = index_port;
    if (!dos16_out8(m, c, index_port, index_site, (uint16_t)(index_site + 1u)))
        return false;
    set_al(c, value);
    c->dx = data_port;
    return dos16_out8(m, c, data_port, data_site, (uint16_t)(data_site + 1u));
}

static void res_0709_0000(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Writes register/value pairs to ports 0x3CE/0x3CF and 0x3C4/0x3C5. */
    if (!write_port_pair(m, c, 0x03CEu, 0x00u, 0x0008u, 0x03CFu, 0x00u, 0x000Eu) ||
        !write_port_pair(m, c, 0x03CEu, 0x01u, 0x0014u, 0x03CFu, 0x00u, 0x001Au) ||
        !write_port_pair(m, c, 0x03CEu, 0x02u, 0x0020u, 0x03CFu, 0x00u, 0x0026u) ||
        !write_port_pair(m, c, 0x03CEu, 0x03u, 0x002Cu, 0x03CFu, 0x00u, 0x0032u) ||
        !write_port_pair(m, c, 0x03CEu, 0x04u, 0x0038u, 0x03CFu, 0x00u, 0x003Eu) ||
        !write_port_pair(m, c, 0x03CEu, 0x05u, 0x0044u, 0x03CFu, 0x00u, 0x004Au) ||
        !write_port_pair(m, c, 0x03CEu, 0x07u, 0x0050u, 0x03CFu, 0x0Fu, 0x0056u) ||
        !write_port_pair(m, c, 0x03CEu, 0x08u, 0x005Cu, 0x03CFu, 0xFFu, 0x0062u) ||
        !write_port_pair(m, c, 0x03C4u, 0x02u, 0x0068u, 0x03C5u, 0x0Fu, 0x006Eu))
        return;

    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_reset_ega_registers, 0x0000u, res_0709_0000)
