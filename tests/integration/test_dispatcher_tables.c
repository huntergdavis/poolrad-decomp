/* The generated entry tables (tools/integration/gen_entry_table.py): integrity, and the trial tree through them.
 * Synthetic memory only; see docs/integration/CALLS.md. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/integration/dispatcher.h"

#define CHECK(x)                                                                   \
    do {                                                                           \
        if (!(x)) {                                                                \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x);           \
            exit(1);                                                               \
        }                                                                          \
    } while (0)

#define RAM_SIZE PR_DOS16_RAM_SIZE
enum { CS_U86 = 0x3000, CS_U9E = 0x4000, DS_SEG = 0x5000, SS_SEG = 0x6000, RET_CS = 0x7000, RET_IP = 0x0100,
       SP0 = 0xFF00, X_OFF = 0x1000, NODE1 = 0x2000, NODE2 = 0x2010, KEY = 0x21 };

static pr_ix_entry all[512];
static size_t n_all;

static void w8(uint8_t *ram, uint16_t s, uint16_t o, uint8_t v) { ram[(((size_t)s << 4) + o) & (RAM_SIZE - 1u)] = v; }
static void w16(uint8_t *ram, uint16_t s, uint16_t o, uint16_t v) { w8(ram, s, o, (uint8_t)v); w8(ram, s, (uint16_t)(o + 1u), (uint8_t)(v >> 8)); }

static void test_integrity(void)
{
    size_t i, j, infra = 0, dos16 = 0, vm = 0, unknown = 0;
    n_all = pr_ix_all_entries(all, sizeof all / sizeof all[0]);
    CHECK(pr_ix_generated_entry_count == 234);
    CHECK(pr_ix_runtime_entry_count == 50);
    CHECK(n_all == 284);
    for (i = 0; i < n_all; ++i) {
        const pr_ix_entry *e = &all[i];
        char want[16];
        snprintf(want, sizeof want, "%s_%04X_%04X", e->id[0] == 'O' ? "OVL" : "RES", e->seg, e->off);
        CHECK(!strcmp(want, e->id));                             /* the address is the ID's */
        CHECK(e->kind == PR_IX_DOS16 ? e->dos16 != NULL : e->kind == PR_IX_VM && e->vm != NULL);
        CHECK(e->adapter == NULL);
        for (j = 0; j < i; ++j)
            CHECK(all[j].seg != e->seg || all[j].off != e->off); /* one routine per address */
        if (e->flags & PR_IX_FLAG_INFRA_UNVERIFIED) {
            ++infra;
            CHECK(i >= pr_ix_generated_entry_count && e->seg == 0x0AF8);
        } else
            CHECK(i < pr_ix_generated_entry_count);
        dos16 += e->kind == PR_IX_DOS16;
        vm += e->kind == PR_IX_VM;
        unknown += e->ret_pop == PR_IX_RET_UNKNOWN;
    }
    CHECK(infra == 50);
    printf("  %zu entries: %zu DOS16, %zu pr_vm (%zu of them runtime infrastructure, not verified), %zu without return bytes\n",
           n_all, dos16, vm, infra, unknown);
}

static void setup(uint8_t *ram, pr_dos16_cpu *c, uint8_t key2)
{
    memset(ram, 0, RAM_SIZE);
    w16(ram, DS_SEG, 0x6C95, X_OFF);
    w16(ram, DS_SEG, 0x6C97, DS_SEG);
    w16(ram, DS_SEG, X_OFF + 0x7F, NODE1);
    w16(ram, DS_SEG, X_OFF + 0x81, DS_SEG);
    w8(ram, DS_SEG, NODE1, 0x05);
    w16(ram, DS_SEG, NODE1 + 5, NODE2);
    w16(ram, DS_SEG, NODE1 + 7, DS_SEG);
    w8(ram, DS_SEG, NODE2, key2);
    w8(ram, CS_U9E, 0x1078, 1);                   /* synthetic one-byte Pascal string for 0AF8:0B0B */
    w8(ram, CS_U9E, 0x1079, 'q');
    memset(c, 0, sizeof *c);
    c->ax = 0xAB00; c->dx = 0x5A5A; c->bp = 0x1234; c->ds = DS_SEG; c->ss = SS_SEG; c->flags = 0x0202;
    c->sp = SP0 - 4u;
    w16(ram, SS_SEG, (uint16_t)(SP0 - 2u), RET_CS);
    w16(ram, SS_SEG, (uint16_t)(SP0 - 4u), RET_IP);
}

static const pr_ix_segment segments[] = {{0x0086, CS_U86}, {0x009E, CS_U9E}};

static void test_tree_through_tables(uint8_t *ram)
{
    static pr_ix_machine mx;
    pr_dos16_cpu c;
    pr_ix_status st;

    setup(ram, &c, 0x07);                          /* key not in the list: the tree returns AL=0 */
    CHECK(pr_ix_init(&mx, ram, RAM_SIZE, all, n_all, pr_ix_overlay_stubs, pr_ix_overlay_stub_count, segments, 2) == PR_IX_OK);
    st = pr_ix_call_far(&mx, &c, 0x0086, 0x2217);
    if (st != PR_IX_OK)
        printf("    %s\n", mx.report);
    CHECK(st == PR_IX_OK);
    CHECK(c.ax == 0 && c.dx == 0 && c.sp == SP0 && c.bp == 0x1234 && c.cs == RET_CS && c.ip == RET_IP);
    CHECK(c.es == SS_SEG && c.di == (uint16_t)(SP0 - 4u - 27u) && c.flags == 0x0246);
    CHECK(mx.edge_count == 3 && !strcmp(mx.edges[2].callee, "RES_00BA_2199") && mx.unverified_calls == 0);
    printf("  not-found path through the generated tables: OK, 3 calls\n");

    setup(ram, &c, KEY);                           /* key found: 1081 goes on into the runtime */
    CHECK(pr_ix_init(&mx, ram, RAM_SIZE, all, n_all, pr_ix_overlay_stubs, pr_ix_overlay_stub_count, segments, 2) == PR_IX_OK);
    st = pr_ix_call_far(&mx, &c, 0x0086, 0x2217);
    CHECK(st == PR_IX_UNKNOWN_TARGET);
    CHECK(mx.edge_count == 4 && !strcmp(mx.edges[3].callee, "RES_0AF8_0B0B") && mx.unverified_calls == 1);
    CHECK(mx.stop_seg == 0x00BA && mx.stop_off == 0x16EC);
    printf("  found path: 0AF8:0B0B ran as unverified infrastructure, then %s\n", mx.report);
}

int main(void)
{
    uint8_t *ram = malloc(RAM_SIZE);
    CHECK(ram != NULL);
    test_integrity();
    test_tree_through_tables(ram);
    free(ram);
    printf("dispatcher tables: all passed\n");
    return 0;
}
