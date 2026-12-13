/* Generated U1C [0126,01A3), one case per instruction. See docs/re/OVL_001C_0126_CPU.md. */
#include "poolrad/recovered/overlay_u1c_ecl_compare_0126_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0126_##s
typedef pr_u1c_0126_status pr_status_t;
typedef pr_u1c_0126_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0126_env *env;
    pr_u1c_0126_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_1815_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_18eb_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_0b25_cpu), "CPU14 layout");
static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(const uint8_t *b, size_t at) { return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u)); }
static uint8_t rd8(const uint8_t *b, uint16_t seg, uint16_t off) { return b[physical(seg, off)]; }
static uint16_t rd16(const uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
static void wr16(uint8_t *b, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t at = physical(seg, off);
    b[at] = (uint8_t)v; b[(at + 1u) & MASK] = (uint8_t)(v >> 8u);
}
static void push(uint8_t *b, pr_cpu_t *c, uint16_t v) { c->sp = (uint16_t)(c->sp - 2u); wr16(b, c->ss, c->sp, v); }
static uint16_t pop(uint8_t *b, pr_cpu_t *c) { uint16_t v = rd16(b, c->ss, c->sp); c->sp = (uint16_t)(c->sp + 2u); return v; }
static void szp(pr_cpu_t *c, uint16_t r, unsigned bits)
{
    uint8_t p = (uint8_t)r;
    p ^= (uint8_t)(p >> 4u); p ^= (uint8_t)(p >> 2u); p ^= (uint8_t)(p >> 1u);
    if ((p & 1u) == 0u) c->flags |= 0x04u;
    if ((r & (bits == 8u ? 0xFFu : 0xFFFFu)) == 0u) c->flags |= 0x40u;
    if (r & (bits == 8u ? 0x80u : 0x8000u)) c->flags |= 0x80u;
}
static uint16_t arith(pr_cpu_t *c, uint16_t l, uint16_t r, unsigned carry, unsigned bits, unsigned sub)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u;
    uint32_t wide = sub ? (uint32_t)l - r - carry : (uint32_t)l + r + carry;
    uint16_t res = (uint16_t)(wide & mask);
    c->flags &= (uint16_t)~0x08D5u;
    if (sub ? (uint32_t)l < (uint32_t)r + carry : wide > mask) c->flags |= 1u;
    if ((l ^ r ^ res) & 0x10u) c->flags |= 0x10u;
    if ((sub ? (l ^ r) & (l ^ res) : (uint16_t)~(l ^ r) & (l ^ res)) & sign) c->flags |= 0x800u;
    szp(c, res, bits); return res;
}
/* INC/DEC: CF kept; AF from the low nibble; OF on the signed boundary; SZP from the result. */
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is MSB(v<<(n-1)) ^
 * MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR; AF := 1 for a nonzero count (pinned). */
/* MUL r/m16 (pinned MULW): DX:AX := AX * src; CF = OF = (DX != 0); SF/AF kept; ZF from AX; PF from all of DX:AX. */


static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the far frame pushed and CS:IP at the stub. A non-success status keeps the CPU as the callee
 * left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
/* The loaded overlay stub at CS:IP must be EA <entry> <segment>; follow it (the far JMP pushes nothing). */
static int stub(const uint8_t *b, pr_cpu_t *c, uint16_t entry)
{
    uint16_t s = c->cs, at = c->ip;
    if (!plain_segment(s) || rd8(b, s, at) != 0xEAu || rd16(b, s, (uint16_t)(at + 1u)) != entry) return 0;
    c->cs = rd16(b, s, (uint16_t)(at + 3u)); c->ip = entry; return 1;
}
static int call_loader_0000(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0000u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_load_operands_0000(b, RAM_SIZE, &in, r->env->system_cs, r->env->max_operands, r->env->max_string_iterations);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_0000_OK) return 0;
    return stop(r, s, s == PR_U25_0000_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_slot_0136(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_slot_value_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0136u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_slot_value_0136(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_SLOT_VALUE_OK) return 0;
    return stop(r, s, s == PR_U25_SLOT_VALUE_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}

/* U25:1815 compares the two local strings; the host budget counts 1815 instructions. A 255-byte compare needs a few
 * thousand, so a budget of 65536 only stops a corrupted or runaway state (LIMIT -> CALLEE). */
#define COMPARE_BUDGET 65536u
static int call_strcmp_1815(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_1815_cpu in; int s; size_t budget = COMPARE_BUDGET; enter(b, c, r);
    if (!stub(b, c, 0x1815u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_compare_strings_1815_cpu(b, RAM_SIZE, &in, &budget);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_1815_RETURNED) return 0;
    return stop(r, s, s == PR_U25_1815_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_wordcmp_18eb(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_18eb_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x18EBu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_compare_words_18eb_cpu(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_18EB_RETURNED) return 0;
    return stop(r, s, s == PR_U25_18EB_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
/* SYSTEM StrStore 0B25 is a direct far call into the loaded SYSTEM segment (no overlay stub). */
static int call_strstore_0b25(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_0b25_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in);
    s = (int)pr_system_strstore_0b25(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    return s != PR_SYSTEM_0B25_RETURNED ? stop(r, s, STATUS(CALLEE)) : 0;
}

pr_u1c_0126_status pr_u1c_ecl_compare_0126_cpu(uint8_t *b, size_t ram_size, pr_u1c_0126_cpu *c,
                                             const pr_u1c_0126_env *env, pr_u1c_0126_diagnostic *d)
{
    pr_u1c_0126_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    /* No backward jump in this body: no loop budget. */
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0126u ||
        c->sp < PR_U1C_0126_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0126: push(b,c,c->bp);c->ip=0x0127u;break; /* push bp */
        case 0x0127: c->bp=(uint16_t)(c->sp);c->ip=0x0129u;break; /* mov bp, sp */
        case 0x0129: c->sp=(uint16_t)(arith(c,c->sp,0x0204u,0u,16u,1u));c->ip=0x012Du;break; /* sub sp, 0x204 */
        case 0x012D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x012Fu;break; /* mov al, 2 */
        case 0x012F: push(b,c,c->ax);c->ip=0x0130u;break; /* push ax */
        case 0x0130: push(b,c,c->cs);push(b,c,0x0135u);c->cs=rd16(b,c->cs,0x0133u);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0135u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x0135: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x7006u)),0x80u,0u,8u,1u);c->ip=0x013Au;break; /* cmp byte ptr [0x7006], 0x80 */
        case 0x013A: if(!(c->flags&1u)){c->ip=0x0143u;}else c->ip=0x013Cu;break; /* jae 0x143 */
        case 0x013C: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x7007u)),0x80u,0u,8u,1u);c->ip=0x0141u;break; /* cmp byte ptr [0x7007], 0x80 */
        case 0x0141: if((c->flags&1u)){c->ip=0x017Eu;}else c->ip=0x0143u;break; /* jb 0x17e */
        case 0x0143: c->di=(uint16_t)(0x70C8u);c->ip=0x0146u;break; /* mov di, 0x70c8 */
        case 0x0146: push(b,c,c->ds);c->ip=0x0147u;break; /* push ds */
        case 0x0147: push(b,c,c->di);c->ip=0x0148u;break; /* push di */
        case 0x0148: c->di=(uint16_t)(c->bp+0xFEFCu);c->ip=0x014Cu;break; /* lea di, [bp - 0x104] */
        case 0x014C: push(b,c,c->ss);c->ip=0x014Du;break; /* push ss */
        case 0x014D: push(b,c,c->di);c->ip=0x014Eu;break; /* push di */
        case 0x014E: c->ax=(uint16_t)(0x00FFu);c->ip=0x0151u;break; /* mov ax, 0xff */
        case 0x0151: push(b,c,c->ax);c->ip=0x0152u;break; /* push ax */
        case 0x0152: push(b,c,c->cs);push(b,c,0x0157u);c->cs=rd16(b,c->cs,0x0155u);c->ip=0x0B25u;{int s=call_strstore_0b25(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0157u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb25 */
        case 0x0157: c->di=(uint16_t)(0x71C8u);c->ip=0x015Au;break; /* mov di, 0x71c8 */
        case 0x015A: push(b,c,c->ds);c->ip=0x015Bu;break; /* push ds */
        case 0x015B: push(b,c,c->di);c->ip=0x015Cu;break; /* push di */
        case 0x015C: c->di=(uint16_t)(c->bp+0xFDFCu);c->ip=0x0160u;break; /* lea di, [bp - 0x204] */
        case 0x0160: push(b,c,c->ss);c->ip=0x0161u;break; /* push ss */
        case 0x0161: push(b,c,c->di);c->ip=0x0162u;break; /* push di */
        case 0x0162: c->ax=(uint16_t)(0x00FFu);c->ip=0x0165u;break; /* mov ax, 0xff */
        case 0x0165: push(b,c,c->ax);c->ip=0x0166u;break; /* push ax */
        case 0x0166: push(b,c,c->cs);push(b,c,0x016Bu);c->cs=rd16(b,c->cs,0x0169u);c->ip=0x0B25u;{int s=call_strstore_0b25(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x016Bu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb25 */
        case 0x016B: c->di=(uint16_t)(c->bp+0xFEFCu);c->ip=0x016Fu;break; /* lea di, [bp - 0x104] */
        case 0x016F: push(b,c,c->ss);c->ip=0x0170u;break; /* push ss */
        case 0x0170: push(b,c,c->di);c->ip=0x0171u;break; /* push di */
        case 0x0171: c->di=(uint16_t)(c->bp+0xFDFCu);c->ip=0x0175u;break; /* lea di, [bp - 0x204] */
        case 0x0175: push(b,c,c->ss);c->ip=0x0176u;break; /* push ss */
        case 0x0176: push(b,c,c->di);c->ip=0x0177u;break; /* push di */
        case 0x0177: push(b,c,c->cs);push(b,c,0x017Cu);c->cs=rd16(b,c->cs,0x017Au);c->ip=0x006Bu;{int s=call_strcmp_1815(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x017Cu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x6b */
        case 0x017C: c->ip=0x019Fu;break; /* jmp 0x19f */
        case 0x017E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0180u;break; /* mov al, 1 */
        case 0x0180: push(b,c,c->ax);c->ip=0x0181u;break; /* push ax */
        case 0x0181: push(b,c,c->cs);push(b,c,0x0186u);c->cs=rd16(b,c->cs,0x0184u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0186u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x0186: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x0189u;break; /* mov word ptr [bp - 2], ax */
        case 0x0189: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x018Bu;break; /* mov al, 2 */
        case 0x018B: push(b,c,c->ax);c->ip=0x018Cu;break; /* push ax */
        case 0x018C: push(b,c,c->cs);push(b,c,0x0191u);c->cs=rd16(b,c->cs,0x018Fu);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0191u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x0191: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0194u;break; /* mov word ptr [bp - 4], ax */
        case 0x0194: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0197u;break; /* push word ptr [bp - 2] */
        case 0x0197: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x019Au;break; /* push word ptr [bp - 4] */
        case 0x019A: push(b,c,c->cs);push(b,c,0x019Fu);c->cs=rd16(b,c->cs,0x019Du);c->ip=0x0070u;{int s=call_wordcmp_18eb(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x019Fu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x70 */
        case 0x019F: c->sp=(uint16_t)(c->bp);c->ip=0x01A1u;break; /* mov sp, bp */
        case 0x01A1: c->bp=(uint16_t)(pop(b,c));c->ip=0x01A2u;break; /* pop bp */
        case 0x01A2: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
