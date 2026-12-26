/* The registered pairs. To add one, copy a block below: an entry builder, two run functions (old adapter, new handler), a
 * cmp_pair, and a line in cmp_all_pairs. See docs/integration/CONVERT.md step 5. */
#include <string.h>

#include "compare.h"
#include "poolrad/recovered/overlay_u3bd_entry1_0155_cpu.h"
#include "poolrad/recovered/overlay_u1c_search_2dd3_cpu.h"
#include "../../../src/integration/convert/convert_examples.h"

/* ---- OVL_03BD_0155: four argument bytes to DS:6A60..6A63; a leaf, no outside call -------------------------------------------- */
_Static_assert(sizeof(pr_u3bd_0155_cpu) == sizeof(pr_dos16_cpu), "the old struct has the same 14 words");

#define U3BD_SS 0x2000u
#define U3BD_DS 0x1000u

static void entry_0155(uint8_t *ram, pr_dos16_cpu *c, uint32_t seed, unsigned variant)
{
    uint32_t s = seed * 40503u + variant;
    uint16_t sp, ds = U3BD_DS;
    unsigned k;
    cmp_fill_random(ram, seed);
    switch (variant) {
    case 1: sp = (uint16_t)(0x6A60u - 0x0Au); ds = U3BD_SS; break;   /* DS:6A60 on the first argument slot */
    case 2: sp = (uint16_t)(0x6A60u - 0x08u); ds = U3BD_SS; break;   /* on the second: its reload sees the first store */
    case 3: sp = (uint16_t)(0x6A60u - 0x06u); ds = U3BD_SS; break;
    case 4: sp = (uint16_t)(0x6A60u - 0x04u); ds = U3BD_SS; break;
    case 5: sp = 0x6A60u; ds = U3BD_SS; break;                       /* on the return IP: the stores replace the return address */
    case 6: sp = 0x6A5Eu; ds = U3BD_SS; break;                       /* on the saved CS slot's neighbour */
    default: sp = (uint16_t)(0x0100u + (cmp_rand(&s) % 0xF000u)); break;
    }
    memset(c, 0, sizeof *c);
    c->ax = (uint16_t)cmp_rand(&s); c->bx = (uint16_t)cmp_rand(&s); c->cx = (uint16_t)cmp_rand(&s); c->dx = (uint16_t)cmp_rand(&s);
    c->si = (uint16_t)cmp_rand(&s); c->di = (uint16_t)cmp_rand(&s); c->es = (uint16_t)cmp_rand(&s); c->bp = (uint16_t)cmp_rand(&s);
    c->cs = 0x6000u; c->ip = 0x0155u; c->ds = ds; c->ss = U3BD_SS; c->sp = sp;
    c->flags = (uint16_t)((cmp_rand(&s) & 0x08D5u) | 0x0202u);
    cmp_put16(ram, U3BD_SS, sp, 0x9000u);                             /* return IP */
    cmp_put16(ram, U3BD_SS, (uint16_t)(sp + 2u), 0x8000u);            /* return CS */
    for (k = 0; k < 4; ++k)
        cmp_put16(ram, U3BD_SS, (uint16_t)(sp + 4u + 2u * k), (uint16_t)cmp_rand(&s));
}

static int run_old_0155(uint8_t *ram, pr_dos16_cpu *c, cmp_trace *t, const cmp_pair *p)
{
    pr_u3bd_0155_cpu o;
    size_t budget = 1000;
    pr_u3bd_0155_status st;
    (void)t; (void)p;
    memcpy(&o, c, sizeof o);
    st = pr_u3bd_entry1_0155_cpu(ram, PR_U3BD_0155_RAM_SIZE, &o, &budget);
    memcpy(c, &o, sizeof o);
    if (st == PR_U3BD_0155_ARGUMENT)
        return 1;                      /* SP outside [0002h,FFF4h]: the old model refuses, the original has no such check */
    /* RETURNED and TRANSFER both leave the machine as the original does; the state is compared either way */
    return (st == PR_U3BD_0155_RETURNED || st == PR_U3BD_0155_TRANSFER) ? 0 : -1;
}

/* The new side's outside-call callback is the shared fake callee. */
typedef struct { cmp_trace *t; const cmp_pair *p; } ctx_t;
static int call_cb(void *context, uint16_t seg, uint16_t off, uint8_t *ram, pr_dos16_cpu *cpu)
{
    ctx_t *x = context;
    return cmp_fake_call(x->t, x->p, seg, off, ram, cpu);
}

static int run_new_0155(uint8_t *ram, pr_dos16_cpu *c, cmp_trace *t, const cmp_pair *p)
{
    ctx_t x = {t, p};
    return pr_ovl_03bd_0155(ram, PR_DOS16_RAM_SIZE, c, call_cb, &x) == PR_DOS16_OK ? 0 : -1;
}

static const cmp_pair pair_0155 = {"OVL_03BD_0155", NULL, 0, 7, entry_0155, run_old_0155, run_new_0155};



/* ---- OVL_001C_2DD3: four outside calls; a pair that already exists in src/recovered (old model + DOS16 handler), used here to
 * prove the call comparison on real routines. The old model's callback gets a target enum; the DOS16 handler's gets seg:off. -------- */
_Static_assert(sizeof(pr_u1c_3171_cpu) == sizeof(pr_dos16_cpu), "the old struct has the same 14 words");
pr_dos16_handler pr_ovl_001c_2dd3;

enum { W_CS = 0x6000, SEL_MENU = 0x1111, SEL_LOAD = 0x2222, SEL_VIEW = 0x3333 };
static const cmp_callee callees_2dd3[] = {{0x0000, 0x3171, 2, 0}, {0x0075, 0x0025, 4, 1}, {0x00BA, 0x27D9, 0, 0}, {0x03CA, 0x0025, 0, 0}};

static void entry_2dd3(uint8_t *ram, pr_dos16_cpu *c, uint32_t seed, unsigned variant)
{
    uint32_t s = seed * 7919u + variant;
    uint16_t sp = (uint16_t)(0x0200u + (cmp_rand(&s) % 0xE000u));
    cmp_fill_random(ram, seed);
    memset(c, 0, sizeof *c);
    c->ax = (uint16_t)cmp_rand(&s); c->bx = (uint16_t)cmp_rand(&s); c->cx = (uint16_t)cmp_rand(&s); c->dx = (uint16_t)cmp_rand(&s);
    c->si = (uint16_t)cmp_rand(&s); c->di = (uint16_t)cmp_rand(&s); c->es = (uint16_t)cmp_rand(&s); c->bp = (uint16_t)cmp_rand(&s);
    c->cs = W_CS; c->ip = 0x2DD3u; c->ds = 0x1000u; c->ss = 0x2000u; c->sp = sp;
    c->flags = (uint16_t)((cmp_rand(&s) & 0x08D5u) | 0x0202u);
    cmp_put16(ram, c->ss, sp, 0x9000u);
    cmp_put16(ram, c->ss, (uint16_t)(sp + 2u), 0x8000u);
    /* the loaded segment words the DOS16 form reads from the code image: the last word of each far call */
    cmp_put16(ram, W_CS, 0x2DEDu, SEL_MENU);
    cmp_put16(ram, W_CS, 0x2DF8u, SEL_LOAD);
    cmp_put16(ram, W_CS, 0x2E05u, SEL_VIEW);
    if (variant == 1)                        /* the menu result byte at SS:[BP-1] is set by a callee in the original; here the RAM decides */
        ram[(((size_t)c->ds << 4) + 0x49E7u) & (PR_DOS16_RAM_SIZE - 1u)] = 0u;
}

typedef struct { cmp_trace *t; const cmp_pair *p; } old_ctx_t;
static int old_call_2dd3(void *context, pr_u1c_2dd3_target target, uint8_t *ram, size_t ram_size, pr_u1c_3171_cpu *cpu)
{
    old_ctx_t *x = context;
    static const uint16_t seg[] = {0x0000, 0x0075, 0x00BA, 0x03CA}, off[] = {0x3171, 0x0025, 0x27D9, 0x0025};
    pr_dos16_cpu d;
    int ok;
    (void)ram_size;
    memcpy(&d, cpu, sizeof d);
    ok = cmp_fake_call(x->t, x->p, seg[target], off[target], ram, &d);
    memcpy(cpu, &d, sizeof d);
    return ok ? 0 : 1;
}

static int run_old_2dd3(uint8_t *ram, pr_dos16_cpu *c, cmp_trace *t, const cmp_pair *p)
{
    pr_u1c_3171_cpu o;
    old_ctx_t x = {t, p};
    pr_u1c_2dd3_io io = {SEL_MENU, SEL_LOAD, SEL_VIEW, &x, old_call_2dd3};
    pr_u1c_2dd3_status st;
    memcpy(&o, c, sizeof o);
    st = pr_u1c_search_2dd3_cpu(ram, PR_U1C_2DD3_RAM_SIZE, &o, &io);
    memcpy(c, &o, sizeof o);
    return (st == PR_U1C_2DD3_RETURNED || st == PR_U1C_2DD3_TRANSFER) ? 0 : -1;
}

static int run_new_2dd3(uint8_t *ram, pr_dos16_cpu *c, cmp_trace *t, const cmp_pair *p)
{
    ctx_t x = {t, p};
    return pr_ovl_001c_2dd3(ram, PR_DOS16_RAM_SIZE, c, call_cb, &x) == PR_DOS16_OK ? 0 : -1;
}

static const cmp_pair pair_2dd3 = {"OVL_001C_2DD3", callees_2dd3, 4, 2, entry_2dd3, run_old_2dd3, run_new_2dd3};

const cmp_pair *const cmp_all_pairs[] = {&pair_0155, &pair_2dd3, NULL};
