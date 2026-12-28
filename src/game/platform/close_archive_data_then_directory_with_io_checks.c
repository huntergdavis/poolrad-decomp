/* RES_0802_06E7: close the two far ECL archive FileRecs opened by
 * +05CD. Check I/O after each close; a runtime error can stop the
 * sequence. No return value. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 1491)
DOS16_CALL_FAR(0AF8, 04A9)

enum {
    ARG_SECOND_FILE = 6,
    ARG_FIRST_FILE = 0xA,
};

#define call_tp_close    call_0AF8_1491
#define call_tp_io_check call_0AF8_04A9

static bool close_and_check(machine *m, cpu *c, int file_slot,
                            uint16_t close_ip, uint16_t check_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, file_slot));
    if (!call_tp_close(m, c, close_ip))
        return false;
    return call_tp_io_check(m, c, check_ip);
}

static void res_0802_06e7(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    if (!close_and_check(m, c, ARG_FIRST_FILE, 0x06F4, 0x06F9))
        return;
    if (!close_and_check(m, c, ARG_SECOND_FILE, 0x0703, 0x0708))
        return;
    c->bp = pop16(m, c);
    retf(m, c, 8);
}

DOS16_HANDLER(pr_close_archive_data_then_directory_with_io_checks, 0x06E7u, res_0802_06e7)
