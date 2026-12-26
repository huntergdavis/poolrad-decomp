/* Trial dispatcher: recovered routines calling each other on one shared machine (docs/integration/CALLS.md).
 *
 * The shared machine is the DOS16 one: 1 MiB flat RAM and the 14-word register file pr_dos16_cpu, whose layout equals
 * pr_cpu (checked at compile time in dispatcher.c). A call is named by the address the original code uses: a canonical
 * segment (overlay unit as in OVL_uuuu_oooo, resident file segment as in RES_ssss_oooo, or an overlay stub segment) and
 * an offset. The dispatcher resolves overlay stubs to the unit entry, finds the registered C routine, sets CS to the
 * routine's run-time segment, runs it and checks that it came back as the original does: to the pushed CS:IP, with the
 * caller's BP, and with SP past the return address and the RETF/RETN argument bytes.
 *
 * Anything it cannot resolve stops the whole run with a report naming the caller, its return address and the target.
 * It never continues silently. This is trial code: it gives no strict credit and changes no recovered source. */
#ifndef POOLRAD_INTEGRATION_DISPATCHER_H
#define POOLRAD_INTEGRATION_DISPATCHER_H

#include <stddef.h>
#include <stdint.h>

#include "poolrad/recovered/dos16_handlers.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PR_IX_MAX_DEPTH 32u
#define PR_IX_REPORT_SIZE 768u

typedef enum {
    PR_IX_OK = 0,
    PR_IX_ARGUMENT,       /* bad machine, RAM, entry or a non-empty pr_vm registry (it would bypass the dispatcher) */
    PR_IX_UNKNOWN_TARGET, /* no registered C routine for the target; the report names caller and target */
    PR_IX_BAD_RETURN,     /* a routine came back to another CS:IP, with another BP, or with another SP */
    PR_IX_CALLEE_FAILED,  /* a routine reported its own error (argument, budget, limit, port, ...) */
    PR_IX_DEPTH           /* more than PR_IX_MAX_DEPTH nested calls */
} pr_ix_status;

typedef enum { PR_IX_DOS16 = 0, PR_IX_VM, PR_IX_ADAPTER } pr_ix_kind;

/* ret_pop value when the routine's return bytes are not known: SP is then not checked (and the trace says so). */
#define PR_IX_RET_UNKNOWN 0xFFFFu
/* Entry flags. INFRA_UNVERIFIED: infrastructure, not verified, no credit, never part of the 771 (the pr_vm Turbo
 * Pascal runtime bodies; VP decision 2026-12-24). */
#define PR_IX_FLAG_INFRA_UNVERIFIED 0x1u
/* NEAR_RET: the routine returns with RETN (a near routine of the runtime). Every other routine returns with RETF, so a
 * call to it must have pushed CS: pr_vm bodies write that as "push cs; pr_vm_call_near", which looks like a near call
 * (is_far = 0) but builds a far frame. The dispatcher therefore takes the frame kind from the callee, not the call. */
#define PR_IX_FLAG_NEAR_RET 0x2u

struct pr_ix_machine;
struct pr_ix_entry;

/* A hand-written adapter for a routine with another interface (for example a private register struct). It runs the
 * routine on mx->ram with *cpu just after the call, and returns PR_IX_OK or PR_IX_CALLEE_FAILED with a note in
 * mx->report (pr_ix_note). */
typedef pr_ix_status (*pr_ix_adapter_fn)(struct pr_ix_machine *mx, const struct pr_ix_entry *entry, pr_dos16_cpu *cpu);

typedef struct pr_ix_entry {
    const char *id;       /* OVL_uuuu_oooo or RES_ssss_oooo */
    uint16_t seg;         /* canonical segment of the ID */
    uint16_t off;         /* entry offset */
    uint16_t ret_pop;     /* argument bytes the routine's RETF/RETN removes (checked), or PR_IX_RET_UNKNOWN */
    pr_ix_kind kind;
    pr_dos16_handler *dos16;
    pr_vm_fn vm;
    pr_ix_adapter_fn adapter;
    unsigned flags;       /* PR_IX_FLAG_* */
} pr_ix_entry;

/* Overlay stub: entry slot j of a unit is called at stub_seg:(0x20 + 5*j) (docs/re/overlay_function_ledger.csv). */
typedef struct {
    uint16_t stub_seg, stub_off, unit, off;
} pr_ix_stub;

/* Run-time code segment of a canonical segment (the trial's load map; the game's overlay manager decides it). */
typedef struct {
    uint16_t canonical, runtime_cs;
} pr_ix_segment;

typedef struct {
    const pr_ix_entry *entry;
    uint16_t ret_cs, ret_ip; /* the return address the routine must come back to */
    uint16_t entry_sp, entry_bp;
    int far_frame;
} pr_ix_frame;

typedef struct {
    const char *caller, *callee;
} pr_ix_edge;

typedef struct pr_ix_machine {
    uint8_t *ram; /* 1 MiB, shared by every routine */
    pr_bus bus;   /* over ram, for pr_vm bodies; no EGA or ports in the trial */
    const pr_ix_entry *entries;
    size_t entry_count;
    const pr_ix_stub *stubs;
    size_t stub_count;
    const pr_ix_segment *segments;
    size_t segment_count;
    pr_vm_seg_binding bindings[64]; /* runtime CS -> canonical, built from segments for pr_vm bodies */
    size_t binding_count;
    uint64_t vm_step_budget; /* per pr_vm body run; 0 = no budget */
    pr_ix_frame frames[PR_IX_MAX_DEPTH];
    size_t depth;
    pr_ix_edge edges[256]; /* calls made, in order (trace; the first 256) */
    size_t edge_count;       /* edges stored */
    size_t call_count;       /* all calls made, stored or not */
    size_t max_depth;        /* deepest nesting reached (the root routine is depth 1) */
    size_t tail_jumps;       /* jumps out of a pr_vm body to another routine, handed over as tail calls */
    int in_tail;             /* internal: the dispatch in progress is a tail jump */
    size_t unverified_calls; /* calls that ran a PR_IX_FLAG_INFRA_UNVERIFIED entry */
    size_t unchecked_sp;     /* returns whose SP could not be checked (PR_IX_RET_UNKNOWN) */
    pr_ix_status status;  /* first stop */
    uint16_t stop_seg, stop_off;
    char report[PR_IX_REPORT_SIZE];
} pr_ix_machine;

pr_ix_status pr_ix_init(pr_ix_machine *mx, uint8_t *ram, size_t ram_size, const pr_ix_entry *entries,
                        size_t entry_count, const pr_ix_stub *stubs, size_t stub_count,
                        const pr_ix_segment *segments, size_t segment_count);

/* Run the routine at canonical seg:off as if the original had just made a far call to it: *cpu has SS:SP at a pushed
 * return IP and CS (the caller's), and the arguments above. Sets CS:IP to the routine's entry first. */
pr_ix_status pr_ix_call_far(pr_ix_machine *mx, pr_dos16_cpu *cpu, uint16_t seg, uint16_t off);

/* Lookup without running: the entry for canonical seg:off after stub resolution, or NULL. */
const pr_ix_entry *pr_ix_resolve(const pr_ix_machine *mx, uint16_t seg, uint16_t off, uint16_t *unit, uint16_t *entry_off);

/* Name of a target segment the 771 named routines exclude (library), or NULL. */
const char *pr_ix_library_name(uint16_t seg);

void pr_ix_note(pr_ix_machine *mx, const char *fmt, ...);

/* Every credited routine with a shared-machine entry, and the pr_vm runtime bodies (INFRA_UNVERIFIED); both generated
 * by tools/integration/gen_entry_table.py. pr_ix_all_entries (entries_all.c) copies both into out[] and returns the
 * count, or 0 when cap is too small. */
extern const pr_ix_entry pr_ix_generated_entries[];
extern const size_t pr_ix_generated_entry_count;
extern const pr_ix_entry pr_ix_runtime_entries[];
extern const size_t pr_ix_runtime_entry_count;
size_t pr_ix_all_entries(pr_ix_entry *out, size_t cap);

/* Every overlay stub route (generated by tools/integration/gen_overlay_stubs.py). */
extern const pr_ix_stub pr_ix_overlay_stubs[];
extern const size_t pr_ix_overlay_stub_count;

#ifdef __cplusplus
}
#endif

#endif
