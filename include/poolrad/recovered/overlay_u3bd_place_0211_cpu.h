#ifndef POOLRAD_RECOVERED_OVERLAY_U3BD_PLACE_0211_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U3BD_PLACE_0211_CPU_H

#include "poolrad/recovered/overlay_u3bd_place_0211.h"
#include "poolrad/recovered/overlay_u40c_tile_015d_cpu.h"

/* GAME.OVR U3BD [0211,031F) (270 bytes, 108 instructions, RETF 8) composed
 * with its only external callee, the strict U40C +015D tile placement.
 * docs/re/U3BD_PLACE_0211_CPU.md. The callback API in overlay_u3bd_place_0211.h
 * is unchanged; this entry uses it with a fixed private adapter and accepts no
 * caller callback.
 *
 * At +02FB the original LCALL reads its offset and segment live; the adapter
 * follows the loaded stub at that address (EA to entry 015D) and runs
 * pr_ovl040c_015d_cpu on the same bus, CPU and RAM. The caller then requires
 * the return at +0300 with the five-word cleanup done by 015D's RETF 0Ah.
 *
 * Enter at IP 0211 after PUSH CS; CALL near: [SP] IP, [SP+2] CS, then the
 * view, piece-slice, y and x words (low bytes used). Exactly 1 MiB A20-off RAM
 * on the bus; IP 0211; entry SP 021Eh..FFF4h, which places every 015D entry at
 * SP-1Eh inside 015D's credited 0200h..FFF1h window and keeps this helper's
 * 12-byte entry frame contiguous; otherwise ARGUMENT with nothing changed.
 *
 * Domain (caller obligations): immutable loaded code and stub; the DS tables
 * 0C8C/0C96/0CA0, the piece pointer DS:6A58 and 015D's tile sets, objects and
 * metadata valid for 015D's contract; this frame [SP-10h,SP+0Ch) disjoint
 * from every byte 015D and its callees write. The loop bounds, variables and
 * the byte cursor live in that frame and are reread live, so preservation of
 * the frame bounds each loop by its byte count.
 *
 * CALLEE: 015D did not return normally (diagnostic: its status and site).
 * TRANSFER: the stub is not EA 015D, or a return other than +0300.
 * State is retained at every stop. */
typedef enum {
    PR_U3BD_0211_CPU_RETURNED = 0,
    PR_U3BD_0211_CPU_ARGUMENT,
    PR_U3BD_0211_CPU_CALLEE,
    PR_U3BD_0211_CPU_TRANSFER
} pr_u3bd_0211_cpu_status;

typedef struct {
    unsigned calls;        /* 015D entries made */
    int status;            /* the last 015D status, -1 before the first call or for a stub refusal */
    pr_ovl040c_015d_diagnostic tile;
} pr_u3bd_0211_cpu_diagnostic;

pr_u3bd_0211_cpu_status pr_u3bd_place_0211_bus_cpu(
    pr_bus *bus, size_t ram_size, pr_u3bd_0211_cpu *cpu,
    const pr_ovl040c_015d_env *env, pr_u3bd_0211_cpu_diagnostic *diagnostic);

#endif
