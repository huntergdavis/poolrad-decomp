#ifndef POOLRAD_RECOVERED_DOS16_HANDLERS_H
#define POOLRAD_RECOVERED_DOS16_HANDLERS_H

#include <stddef.h>
#include <stdint.h>

/* Original routines in readable C on flat RAM. Each takes the machine just after
 * the far call that entered it, and leaves it as the original does after its RETF. */
#define PR_DOS16_RAM_SIZE 0x100000u

typedef struct {
    uint16_t ax, bx, cx, dx, si, di, bp, sp, cs, ip, ds, es, ss, flags;
} pr_dos16_cpu;

typedef enum {
    PR_DOS16_OK = 0,
    PR_DOS16_ARGUMENT,   /* null pointer, RAM not 1 MiB, or IP not the entry; nothing changed */
    PR_DOS16_CALL_ABORT, /* the callback refused an outside call; state is as at the callee's entry */
    PR_DOS16_TRANSFER    /* an outside call came back to another CS:IP; state is as it left it */
} pr_dos16_status;

/* Runs one outside call. The return address is pushed and CS:IP is the target.
 * seg and off are the call's segment and offset in the original file; seg is 0
 * for a near call inside the unit. Return 0 to refuse the call. */
typedef int (*pr_dos16_call)(void *context, uint16_t seg, uint16_t off,
                             uint8_t *ram, pr_dos16_cpu *cpu);

typedef pr_dos16_status pr_dos16_handler(uint8_t *ram, size_t ram_size, pr_dos16_cpu *cpu,
                                         pr_dos16_call call, void *context);

pr_dos16_handler pr_ovl_001c_0bd1;
pr_dos16_handler pr_ovl_001c_179b;
pr_dos16_handler pr_ovl_0031_0fc1;
pr_dos16_handler pr_ovl_0033_1244;
pr_dos16_handler pr_ovl_0033_1e31;
pr_dos16_handler pr_ovl_0038_0058;
pr_dos16_handler pr_ovl_0038_0775;
pr_dos16_handler pr_ovl_0038_09c0;
pr_dos16_handler pr_ovl_0038_0b1b;
pr_dos16_handler pr_ovl_0038_0c4b;
pr_dos16_handler pr_ovl_0038_10de;
pr_dos16_handler pr_ovl_005e_2414;
pr_dos16_handler pr_ovl_005e_3b93;
pr_dos16_handler pr_ovl_0068_073b;
pr_dos16_handler pr_ovl_006c_1f37;
pr_dos16_handler pr_ovl_007d_0b0a;
pr_dos16_handler pr_ovl_007d_0bb2;
pr_dos16_handler pr_ovl_0086_0a91;
pr_dos16_handler pr_ovl_0086_266b;
pr_dos16_handler pr_ovl_0086_331a;
pr_dos16_handler pr_ovl_009e_0c4f;
pr_dos16_handler pr_ovl_009e_0cb7;
pr_dos16_handler pr_ovl_009e_0d63;
pr_dos16_handler pr_ovl_009e_175d;
pr_dos16_handler pr_ovl_009e_1869;
pr_dos16_handler pr_ovl_03bd_10c7;
pr_dos16_handler pr_ovl_03c6_00e3;
pr_dos16_handler pr_ovl_03c6_0af8;
pr_dos16_handler pr_ovl_03ce_0022;

#endif
