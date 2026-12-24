/* Trial: three recovered routines call each other through the dispatcher on synthetic memory (docs/integration/CALLS.md).
 *
 *   OVL_0086_2217 --far call through overlay stub 00B0:006B--> OVL_009E_1081 --far call--> RES_00BA_2199
 *
 * 2217 passes the far pointer at DS:6C95 and the byte 21h to 1081; 1081 passes them and a cursor cell in its own frame to
 * 2199, the sidecar list search. When 2199 finds no node with key 21h it returns AL=0, and 1081 and 2217 return at once.
 * When it finds one, 1081 goes on to call 0AF8:0B0B in the Turbo Pascal runtime, which has no recovered C: the run must
 * stop there with a report. Every routine is run in each interface it has (DOS16, pr_vm, and a hand adapter over the
 * private-struct model of 2199); all eight combinations must end in the same registers and the same 1 MiB.
 *
 * No game data: the memory is synthetic. Only addresses of the original appear. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../src/integration/dispatcher.h"
#include "poolrad/batch15a_vm.h"
#include "poolrad/borland_rtl.h"
#include "poolrad/batch16d_vm.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"

#define RAM_SIZE PR_DOS16_RAM_SIZE

/* Always evaluated, also under NDEBUG (several checks call the code under test). */
#define CHECK(x)                                                                   \
    do {                                                                           \
        if (!(x)) {                                                                \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x);           \
            exit(1);                                                               \
        }                                                                          \
    } while (0)

/* Synthetic layout */
enum {
    CS_U86 = 0x3000, CS_U9E = 0x4000, /* run-time segments chosen for units 86h and 9Eh */
    DS_SEG = 0x5000, SS_SEG = 0x6000,
    RET_CS = 0x7000, RET_IP = 0x0100, /* the root's return address */
    SP0 = 0xFF00, BP0 = 0x1234,
    X_OFF = 0x1000, NODE1 = 0x2000, NODE2 = 0x2010,
    KEY = 0x21                        /* the byte 2217 passes */
};

static void w8(uint8_t *ram, uint16_t s, uint16_t o, uint8_t v) { ram[(((size_t)s << 4) + o) & (RAM_SIZE - 1u)] = v; }
static void w16(uint8_t *ram, uint16_t s, uint16_t o, uint16_t v) { w8(ram, s, o, (uint8_t)v); w8(ram, s, (uint16_t)(o + 1u), (uint8_t)(v >> 8)); }
static uint8_t r8(const uint8_t *ram, uint16_t s, uint16_t o) { return ram[(((size_t)s << 4) + o) & (RAM_SIZE - 1u)]; }

/* Memory and registers just after the root's far call into 2217. key2 is node 2's key byte. */
static void setup(uint8_t *ram, pr_dos16_cpu *c, uint8_t key2)
{
    unsigned i;
    memset(ram, 0, RAM_SIZE);
    for (i = 0; i < 0x200u; ++i)                    /* stack area: a pattern, so every write shows */
        w8(ram, SS_SEG, (uint16_t)(SP0 - 0x200u + i), 0xCC);
    w16(ram, DS_SEG, 0x6C95, X_OFF);                /* DS:6C95 -> X */
    w16(ram, DS_SEG, 0x6C97, DS_SEG);
    w16(ram, DS_SEG, X_OFF + 0x7F, NODE1);          /* X->+7F/+81: list head */
    w16(ram, DS_SEG, X_OFF + 0x81, DS_SEG);
    w8(ram, DS_SEG, NODE1, 0x05);                   /* node 1: key 05h, next node 2 */
    w16(ram, DS_SEG, NODE1 + 5, NODE2);
    w16(ram, DS_SEG, NODE1 + 7, DS_SEG);
    w8(ram, DS_SEG, NODE2, key2);                   /* node 2: next 0:0 */
    memset(c, 0, sizeof *c);
    c->ax = 0xAB00; c->bx = 0x1111; c->cx = 0x2222; c->dx = 0x5A5A; c->si = 0x3333; c->di = 0x4444;
    c->bp = BP0; c->ds = DS_SEG; c->es = 0x0BAD; c->ss = SS_SEG; c->flags = 0x0202;
    c->sp = SP0;
    c->sp -= 2; w16(ram, SS_SEG, c->sp, RET_CS);    /* the root's far call */
    c->sp -= 2; w16(ram, SS_SEG, c->sp, RET_IP);
    c->cs = CS_U86; c->ip = 0x2217;
}

/* Expected end state of the not-found path, from the routines' documented behaviour (not from running them):
 * SP at the entry S = SP0-4. 2217: BP2217 = S-2, locals to S-10, 3 argument words to S-16, the far call to S-20.
 * 1081: BP1081 = S-22, cursor cell at BP1081-5 = S-27. 2199 walks head -> node 1 -> node 2 -> 0:0 and returns
 * AL=0 with AX = 0 (OR of the 0:0 cell), DX = 0 (the link's high word), ES:DI = SS:S-27, OR flags. 1081 and 2217
 * return AL=0 at once; the last flag write is 2217's OR AL,AL (ZF and PF set, CF OF SF AF clear). */
static int mismatches(const uint8_t *ram, const pr_dos16_cpu *c, int verbose)
{
    const uint16_t S = SP0 - 4u, cursor = (uint16_t)(S - 27u);
    struct { const char *name; unsigned got, want; } chk[] = {
        {"ax", c->ax, 0x0000}, {"bx", c->bx, 0x1111}, {"cx", c->cx, 0x2222}, {"dx", c->dx, 0x0000},
        {"si", c->si, 0x3333}, {"di", c->di, cursor}, {"bp", c->bp, BP0}, {"sp", c->sp, SP0},
        {"cs", c->cs, RET_CS}, {"ip", c->ip, RET_IP}, {"ds", c->ds, DS_SEG}, {"es", c->es, SS_SEG},
        {"ss", c->ss, SS_SEG}, {"flags", c->flags, 0x0246},
        {"cursor+0", r8(ram, SS_SEG, cursor), 0}, {"cursor+1", r8(ram, SS_SEG, (uint16_t)(cursor + 1u)), 0},
        {"cursor+2", r8(ram, SS_SEG, (uint16_t)(cursor + 2u)), 0}, {"cursor+3", r8(ram, SS_SEG, (uint16_t)(cursor + 3u)), 0},
        {"1081 result [BP1081-1]", r8(ram, SS_SEG, (uint16_t)(S - 23u)), 0},
        {"2217 pushed key", r8(ram, SS_SEG, (uint16_t)(S - 16u)), KEY},
    };
    int bad = 0;
    size_t i;
    for (i = 0; i < sizeof chk / sizeof chk[0]; ++i)
        if (chk[i].got != chk[i].want) {
            ++bad;
            if (verbose)
                printf("    mismatch %s: got %04X want %04X\n", chk[i].name, chk[i].got, chk[i].want);
        }
    return bad;
}

/* Adapter: the private-struct model of 2199 (pr_res_2199_cpu, same 14 words in the same order). */
#define SAME(f) _Static_assert(offsetof(pr_res_2199_cpu, f) == offsetof(pr_dos16_cpu, f), #f)
SAME(ax); SAME(bx); SAME(cx); SAME(dx); SAME(si); SAME(di); SAME(bp); SAME(sp); SAME(cs); SAME(ip); SAME(ds);
SAME(es); SAME(ss); SAME(flags);
_Static_assert(sizeof(pr_res_2199_cpu) == sizeof(pr_dos16_cpu), "size");

static pr_ix_status raw_2199(pr_ix_machine *mx, const pr_ix_entry *e, pr_dos16_cpu *cpu)
{
    pr_res_2199_cpu c;
    pr_res_2199_status st;
    memcpy(&c, cpu, sizeof c);
    st = pr_res_00ba_2199_cpu(mx->ram, RAM_SIZE, &c, 64u);
    memcpy(cpu, &c, sizeof c);
    if (st != PR_RES_2199_OK) {
        pr_ix_note(mx, "STOP: %s adapter: model status %d.", e->id, (int)st);
        return PR_IX_CALLEE_FAILED;
    }
    return PR_IX_OK;
}

/* Mutants: the real 2199, then a different result. */
static int mutant_mode;
static pr_ix_status mutant_2199(pr_ix_machine *mx, const pr_ix_entry *e, pr_dos16_cpu *cpu)
{
    pr_ix_status st = raw_2199(mx, e, cpu);
    if (mutant_mode == 1)
        cpu->dx ^= 0x0001u;                    /* another DX */
    else if (mutant_mode == 2)
        cpu->ax = (uint16_t)(cpu->ax | 1u);    /* "found" instead of "not found" */
    else if (mutant_mode == 3)
        cpu->ip = (uint16_t)(cpu->ip + 1u);    /* returns one byte off */
    return st;
}

static const pr_ix_segment segments[] = {{0x0086, CS_U86}, {0x009E, CS_U9E}};

static void make_entries(pr_ix_entry out[3], int k2217_vm, int k1081_vm, int k2199)
{
    memset(out, 0, 3 * sizeof out[0]);
    out[0] = (pr_ix_entry){"OVL_0086_2217", 0x0086, 0x2217, 0, k2217_vm ? PR_IX_VM : PR_IX_DOS16,
                           pr_ovl_0086_2217, pr_vm_body_ovl_0086_2217, NULL};
    out[1] = (pr_ix_entry){"OVL_009E_1081", 0x009E, 0x1081, 6, k1081_vm ? PR_IX_VM : PR_IX_DOS16,
                           pr_ovl_009e_1081, pr_vm_body_ovl_009e_1081, NULL};
    out[2] = (pr_ix_entry){"RES_00BA_2199", 0x00BA, 0x2199, 10, k2199 == 0 ? PR_IX_VM : PR_IX_ADAPTER,
                           NULL, pr_vm_body_res_00ba_2199, k2199 == 2 ? mutant_2199 : raw_2199};
}

static uint8_t *ram_a, *ram_b;

static pr_ix_status run(uint8_t *ram, pr_dos16_cpu *c, pr_ix_machine *mx, const pr_ix_entry *e, size_t n, uint8_t key2)
{
    setup(ram, c, key2);
    CHECK(pr_ix_init(mx, ram, RAM_SIZE, e, n, pr_ix_overlay_stubs, pr_ix_overlay_stub_count, segments, 2) == PR_IX_OK);
    return pr_ix_call_far(mx, c, 0x0086, 0x2217);
}

/* 1. The tree runs end to end in all eight interface combinations, with the same result. */
static void test_tree_all_interfaces(void)
{
    static pr_ix_machine mx;
    pr_ix_entry e[3];
    pr_dos16_cpu first, c;
    int combo;
    for (combo = 0; combo < 8; ++combo) {
        make_entries(e, combo & 1, (combo >> 1) & 1, (combo >> 2) & 1);
        pr_ix_status st = run(combo ? ram_b : ram_a, &c, &mx, e, 3, 0x07);
        if (st != PR_IX_OK)
            printf("    combo %d: %s\n", combo, mx.report);
        CHECK(st == PR_IX_OK);
        CHECK(mismatches(combo ? ram_b : ram_a, &c, 1) == 0);
        CHECK(mx.edge_count == 3);
        CHECK(!strcmp(mx.edges[0].caller, "root") && !strcmp(mx.edges[0].callee, "OVL_0086_2217"));
        CHECK(!strcmp(mx.edges[1].caller, "OVL_0086_2217") && !strcmp(mx.edges[1].callee, "OVL_009E_1081"));
        CHECK(!strcmp(mx.edges[2].caller, "OVL_009E_1081") && !strcmp(mx.edges[2].callee, "RES_00BA_2199"));
        if (combo == 0)
            first = c;
        else {
            CHECK(!memcmp(&first, &c, sizeof c));
            CHECK(!memcmp(ram_a, ram_b, RAM_SIZE));
        }
        printf("  combo 2217=%s 1081=%s 2199=%s: OK, 3 calls\n", combo & 1 ? "vm" : "dos16",
               combo & 2 ? "vm" : "dos16", combo & 4 ? "raw-adapter" : "vm");
    }
}

/* 2. The result depends on what the callee returns: a callee that returns something else is caught. */
static void test_callee_result_is_checked(void)
{
    static pr_ix_machine mx;
    pr_ix_entry e[3];
    pr_dos16_cpu c;
    pr_ix_status st;
    make_entries(e, 0, 0, 2);
    mutant_mode = 0;
    CHECK(run(ram_a, &c, &mx, e, 3, 0x07) == PR_IX_OK && mismatches(ram_a, &c, 0) == 0);
    mutant_mode = 1; /* DX off by one: the chain passes it up unchanged, the expected state does not match */
    st = run(ram_a, &c, &mx, e, 3, 0x07);
    CHECK(st == PR_IX_OK);
    CHECK(mismatches(ram_a, &c, 0) == 1);
    printf("  mutant 2199 with another DX: expected state differs (dx)\n");
    mutant_mode = 2; /* AL=1: 1081 goes on into the runtime, which stops the run */
    st = run(ram_a, &c, &mx, e, 3, 0x07);
    CHECK(st == PR_IX_UNKNOWN_TARGET);
    printf("  mutant 2199 returning AL=1: run stops: %s\n", mx.report);
    mutant_mode = 3; /* a wrong return address is a bad return, reported by the dispatcher */
    st = run(ram_a, &c, &mx, e, 3, 0x07);
    CHECK(st == PR_IX_BAD_RETURN);
    CHECK(strstr(mx.report, "RES_00BA_2199 came back to"));
    printf("  mutant 2199 returning one byte off: %s\n", mx.report);
    mutant_mode = 0;
}

/* 3. An unknown target stops the run, with a report of who called what; nothing runs after it. */
static void test_unknown_target_stops(void)
{
    static pr_ix_machine mx;
    pr_ix_entry e[3];
    pr_dos16_cpu c;
    int combo;
    for (combo = 0; combo < 2; ++combo) {
        make_entries(e, combo, combo, combo ? 0 : 1);
        pr_ix_status st = run(ram_a, &c, &mx, e, 3, KEY); /* node 2 has the key: 2199 returns AL=1 */
        CHECK(st == PR_IX_UNKNOWN_TARGET);
        CHECK(mx.stop_seg == 0x0AF8 && mx.stop_off == 0x0B0B);
        CHECK(strstr(mx.report, "OVL_009E_1081 (returns to 4000:10B8) called 0AF8:0B0B"));
        CHECK(strstr(mx.report, "Turbo Pascal SYSTEM runtime"));
        CHECK(strstr(mx.report, "root > OVL_0086_2217 > OVL_009E_1081."));
        CHECK(mx.edge_count == 3); /* 2217, 1081, 2199 ran; nothing after the stop */
        printf("  %s: %s\n", combo ? "all vm" : "all dos16 + raw", mx.report);
    }
    /* A recovered callee that is not registered: drop 1081, so the stub call itself is unknown. */
    make_entries(e, 0, 0, 1);
    e[1] = e[2];
    {
        pr_ix_status st = run(ram_a, &c, &mx, e, 2, 0x07);
        CHECK(st == PR_IX_UNKNOWN_TARGET);
        CHECK(strstr(mx.report, "OVL_0086_2217 (returns to 3000:222D) called 00B0:006B, the overlay stub of OVL_009E_1081"));
        printf("  unregistered 1081: %s\n", mx.report);
    }
}

/* 4. With the runtime's string load 0AF8:0B0B registered (the pr_vm runtime body of src/vm/pr_borland_rtl.c, which
 * has no credit), the found path goes one call further: 0B0B copies the Pascal string at CS:1078 of unit 9Eh (a
 * constant in the code segment; here three synthetic bytes) into 1081's frame, and the run stops at the next call,
 * 00BA:16EC, which is not registered. */
static void test_runtime_body_extends_tree(void)
{
    static pr_ix_machine mx;
    pr_ix_entry e[4];
    pr_dos16_cpu c;
    const uint16_t S = SP0 - 4u, str = (uint16_t)(S - 22u - 14u); /* BP1081-0Eh */
    int combo;
    for (combo = 0; combo < 2; ++combo) {
        pr_ix_status st;
        make_entries(e, combo, combo, 1);
        e[3] = (pr_ix_entry){"RES_0AF8_0B0B", 0x0AF8, 0x0B0B, 4, PR_IX_VM, NULL, pr_vm_body_res_0af8_0b0b, NULL};
        setup(ram_a, &c, KEY);
        w8(ram_a, CS_U9E, 0x1078, 3);                 /* synthetic Pascal string at CS:1078: length 3 */
        w8(ram_a, CS_U9E, 0x1079, 'x');
        w8(ram_a, CS_U9E, 0x107A, 'y');
        w8(ram_a, CS_U9E, 0x107B, 'z');
        CHECK(pr_ix_init(&mx, ram_a, RAM_SIZE, e, 4, pr_ix_overlay_stubs, pr_ix_overlay_stub_count, segments, 2) == PR_IX_OK);
        st = pr_ix_call_far(&mx, &c, 0x0086, 0x2217);
        CHECK(st == PR_IX_UNKNOWN_TARGET);
        CHECK(mx.edge_count == 4 && !strcmp(mx.edges[3].callee, "RES_0AF8_0B0B"));
        CHECK(mx.stop_seg == 0x00BA && mx.stop_off == 0x16EC);
        CHECK(strstr(mx.report, "OVL_009E_1081 (returns to 4000:10C3) called 00BA:16EC;"));
        CHECK(r8(ram_a, SS_SEG, str) == 3 && r8(ram_a, SS_SEG, (uint16_t)(str + 1u)) == 'x' &&
              r8(ram_a, SS_SEG, (uint16_t)(str + 3u)) == 'z');
        printf("  runtime 0B0B registered (%s): %s\n", combo ? "all vm" : "dos16 + raw", mx.report);
    }
}

int main(void)
{
    ram_a = malloc(RAM_SIZE);
    ram_b = malloc(RAM_SIZE);
    CHECK(ram_a && ram_b);
    printf("dispatcher trial: %zu overlay stub routes\n", pr_ix_overlay_stub_count);
    test_tree_all_interfaces();
    test_callee_result_is_checked();
    test_unknown_target_stops();
    test_runtime_body_extends_tree();
    free(ram_a);
    free(ram_b);
    printf("dispatcher trial: all passed\n");
    return 0;
}
