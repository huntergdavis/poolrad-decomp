/* RES_0802_025D: probe a far path and, on failure with mode byte zero,
 * show the far prompt and retry. A nonzero probe leads to Assign and
 * Reset on the caller's far FileRec. Return the saved probe byte in AL. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 0B25)
DOS16_CALL_NEAR(02EB)
DOS16_CALL_NEAR(0193)
DOS16_CALL_FAR(0AF8, 13E2)
DOS16_CALL_FAR(0AF8, 1410)

enum {
    ARG_FILE = 6,
    ARG_PROMPT_MODE = 0xA,
    ARG_PROMPT = 0xC,
    ARG_PATH = 0x10,
    LOC_RESULT = -1,
    LOC_PATH = -0x2A,
    LOC_PROMPT = -0x53,
    LOC_PROBE = -0x54,
    STRING_CAPACITY = 40,
};

/* RES_0802_025D documents the probe, status prompt, Assign and Reset sequence. */
#define call_probe_file    call_near_02EB
#define call_status_prompt call_near_0193
#define call_tp_assign     call_0AF8_13E2
#define call_tp_reset      call_0AF8_1410

/* StrStore copies a far string argument into a Pascal string in this frame. */
static bool copy_string_argument(machine *m, cpu *c, int argument, int local,
                                 uint16_t capacity, uint16_t return_ip)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, argument));
    dos16_push_ss_di_offset(m, c, frame_address(c, local));
    push_word_arg(m, c, capacity);
    return call_0AF8_0B25(m, c, return_ip);
}

static bool prompt_needed(machine *m, cpu *c)
{
    uint8_t found = frame_byte(m, c, LOC_PROBE);
    cmp8(c, found, 0);
    if (found != 0)
        return false;

    uint8_t mode = frame_byte(m, c, ARG_PROMPT_MODE);
    cmp8(c, mode, 0);
    return mode == 0;
}

static bool probe_until_ready(machine *m, cpu *c)
{
    do {
        dos16_push_ss_di_offset(m, c, frame_address(c, LOC_PATH));
        if (!call_probe_file(m, c, 0x0292))
            return false;
        frame_store8(m, c, LOC_PROBE, get_al(c));
        bool prompt = prompt_needed(m, c);
        if (m->status != PR_DOS16_OK)
            return false;
        if (prompt) {
            push_byte_arg(m, c, 0x0E);
            dos16_push_ss_di_offset(m, c, frame_address(c, LOC_PROMPT));
            if (!call_status_prompt(m, c, 0x02AD))
                return false;
        }
        /* Retest both live slots even when no prompt was shown. */
    } while (prompt_needed(m, c));
    return true;
}

static bool open_file(machine *m, cpu *c)
{
    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_FILE));
    dos16_push_ss_di_offset(m, c, frame_address(c, LOC_PATH));
    if (!call_tp_assign(m, c, 0x02CE))
        return false;

    dos16_les_di_push_pointer(m, c, c->ss, frame_address(c, ARG_FILE));
    push_word_arg(m, c, 1);
    return call_tp_reset(m, c, 0x02DC);
}

static void res_0802_025d(machine *m, cpu *c)
{
    ENTER_FRAME(m, c, 0x54);
    if (!copy_string_argument(m, c, ARG_PATH, LOC_PATH, STRING_CAPACITY, 0x0276))
        return;
    if (!copy_string_argument(m, c, ARG_PROMPT, LOC_PROMPT, STRING_CAPACITY, 0x0289))
        return;
    if (!probe_until_ready(m, c))
        return;

    uint8_t found = frame_byte(m, c, LOC_PROBE);
    cmp8(c, found, 0);
    if (found != 0 && !open_file(m, c))
        return;

    set_al(c, frame_byte(m, c, LOC_PROBE));
    frame_store8(m, c, LOC_RESULT, get_al(c));
    set_al(c, frame_byte(m, c, LOC_RESULT));
    LEAVE_FRAME(m, c, 0xE);
}

DOS16_HANDLER(pr_open_data_file_with_optional_disk_retry, 0x025Du, res_0802_025d)
