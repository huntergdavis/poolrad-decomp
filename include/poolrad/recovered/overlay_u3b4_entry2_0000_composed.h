#ifndef POOLRAD_RECOVERED_OVERLAY_U3B4_ENTRY2_0000_COMPOSED_H
#define POOLRAD_RECOVERED_OVERLAY_U3B4_ENTRY2_0000_COMPOSED_H

#include "poolrad/recovered/overlay_u3ce_sprite_04fc_cpu.h"
#include "poolrad/vm.h"

/* The draw's 0052h floor plus the caller's 4-byte local frame, 10 bytes
 * of arguments and 4-byte far return address. */
#define PR_U3B4_COMPOSED_SP_MIN 0x0064u

typedef struct {
    uint16_t load_base;          /* resident relocation base */
    uint16_t sprite_cs;          /* loaded unit 03CE, resolved by the caller's overlay loader */
    pr_u3ce_04fc_env sprite;
    uint64_t flush_steps;        /* 1B52 VM budget; 0 means unlimited */
} pr_u3b4_composed_env;

typedef enum {
    PR_U3B4_COMPOSED_OK = 0,
    PR_U3B4_COMPOSED_ARGUMENT,   /* invalid entry or environment, no effects */
    PR_U3B4_COMPOSED_DRAW_STOP,  /* non-return status from 04FC */
    PR_U3B4_COMPOSED_FLUSH_STOP, /* non-return status from 1B52 */
    PR_U3B4_COMPOSED_TRANSFER    /* call operand or callee continuation mismatch */
} pr_u3b4_composed_status;

typedef struct {
    uint16_t site;              /* caller offset 00A9 or 00BE, zero if not reached */
    int callee_status;          /* callee's enum at that site, -1 before it runs */
} pr_u3b4_composed_diag;

/* Entry at +0000 with a far return frame, SP in [0064h,FFFCh], immutable
 * relocated code and exactly 1 MiB of A20-off RAM. Outside 1B52 the code,
 * stack, DS fields, record, 04FC objects and heap must be ordinary RAM
 * outside the EGA aperture. The bus must carry EGA for display mode 1.
 * SYSTEM's DS:4414/4416 must point to the loaded default 00A9 HeapError.
 * A callee stop retains reached CPU and RAM, without running later sites.
 * No overlay manager, interrupts or live caller integration are modelled. */
pr_u3b4_composed_status pr_u3b4_entry2_0000_composed(pr_bus *bus, size_t ram_size, pr_cpu *cpu,
                                                    const pr_u3b4_composed_env *env,
                                                    pr_u3b4_composed_diag *diag);

#endif
