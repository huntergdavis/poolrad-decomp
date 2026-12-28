/* RES_0899_0104: skip the KeyPressed/ReadKey loop and return immediately.
 * No arguments or result. The two-byte frame allocation leaves SUB's flags. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

static void res_0899_0104(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 2);
    LEAVE_FRAME(m, c, 0);
}

DOS16_HANDLER(pr_return_without_key_poll, 0x0104u, res_0899_0104)
