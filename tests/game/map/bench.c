/* Diagnostic only: median process CPU time, not a performance gate. */
#include "abi.h"
#include "portable_abi.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

pr_dos16_handler trial_grid, trial_injected;

enum { MAIN, TYPED, ADAPTED, MODES, N = 200000, ROUNDS = 5 };
static uint8_t ram[PR_DOS16_RAM_SIZE], data[1024], zero[256];
static const MapView view = {1, data, data + 256, data + 768};
static const pr_u3bd_field_state field = {1, data, 0xa5};
static const pr_u3bd_nibble_state nibble = {1, data, 0xa5};

/* Same one-record success path for all three scans. The two DOS16
 * runners call the baseline portable field and two no-op 0109s. */
static int outside(void *ctx, uint16_t seg, uint16_t off, uint8_t *memory, cpu *c)
{
    (void)ctx;
    machine m = {.ram = memory};
    if (seg == 0x03d5 && off == 0x2f) {
        uint8_t result;
        assert(pr_u3bd_entry3(&field, rd8(&m, c->ss, c->sp + 8),
                              rd8(&m, c->ss, c->sp + 6), rd8(&m, c->ss, c->sp + 4),
                              &result, NULL) == PR_U3BD_FIELD_OK);
        set_al(c, result);
    } else {
        assert(!seg && off == 0x0109);
    }
    retf(&m, c, 6);
    return 1;
}

static MapFields fields(void *ctx, MapLink link)
{
    (void)ctx;
    assert(link == 1);
    return (MapFields){0x19, 0};
}

static MapLink next(void *ctx, MapLink link)
{
    (void)ctx;
    assert(link == 1);
    return 0;
}

static bool position(void *ctx, int16_t x, int16_t y, uint8_t facing)
{
    (void)ctx;
    (void)x;
    (void)y;
    (void)facing;
    return true;
}

static unsigned sample(int which, int mode)
{
    unsigned sum = 0;
    cpu c = {.ss = 0x4000, .ds = 0x2000};
    machine m = {.ram = ram};
    MapAccess access = {NULL, fields, next, NULL, position};
    MapScan scan = {.view = view, .residue = 0xa5, .indexed_2736 = zero, .indexed_273f = zero};
    wr16(&m, c.ds, 0x5d96, 1);
    wr8(&m, 0, 1 + 0x10, 0x19);
    for (unsigned i = 0; i < N; ++i) {
        PartyPosition p = {(int8_t)((int)(i % 32) - 8), (i / 32) % 16, (i / 512) % 8};
        uint8_t value = 0;
        if (which == 1 || which == 2) {
            if (mode == TYPED) {
                value = which == 1 ? map_nibble(&view, p, 0xa5).value : map_field(&view, p, 0xa5).value;
            } else if (which == 1) {
                (mode == MAIN ? pr_u3bd_entry2 : trial_047b)(&nibble, p.x, p.y, p.facing, &value, NULL);
            } else {
                (mode == MAIN ? pr_u3bd_entry3 : trial_0350)(&field, p.x, p.y, p.facing, &value, NULL);
            }
        } else if (!which) {
            if (mode == TYPED) {
                value = map_in_grid(p.x, p.y);
            } else {
                c.sp = 0x8000;
                c.ip = 0x031f;
                wr8(&m, c.ss, c.sp + 6, p.x);
                wr8(&m, c.ss, c.sp + 4, p.y);
                pr_dos16_handler *f = mode == MAIN ? pr_ovl_03bd_031f : trial_grid;
                assert(f(ram, sizeof ram, &c, outside, NULL) == PR_DOS16_OK);
                value = get_al(&c);
            }
        } else {
            p.facing &= 6;
            if (mode == TYPED) {
                scan.current = 1;
                scan.party = p;
                assert(map_scan(&scan, &access) == SCAN_COMPLETE);
                value = scan.found;
            } else {
                c.sp = 0x8000;
                c.ip = 0x0294;
                wr8(&m, c.ds, 0x6aad, p.x);
                wr8(&m, c.ds, 0x6aae, p.y);
                wr8(&m, c.ds, 0x6aaf, p.facing);
                pr_dos16_handler *f = mode == MAIN ? pr_ovl_0068_0294 : trial_injected;
                assert(f(ram, sizeof ram, &c, outside, NULL) == PR_DOS16_OK);
                value = get_al(&c);
            }
        }
        sum += value;
    }
    return sum;
}

int main(void)
{
    const char *names[] = {"031F", "047B", "0350", "0294"};
    memset(data, 0xff, sizeof data);
    puts("CPU ns/call: main, direct typed, adapted");
    for (int routine = 0; routine < 4; ++routine) {
        double times[MODES][ROUNDS];
        unsigned reference = 0;
        for (int r = 0; r < ROUNDS; ++r) {
            for (int k = 0; k < MODES; ++k) {
                int mode = (k + r) % MODES;
                clock_t start = clock();
                unsigned sum = sample(routine, mode);
                double ns = (double)(clock() - start) * 1e9 / CLOCKS_PER_SEC / N;
                if (!r && !k) reference = sum;
                assert(sum == reference);
                int j = r;
                while (j && times[mode][j - 1] > ns) {
                    times[mode][j] = times[mode][j - 1];
                    --j;
                }
                times[mode][j] = ns;
            }
        }
        printf("%s (sum %u)", names[routine], reference);
        for (int mode = 0; mode < MODES; ++mode) printf(" %.2f", times[mode][ROUNDS / 2]);
        puts("");
    }
    return 0;
}
