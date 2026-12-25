/* Run one routine and everything it calls through the dispatcher on synthetic memory, and print one result line.
 * Driven by tools/integration/trees.py (docs/integration/TREES.md). No original game data: the machine is 1 MiB of
 * zeroes or of seeded pseudo-random bytes, with a sane stack and a return address to come back to.
 *
 *   run_trees ROOT_ID SCENARIO     ROOT_ID like OVL_0086_2217 or RES_00BA_2199; SCENARIO 0 = zeroed memory,
 *                                  1..N = memory and registers filled from that seed
 * Output (tab separated): RESULT id scenario status calls max_depth distinct_callees unverified_calls
 *                         unchecked_sp callee_list report
 * Exit status 0 when the run returned (PR_IX_OK), 1 when it stopped, 2 on a usage error. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/integration/dispatcher.h"

#define RAM_SIZE PR_DOS16_RAM_SIZE
enum { DS_SEG = 0x8000, SS_SEG = 0x9000, RET_CS = 0x7000, RET_IP = 0x0100, SP0 = 0xFF00, UNIT_CS0 = 0x2000 };

static pr_ix_entry all[512];
static pr_ix_segment segs[64];

static uint32_t rng_state;
static uint32_t rnd(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static void w16(uint8_t *ram, uint16_t s, uint16_t o, uint16_t v)
{
    ram[(((size_t)s << 4) + o) & (RAM_SIZE - 1u)] = (uint8_t)v;
    ram[(((size_t)s << 4) + (uint16_t)(o + 1u)) & (RAM_SIZE - 1u)] = (uint8_t)(v >> 8);
}

static const char *status_name(pr_ix_status s)
{
    switch (s) {
    case PR_IX_OK: return "returned";
    case PR_IX_ARGUMENT: return "argument";
    case PR_IX_UNKNOWN_TARGET: return "unknown-target";
    case PR_IX_BAD_RETURN: return "bad-return";
    case PR_IX_CALLEE_FAILED: return "callee-failed";
    case PR_IX_DEPTH: return "depth";
    }
    return "?";
}

int main(int argc, char **argv)
{
    static pr_ix_machine mx;
    pr_dos16_cpu c;
    uint8_t *ram;
    size_t n, i, j, nseg = 0, distinct = 0;
    const pr_ix_entry *root = NULL;
    pr_ix_status st;
    int scenario;
    char *end;
    const char *seen[256];
    char list[2048];

    if (argc != 3) {
        fprintf(stderr, "usage: %s ROOT_ID SCENARIO\n", argv[0]);
        return 2;
    }
    scenario = (int)strtol(argv[2], &end, 10);
    if (*end || scenario < 0)
        return 2;
    n = pr_ix_all_entries(all, sizeof all / sizeof all[0]);
    for (i = 0; i < n; ++i) {
        if (!strcmp(all[i].id, argv[1]))
            root = &all[i];
        if (all[i].id[0] == 'O') { /* every overlay unit gets its own run-time code segment */
            for (j = 0; j < nseg && segs[j].canonical != all[i].seg; ++j)
                ;
            if (j == nseg) {
                if (nseg >= sizeof segs / sizeof segs[0])
                    return 2;
                segs[nseg].canonical = all[i].seg;
                segs[nseg].runtime_cs = (uint16_t)(UNIT_CS0 + 0x100u * nseg);
                nseg++;
            }
        }
    }
    if (!root) {
        fprintf(stderr, "no entry %s\n", argv[1]);
        return 2;
    }
    ram = calloc(1, RAM_SIZE);
    if (!ram)
        return 2;
    memset(&c, 0, sizeof c);
    rng_state = 0x9E3779B9u ^ (uint32_t)scenario * 2654435761u;
    if (!rng_state)
        rng_state = 1;
    if (scenario > 0) {
        for (i = 0; i < RAM_SIZE; ++i)
            ram[i] = (uint8_t)(rnd() >> 11);
        c.ax = (uint16_t)rnd(); c.bx = (uint16_t)rnd(); c.cx = (uint16_t)rnd(); c.dx = (uint16_t)rnd();
        c.si = (uint16_t)rnd(); c.di = (uint16_t)rnd(); c.es = (uint16_t)rnd();
    }
    c.bp = 0x1234; c.ds = DS_SEG; c.ss = SS_SEG; c.flags = 0x0202;
    c.sp = SP0 - 4u;
    w16(ram, SS_SEG, (uint16_t)(SP0 - 2u), RET_CS);
    w16(ram, SS_SEG, (uint16_t)(SP0 - 4u), RET_IP);
    if (pr_ix_init(&mx, ram, RAM_SIZE, all, n, pr_ix_overlay_stubs, pr_ix_overlay_stub_count, segs, nseg) != PR_IX_OK)
        return 2;
    st = pr_ix_call_far(&mx, &c, root->seg, root->off);
    list[0] = '\0';
    for (i = 0; i < mx.edge_count; ++i) {
        for (j = 0; j < distinct && strcmp(seen[j], mx.edges[i].callee); ++j)
            ;
        if (j == distinct && distinct < 256) {
            seen[distinct++] = mx.edges[i].callee;
            if (strlen(list) + 20 < sizeof list)
                snprintf(list + strlen(list), sizeof list - strlen(list), "%s%s", distinct > 1 ? "," : "",
                         mx.edges[i].callee);
        }
    }
    printf("RESULT\t%s\t%d\t%s\t%zu\t%zu\t%zu\t%zu\t%zu\t%s\t%s\n", root->id, scenario, status_name(st), mx.call_count,
           mx.max_depth, distinct, mx.unverified_calls, mx.unchecked_sp, list, mx.report);
    free(ram);
    return st == PR_IX_OK ? 0 : 1;
}
