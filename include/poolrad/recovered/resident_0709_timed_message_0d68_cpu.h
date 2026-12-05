#ifndef POOLRAD_RECOVERED_RESIDENT_0709_TIMED_MESSAGE_0D68_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_0709_TIMED_MESSAGE_0D68_CPU_H

#include "poolrad/recovered/resident_0709_printer_0626_cpu.h"

typedef enum {
    PR_R0709_MESSAGE_OK,
    PR_R0709_MESSAGE_ARGUMENT,
    PR_R0709_MESSAGE_CODE,
    PR_R0709_MESSAGE_CALLEE,
    PR_R0709_MESSAGE_TRANSFER
} pr_r0709_message_status;

typedef struct {
    uint16_t call_site;
    int callee_status;
} pr_r0709_message_diagnostic;

/* Loaded 0709:[0D68,0DBE), RETF 6. The stack holds far return, color
 * word, then the Pascal source offset and segment. Exactly 1 MiB A20-off
 * RAM and attached EGA. CS, SS, DS, source and reached flat callee code
 * windows exclude the EGA aperture A0000..AFFFF. Code and return-frame
 * layout are immutable, with
 * no wrapping frame or external mutation. Inherited glyph and CRT timing
 * contracts apply. Each display or delay operation gets its own budget.
 * Reports the last reached call site and the leaf status if it ran. */
pr_r0709_message_status pr_r0709_timed_message_0d68_cpu(
    pr_bus *bus, size_t size, pr_r0709_printer_cpu *cpu,
    size_t display_loopbacks, uint64_t delay_loopbacks,
    pr_r0709_message_diagnostic *diagnostic);

#endif
