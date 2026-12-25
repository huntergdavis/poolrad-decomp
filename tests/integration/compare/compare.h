/* Compare an old model with its new DOS16 form on the same inputs (docs/integration/CONVERT.md, step 5).
 * One pair = one routine. Both sides run on their own copy of the same 1 MiB and 14 registers; afterwards the tool compares
 * every register, every RAM byte, the flags, the outside calls (their order, target, registers and SP at the call) and says
 * which side refused the input. Outside calls go to one deterministic fake callee both sides share. */
#ifndef POOLRAD_INTEGRATION_COMPARE_H
#define POOLRAD_INTEGRATION_COMPARE_H
#include <stddef.h>
#include <stdint.h>

#include "poolrad/recovered/dos16_handlers.h"

#define CMP_MAX_CALLS 64u

typedef struct {
    uint16_t seg, off;                       /* target as the caller names it; seg 0 = near call inside the unit */
    uint16_t ax, bx, cx, dx, si, di, bp, sp, ds, es, ss, flags; /* the machine at the call, after the return address is pushed */
} cmp_call;

typedef struct {
    cmp_call calls[CMP_MAX_CALLS];
    size_t count;                            /* calls made (may exceed CMP_MAX_CALLS) */
    uint32_t seed;                           /* the fake callee's seed */
} cmp_trace;

/* The outside routines a pair may call: how many argument bytes each RETF removes. */
typedef struct {
    uint16_t seg, off, args;
    int ptr_out; /* the callee writes one byte (from the hash) through the far pointer pushed as its last argument: [SP+4] offset, [SP+6] segment */
} cmp_callee;

typedef struct cmp_pair {
    const char *id;
    const cmp_callee *callees;
    size_t callee_count;
    unsigned variants;                       /* directed entry layouts, 0 .. variants-1 */
    /* Build the entry state: RAM filled from seed, registers, return address pushed. */
    void (*entry)(uint8_t *ram, pr_dos16_cpu *cpu, uint32_t seed, unsigned variant);
    /* Run one side. Return 0 when it ran, 1 when it refused the input (nothing compared, counted), -1 when it failed. */
    int (*run_old)(uint8_t *ram, pr_dos16_cpu *cpu, cmp_trace *t, const struct cmp_pair *p);
    int (*run_new)(uint8_t *ram, pr_dos16_cpu *cpu, cmp_trace *t, const struct cmp_pair *p);
} cmp_pair;

/* The shared fake callee. Records the call, pops the far return address and the callee's argument bytes, then sets AX..DI, ES and the
 * flags from a hash of (seed, call number). Returns 1 (the call came back), 0 to refuse an unknown target. */
int cmp_fake_call(cmp_trace *t, const cmp_pair *p, uint16_t seg, uint16_t off, uint8_t *ram, pr_dos16_cpu *cpu);

uint32_t cmp_rand(uint32_t *state);
void cmp_fill_random(uint8_t *ram, uint32_t seed);
void cmp_put16(uint8_t *ram, uint16_t seg, uint16_t off, uint16_t v);
uint16_t cmp_get16(const uint8_t *ram, uint16_t seg, uint16_t off);

extern const cmp_pair *const cmp_all_pairs[];
#endif
