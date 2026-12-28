/* Synthetic outside services only. The area driver and its caller come
 * from the selected library, never from an include of a model source. */
#include "poolrad/game/map_route.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LOAD = 0x1000, DS = LOAD + 0xc7c, SS = LOAD + 0x14f2,
       CALLER = 0x3800, AREA = 0x4000, GEO = 0x50000,
       W0 = 0x60000, W1 = 0x70000, MEMBER = 0x80000 };
static uint8_t mem[PR_DOS16_RAM_SIZE], before[PR_DOS16_RAM_SIZE];
static uint8_t *const d = mem + DS * 16;
static unsigned input, menus, filled, resumed, events, replace, stream;

/* Test-only perturbation, selected by a generated table row in the driver.
 * No map action or outside reply is supplied by this hook. */
static unsigned poison_event;
enum Writeback { NORMAL, CHANGE_KEY, CLEAR_DONE, REFUSE_DISPLAY, TRANSFER_DISPLAY };
static enum Writeback probe;
static uint8_t *exposed;
static unsigned observed;
static uint16_t change[8];
static void perturb(pr_dos16_cpu *c)
{
    c->ax ^= change[0]; c->bx ^= change[1]; c->cx ^= change[2]; c->dx ^= change[3];
    c->si ^= change[4]; c->di ^= change[5]; c->es ^= change[6]; c->flags ^= change[7];
}
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); exit(1); } } while (0)

static unsigned word(const uint8_t *p) { return p[0] | p[1] * 256u; }
static void put(uint8_t *p, unsigned x) { p[0] = (uint8_t)x; p[1] = (uint8_t)(x >> 8); }
static void bind_at(unsigned at, unsigned address)
{
    put(d + at, address & 15);
    put(d + at + 2, address >> 4);
}
static uint8_t *ptr(const uint8_t *p)
{
    unsigned a = 16 * word(p + 2) + word(p);
    CHECK(a + 256 <= sizeof mem);
    return mem + a;
}
enum Scenario { PICK, BUSY, BASH, MISS, KNOCK, EXIT_MENU, END_ONLY, ROUTES };
static enum Scenario scenario;
static const char keys[] = "PPBBKE";
static const char *const choices[] = {"PE", "PE", "BE", "BE", "KE", "PE", "E"};
static unsigned refuse_move, refused_at;
static void refuse_prompt(uint8_t *ext, uint8_t *key, uint8_t *decision)
{
    CHECK(key == ext - 42 && decision == ext + 1);
    refused_at = (unsigned)(ext - mem);
    *key = 'Q';
    *decision = 7;
    *ext = 3;
}
#include "door_services.h"
#ifdef MAP_RETIRE_OBSERVER
/* Instrument only the selected, linked driver. The interval is measured
 * independently and its domain is rechecked before a single perturbation. */
static unsigned edge_number, inject_at, inject_ss, low, high;
static uint32_t random_state;
static void perturb_residue(pr_dos16_cpu *c)
{
    if (++edge_number != inject_at) return;
    CHECK(c->ss == SS && c->ss == inject_ss && c->sp == high);
    CHECK(low >= 0x200 && low < high && high <= 0x4000 && random_state);
    for (unsigned i = low; i < high; ++i) {
        random_state ^= random_state << 13;
        random_state ^= random_state >> 17;
        random_state ^= random_state << 5;
        mem[16 * SS + i] ^= (uint8_t)(1 + random_state % 255);
    }
}
#endif

static void snapshot(unsigned tag, pr_dos16_cpu *c)
{
    if (!stream) return;
#ifdef MAP_RETIRE_OBSERVER
    perturb_residue(c);
#endif
    CHECK(fwrite(&tag, sizeof tag, 1, stdout) == 1);
    CHECK(fwrite(c, sizeof *c, 1, stdout) == 1);
    CHECK(fwrite(mem, sizeof mem, 1, stdout) == 1);
}

#ifdef MAP_RETIRE_OBSERVER
/* Linker probes do not substitute handlers or intercept internal calls. */
#define WATCH_RETURN(name, id)                                                     \
    pr_dos16_handler __real_##name;                                                \
    pr_dos16_status __wrap_##name(uint8_t *ram, size_t length, pr_dos16_cpu *cpu,  \
                                  pr_dos16_call call, void *context)               \
    {                                                                              \
        pr_dos16_status s = __real_##name(ram, length, cpu, call, context);          \
        if (semantic) area_result((id), cpu, s);                                    \
        if (s == PR_DOS16_OK && stream == 2) snapshot(0xfffc0000u | (id), cpu);     \
        return s;                                                                  \
    }
WATCH_RETURN(pr_ovl_0068_0989, 0x0989)
WATCH_RETURN(pr_ovl_0068_0d6d, 0x0d6d)
#undef WATCH_RETURN
#endif

/* All argument widths are bytes. Script, setup, display, resident wait,
 * clock and cleanup are accepted without other side effects. */
static int outside(void *ctx, uint16_t seg, uint16_t off, uint8_t *ram, pr_dos16_cpu *c)
{
    (void)ctx;
    CHECK(ram == mem && c->ss == SS && c->sp >= 0x200 && c->sp < 0x4000);
    const uint8_t *s = mem + 16 * SS + c->sp;
    unsigned ret = word(s), parent = word(s + 2), bytes = 0;
    ++events;
    CHECK(events < 64);
    if (stream && events == poison_event) perturb(c);
    const unsigned id = (unsigned)seg << 16 | off;
    decode(id, s, c, CALL);
    snapshot(id, c);
    if (replace == 1) bind_at(0x6a5c, SS * 16 + 0x3000);
    if (replace == 2) mem[16 * AREA + 0xd4c] = 5;
    /* Separate synthetic callback control, never used for oracle replies.
     * Alter one protected byte at display and stop on its first consumer. */
    if (probe != NORMAL && exposed) {
        CHECK(!observed && input == 1 && events == 8);
        if (probe == CHANGE_KEY) {
            CHECK(parent == CALLER && seg == 0xaf8 && off == 0x182a && ret == 0x33ce);
            CHECK(s[4] == 'Q');
        } else {
            CHECK(probe == CLEAR_DONE && parent == AREA && seg == 0xaf8 &&
                  off == 0xb0b && ret == 0x09b7);
            CHECK(exposed == mem + 16 * SS + c->bp - 3);
            CHECK(exposed[0] == 'H' && exposed[1] == 0);
        }
        ++observed;
        return 0;
    }
    if (probe != NORMAL && parent == AREA && seg == 0xba && off == 0x290b) {
        CHECK(input == 1 && events == 7 && ret == 0x0ba0 && c->bp > 3);
        exposed = mem + 16 * SS + c->bp - 3;
        CHECK(exposed[0] == 'H' && exposed[1] == 1);
        if (probe != CLEAR_DONE) exposed[0] = 'Q';
        if (probe != CHANGE_KEY) exposed[1] = 0;
        if (probe == REFUSE_DISPLAY) return 0;
        if (probe == TRANSFER_DISPLAY) ++c->bp;
    }
    if (parent == CALLER) {
        if (seg == 0x3ca && off == 0x25 && ret == 0x3497) {
            decode(id, s, c, REFUSED);
            ++resumed; /* instruction immediately after 0D6D returned to 3492 */
            return 0;
        }
        if (!seg && off == 0x3171) bytes = 2;
        else if (seg == 0xaf8 && off == 0x182a) {
            bytes = 2;
            unsigned ch = s[4];
            if (ch >= 'a' && ch <= 'z') ch -= 32;
            c->ax = (c->ax & 0xff00u) | ch;
        } else CHECK((seg == 0x2b && off == 0x2f) || (seg == 0xba && off == 0x27d9)
                    || (seg == 0x3ca && off == 0x25));
    } else {
        CHECK(parent == AREA);
        if (seg == 0xaf8 && (off == 0xb0b || off == 0xb98)) {
            uint8_t *dst = ptr(s + 8), *src = ptr(s + 4);
            unsigned n = off == 0xb98 ? dst[0] : 0;
            CHECK(n + src[0] <= 255);
            memmove(dst + n + 1, src + 1, src[0]);
            dst[0] = (uint8_t)(n + src[0]);
            bytes = 4; /* destination stays for the next string consumer */
        } else if (seg == 0xaf8 && off == 0xb25) {
            uint8_t *dst = ptr(s + 6), *src = ptr(s + 10);
            CHECK(src[0] <= word(s + 4));
            memmove(dst, src, src[0] + 1u);
            bytes = 10;
        } else if (seg == 0xaf8 && off == 0xc10) {
            const uint8_t *b = ptr(s + 8);
            CHECK(b[0] == strlen(choices[scenario]) && !memcmp(b+1, choices[scenario], b[0]));
            /* SYSTEM compares the actual Pascal arguments and returns more
             * than ZF (including the right string's segment in ES). Use
             * the linked leaf on the existing frame; it owns RETF 8. */
            pr_system_leaf_cpu state;
            _Static_assert(sizeof state == sizeof *c, "same CPU14 layout");
            memcpy(&state, c, sizeof state);
            CHECK(pr_system_strcmp_0c10(ram, sizeof mem, &state) == PR_SYSTEM_LEAF_RETURNED);
            memcpy(c, &state, sizeof state);
            ++menus;
            decode(id, s, c, COMPLETED);
            if (stream == 2) snapshot(0xfffd0000u | events, c);
            return 1;
        } else if (seg == 0x3c5 && off == 0x2a) {
            CHECK(input < 2 && (input == 0 || menus == 1));
            if (refuse_move && input) {
                uint8_t *frame = mem + 16 * SS + c->bp;
                refuse_prompt(ptr(s + 4), frame - 44, frame - 1);
                return 0;
            }
            *ptr(s + 4) = input == 0;
            /* U03B0:06E9 reloads the far out-flag pointer before RETF.
             * Preserve its actual segment even for equivalent aliases. */
            c->es = (uint16_t)word(s + 6);
            c->ax = (c->ax & 0xff00u) | (input++ ? keys[scenario] : 'H');
            bytes = 22;
        } else if (seg == 0xaf8 && off == 0x16a8) {
            CHECK(ptr(s + 8) == d + 0x6dde && word(s + 6) == 3);
            memset(ptr(s + 8), s[4], word(s + 6));
            ++filled;
            bytes = 8;
        } else if (seg == 0x8ae && off == 0xdc) bytes = 2;
        else if ((seg == 0x8c && off == 0x25) || (seg == 0x3d0 && off == 0x2f) ||
                 (seg == 0x464 && off == 0x2595)) bytes = 4;
        else CHECK(seg == 0xba && off == 0x290b);
    }
    c->ip = ret;
    c->cs = parent;
    c->sp += 4 + bytes;
    decode(id, s, c, COMPLETED);
    if (stream == 2) snapshot(0xfffd0000u | events, c);
    return 1;
}

static pr_dos16_cpu prepare(unsigned busy)
{
    memset(mem, 0, sizeof mem);
    input = menus = filled = resumed = events = replace = 0;
    bind_at(0x49d2, W0);
    bind_at(0x49d6, W1);
    bind_at(0x6a5c, GEO);
    bind_at(0x5d92, MEMBER);
    bind_at(0x5d96, MEMBER);
    d[0x49f8] = d[0x49fa] = d[0x84e4] = d[0x6ddf] = 1;
    d[0x6aad] = 3; d[0x6aae] = 4; d[0x6aaf] = 2;
    d[0x2738] = 1;
    mem[GEO + 0x43] = 1;
    mem[GEO + 0x44] = 9;
    mem[GEO + 0x244] = 0x51;
    mem[GEO + 0x343] = 8;
    mem[GEO + 0x344] = 0xff;
    mem[MEMBER + 0x9c] = 1;
    mem[MEMBER + 0x78] = 100;
    mem[MEMBER + 0x10c] = busy;
    put(d + 0x4428, 0x5678); put(d + 0x442a, 0x1234);
    uint8_t *area = mem + 16 * AREA;
    area[0xd51] = area[0xd5e] = 1;
    area[0xd52] = 'P'; area[0xd5f] = 'E';
    return (pr_dos16_cpu){.ss=SS,.sp=0x3ef0,.ds=DS,.cs=CALLER,.ip=0x32f8,.flags=2};
}

int main(int argc, char **argv)
{
    pr_map_binding b = {.load=LOAD,.area_cs=AREA,.geo={GEO,1024},
        .window={{W0,2048},{W1,2048}},.member={MEMBER,285},.outside=outside,.services=&services};
#ifdef MAP_RETIRE_OBSERVER
    semantic = argc == 2 && !strcmp(argv[1], "--semantic");
#else
    (void)area_result;
#endif
    if (argc == 2 && !strcmp(argv[1], "--guards")) {
        for (unsigned i = 0; i < 6; ++i) {
            pr_dos16_cpu c = prepare(0), original = c;
            pr_map_binding bad = b;
            if (i == 0) mem[16 * AREA + 0xd4c] = 5;
            if (i == 1) mem[16 * AREA + 0xd64] = 9;
            if (i == 2) d[0x4b6] = 34;
            if (i == 3) bad.area_cs = SS;
            if (i == 4) bad.area_cs = (GEO - 0xd50) / 16;
            if (i == 5) bad.area_cs = 0xffff;
            memcpy(before, mem, sizeof mem);
            pr_map_result s = pr_map_explore(&bad, mem, sizeof mem, &c);
            CHECK(s == (i == 3 ? PR_MAP_STACK : i == 4 ? PR_MAP_POINTER : PR_MAP_INVALID));
            CHECK(!events && !memcmp(before, mem, sizeof mem) && !memcmp(&original, &c, sizeof c));
        }
        pr_dos16_cpu c = prepare(0);
        replace = 2;
        CHECK(pr_map_explore(&b, mem, sizeof mem, &c) == PR_MAP_INVALID && events == 1);
        c = prepare(0);
        refuse_move = 1;
        CHECK(pr_map_explore(&b, mem, sizeof mem, &c) == PR_MAP_REFUSED && !resumed);
        CHECK(refused_at && mem[refused_at-42] == 'Q' && mem[refused_at] == 3 &&
              mem[refused_at+1] == 7 && input == 1 && menus == 1 && !filled);
        fprintf(stderr, "six literal rejections, revalidation and refused movement writes passed\n");
        return 0;
    }
    if (argc == 2 && !strcmp(argv[1], "--writeback")) {
        for (probe = CHANGE_KEY; probe <= TRANSFER_DISPLAY; ++probe) {
            pr_dos16_cpu c = prepare(0);
            observed = 0;
            exposed = NULL;
            pr_map_result status = pr_map_explore(&b, mem, sizeof mem, &c);
            CHECK(status == (probe == TRANSFER_DISPLAY ? PR_MAP_TRANSFER : PR_MAP_REFUSED));
            CHECK(exposed && observed == (unsigned)(probe <= CLEAR_DONE));
            CHECK(events == 7 + observed && input == 1 && !menus && !resumed);
            CHECK(exposed[0] == (probe == CLEAR_DONE ? 'H' : 'Q'));
            CHECK(exposed[1] == (probe == CHANGE_KEY ? 1 : 0));
            fprintf(stderr, "writeback probe=%u key=%02X done=%u observed=%u status=%d\n",
                    (unsigned)probe, exposed[0], exposed[1], observed, status);
        }
        return 0;
    }
    for (int i = 0; i < 4; ++i) {
        pr_dos16_cpu c = prepare(0), original = c;
        pr_map_binding bad = b;
        if (!i) bad.geo.length = 0;
        if (i == 1) bad.window[1].start = SS * 16 + 0x3000;
        if (i == 2) bind_at(0x6a5c, W0);
        if (i == 3) mem[MEMBER + 0x104] = 1;
        memcpy(before, mem, sizeof mem);
        pr_map_result s = pr_map_explore(&bad, mem, sizeof mem, &c);
        CHECK(s == (i == 0 ? PR_MAP_INVALID : i == 1 ? PR_MAP_STACK : PR_MAP_POINTER));
        CHECK(!events && !memcmp(before, mem, sizeof mem) && !memcmp(&original, &c, sizeof c));
        fprintf(stderr, "expected entry rejection %d: %d before mutation\n", i, s);
    }
    pr_dos16_cpu changed = prepare(0);
    replace = 1;
    CHECK(pr_map_explore(&b, mem, sizeof mem, &changed) == PR_MAP_POINTER && events == 1);
    stream = argc == 2 && !strcmp(argv[1], "--stream");
    if ((argc == 2 || argc == 11) && !strcmp(argv[1], "--edges")) {
        stream = 2;
        if (argc == 11) {
            poison_event = (unsigned)strtoul(argv[2], NULL, 10);
            for (unsigned j = 0; j < 8; ++j)
                change[j] = (uint16_t)strtoul(argv[3+j], NULL, 16);
            CHECK(!(change[7] & ~0x0cd5u));
        }
    }
#ifdef MAP_RETIRE_OBSERVER
    if (argc == 7 && !strcmp(argv[1], "--retired")) {
        stream = 2;
        inject_at = (unsigned)strtoul(argv[2], NULL, 0);
        inject_ss = (unsigned)strtoul(argv[3], NULL, 0);
        low = (unsigned)strtoul(argv[4], NULL, 0);
        high = (unsigned)strtoul(argv[5], NULL, 0);
        random_state = (uint32_t)strtoul(argv[6], NULL, 0);
        CHECK(inject_at);
    }
#endif
    /* Keep the earlier two raw diagnostic streams unchanged. */
    for (scenario = PICK; scenario < (semantic ? ROUTES : BASH); ++scenario) {
        pr_dos16_cpu c = prepare(scenario == BUSY);
        const int bash = scenario == BASH || scenario == MISS;
        const int marks = scenario == PICK || scenario == BASH;
        const int moved = marks || scenario == KNOCK;
        if (bash || scenario == KNOCK || scenario == END_ONLY) d[0x6ddf] = 0;
        if (bash) {
            d[0x6dde] = 1;
            mem[16 * AREA + 0xd4c] = 1;
            mem[16 * AREA + 0xd4d] = 'B';
            mem[GEO + 0x343] = 12;
            /* 1d6 = 4. Same door and seed; inclusive limit 4 versus 3. */
            mem[MEMBER + 0x10] = scenario == BASH ? 0x15 : 0x14;
        }
        if (scenario == KNOCK) {
            d[0x6de0] = 1;
            mem[16 * AREA + 0xd57] = 1;
            mem[16 * AREA + 0xd58] = 'K';
            mem[MEMBER + 0x17] = mem[MEMBER + 0x18] = 0x1f;
        }
        if (semantic) emit(scenario, SCENARIO);
        snapshot(0xffffff00u + scenario, &c);
        pr_map_result s = pr_map_explore(&b, mem, sizeof mem, &c);
        if (semantic) { byte_arg(s); emit(scenario, ROUTE_RESULT); }
        snapshot(0xfffffe00u + scenario, &c);
        fprintf(stderr, "scenario=%u status=%d events=%u keys=%u menu=%u resume=%u seed=%04X%04X fields=%02X/%02X xy=%u,%u cache=%02X/%02X\n",
            (unsigned)scenario,s,events,input,menus,resumed,word(d+0x442a),word(d+0x4428),mem[GEO+0x343],mem[GEO+0x344],
            d[0x6aad],d[0x6aae],d[0x6ab0],d[0x6ab1]);
        CHECK(s == PR_MAP_REFUSED && resumed == 1 && menus == 1);
        CHECK(input == (scenario == END_ONLY ? 1u : 2u));
        CHECK(word(d+0x4428) == (scenario <= MISS ? 0x9059 : 0x5678));
        CHECK(word(d+0x442a) == (scenario <= MISS ? 0xcb5b : 0x1234));
        CHECK(mem[GEO+0x343] == (marks ? 4 : bash ? 12 : scenario == END_ONLY ? 0 : 8));
        CHECK(mem[GEO+0x344] == (marks ? 0x7f : 0xff));
        if (scenario == KNOCK) CHECK(!mem[MEMBER+0x17] && mem[MEMBER+0x18] == 0x1f);
        CHECK(d[0x6aad] == (moved ? 4 : 3) && d[0x6aae] == 4 && filled == (unsigned)moved);
        CHECK(d[0x6ab0] == (moved ? 9 : 0) && d[0x6ab1] == (moved ? 0x51 : 0));
        CHECK(d[0x6b00] == 255 && d[0x6b05] == 255);
    }
}
