/* OVL_0025_1CC3: Scale seven unsigned resource words in place.
 * Arguments: a far record pointer and a six-byte Real factor. Each word
 * receives the low 16 bits of the product truncated to a LongInt. */
#include "dos16.h"
#include "poolrad/readable/dos_helpers.h"

DOS16_CALL_FAR(0AF8, 119A)
DOS16_CALL_FAR(0AF8, 1186)
DOS16_CALL_FAR(0AF8, 119E)

enum {
    ARG_RECORD_PTR = 6,
    ARG_FACTOR = 0xA
};

/* U25_ENTRY20_1CC3_CPU: each resource has its own three SYSTEM return IPs. */
struct resource_step {
    uint16_t field;
    uint16_t to_real;
    uint16_t multiply;
    uint16_t truncate;
};

static const struct resource_step resources[] = {
    {0x88, 0x1CD5, 0x1CE3, 0x1CE8},
    {0x8A, 0x1CFF, 0x1D0D, 0x1D12},
    {0x8C, 0x1D29, 0x1D37, 0x1D3C},
    {0x8E, 0x1D53, 0x1D61, 0x1D66},
    {0x90, 0x1D7D, 0x1D8B, 0x1D90},
    {0x92, 0x1DA7, 0x1DB5, 0x1DBA},
    {0x94, 0x1DD1, 0x1DDF, 0x1DE4}
};

static bool scale_resource(machine *m, cpu *c, const struct resource_step *step)
{
    /* Zero-extend the resource to DX:AX for the LongInt-to-Real conversion. */
    dos16_les_di_read_ax(m, c, c->ss, frame_address(c, ARG_RECORD_PTR), step->field);
    c->dx = xor16(c, c->dx, c->dx);
    if (!call_0AF8_119A(m, c, step->to_real))
        return false;

    /* Reload the factor on every multiply: record writes can alias the frame. */
    c->cx = frame_word(m, c, ARG_FACTOR);
    c->si = frame_word(m, c, ARG_FACTOR + 2);
    c->di = frame_word(m, c, ARG_FACTOR + 4);
    if (!call_0AF8_1186(m, c, step->multiply))
        return false;
    if (!call_0AF8_119E(m, c, step->truncate))
        return false;

    dos16_les_di_write_ax(m, c, c->ss, frame_address(c, ARG_RECORD_PTR), step->field);
    return true;
}

static void ovl_0025_1cc3(machine *m, cpu *c)
{
    push16(m, c, c->bp);
    c->bp = c->sp;
    for (unsigned i = 0; i < sizeof resources / sizeof resources[0]; ++i) {
        if (!scale_resource(m, c, &resources[i]))
            return;
    }
    c->bp = pop16(m, c);
    retf(m, c, 0xA);
}

DOS16_HANDLER(pr_scale_record_resource_words_by_real_factor, 0x1CC3u, ovl_0025_1cc3)
