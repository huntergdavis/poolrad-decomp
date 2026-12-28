#include "dos16.h"
#include "ds_names.h"

static void res_0802_095d(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;

    /* Copy the byte at DS:5377h to DS:5376h via AL. */
    set_al(c, rd8(m, c->ds, 0x5377u));
    wr8(m, c->ds, PR_RESOURCE_FILE_NUMBER, get_al(c));

    c->bp = pop16(m, c);
    retf(m, c, 0u);
}

DOS16_HANDLER(pr_restore_saved_resource_file_selector, 0x095Du, res_0802_095d)
