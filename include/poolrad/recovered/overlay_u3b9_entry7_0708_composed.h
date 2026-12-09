#ifndef POOLRAD_RECOVERED_OVERLAY_U3B9_ENTRY7_0708_COMPOSED_H
#define POOLRAD_RECOVERED_OVERLAY_U3B9_ENTRY7_0708_COMPOSED_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/memory_bus.h"
#include "poolrad/recovered/overlay_u3b9_entry7_0708_cpu.h"
#include "poolrad/recovered/resident_0464_video_mode_cpu.h"
#include "poolrad/recovered/resident_0464_sprite_0d71_cpu.h"
#include "poolrad/recovered/resident_0899_quit_0000_cpu.h"
#include "poolrad/recovered/system_text_write_cpu.h"

/* GAME.OVR unit 3B9h +[0708,07C0) (entry 7, stub 03D0:0043) composed through every real callee: the existing whole-function
 * model pr_u3b9_0708_cpu_run (PINNED code policy, HOOK_CONTRACT, WRAPPED_SS returns) with each of its six hooks running the
 * merged model on the same machine (docs/re/U3B9_ENTRY7_0708_SPRITE.md, composed section):
 *   +072D 0464:00FF raw video-mode restore (re-proved in scope), +073F SYSTEM Write 0919, +0744 Writeln 084A,
 *   +0749 0899:0000 QUIT (reaches Halt: EXIT, never a return), +07AC 0464:0D71 sprite compositor (flat model),
 *   +07B5 0464:1B52 dirty-row flush (pr_vm on this bus: EGA planes, latches and registers).
 * The 0x42-byte value copy (SYSTEM +0A3F) stays folded in the model. No hook is caller-supplied.
 * Contract: exactly 1 MiB A20-off RAM on the bus; an EGA may be attached (1B52 reaches it through the bus). CS, DS and SS
 * outside 9001h..AFFFh, so the flat callees' stack, data-segment and Output operands are ordinary RAM; the record, the
 * sprite object and DS:4A20's object (0D71, flat) must also lie outside A0000..AFFFF. Immutable code. Entry IP 0708h, entry SP
 * in [PR_U3B9_0708_COMPOSED_SP_MIN, FFF8h], refused atomically. The model's own checks (frame contracts, code snapshot,
 * aliases) apply after every hook. */
#ifndef PR_U3B9_0708_COMPOSED_SP_MIN
#define PR_U3B9_0708_COMPOSED_SP_MIN 0x0090u  /* the audit's SP scan alone overrides this */
#endif

typedef struct {
    pr_r0464_video_env video;    /* 00FF: the INT 10h handler behind Dos.Intr */
    pr_system_text_env text;     /* Write/Writeln: Output's InOutFunc and FlushFunc */
    pr_r0899_quit_env quit;      /* QUIT: the 08AE driver and its INT 10h handler */
    size_t sprite_loopbacks;     /* 0D71's backward-jump safety cap */
    uint64_t flush_steps;        /* 1B52's pr_vm step budget (safety cap) */
} pr_u3b9_0708_env;

typedef enum {
    PR_U3B9_0708_COMPOSED_EXIT = 64  /* QUIT reached Halt (the model reports CALLEE_FAILED for it) */
} pr_u3b9_0708_composed_extra_status;

typedef struct {
    uint16_t site;               /* +072D/+073F/+0744/+0749/+07AC/+07B5 of the last hook entered, 0 when none */
    int status;                  /* that callee's own status, -1 when none */
    int service;                 /* 00FF: Dos.Intr status; 0919/084A: the driver result; otherwise -1 */
    unsigned calls;              /* hooks entered */
    pr_r0899_quit_diagnostic quit;
    pr_r0464_sprite_cpu_diagnostic sprite;
} pr_u3b9_0708_composed_diagnostic;

/* Returns a pr_u3b9_0708_cpu_status, or PR_U3B9_0708_COMPOSED_EXIT for QUIT's Halt. */
int pr_u3b9_0708_composed(pr_bus *bus, size_t ram_size, pr_u3b9_0708_cpu *cpu, const pr_u3b9_0708_env *env,
                          pr_u3b9_0708_composed_diagnostic *diagnostic);
#endif
