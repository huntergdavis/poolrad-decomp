#include "dos16.h"
#include "door_map_names.h"
DOS16_CALL_FAR(03D5, 002A)

/* Updates a byte pair up to twice. Selectors 0 and 4 decrement and
 * increment [BP+8], respectively; 2 and 6 increment and decrement
 * [BP+0Ah], respectively. Meaning of the pair is UNKNOWN here. */
static void ovl_0025_0482(machine *m, cpu *c)
{
    uint16_t bp, steps_addr, done_addr, result_addr, dir_addr, x_addr, y_addr;

    push16(m, c, c->bp);
    c->bp = c->sp;
    bp = c->bp;
    c->sp = (uint16_t)(c->sp - 4u);
    steps_addr = (uint16_t)(bp - 3u);
    done_addr = (uint16_t)(bp - 2u);
    result_addr = (uint16_t)(bp - 1u);
    dir_addr = (uint16_t)(bp + 6u);
    x_addr = (uint16_t)(bp + 8u);
    y_addr = (uint16_t)(bp + 0x0Au);

    wr8(m, c->ss, steps_addr, 0u);
    wr8(m, c->ss, done_addr, 0u);
    wr8(m, c->ss, result_addr, 0u);

    c->di = les(m, c, c->ds, 0x49D2u);
    uint16_t word_1cc = rd16(m, c->es, (uint16_t)(c->di + 0x1CCu));
    cmp16(c, word_1cc, 0u);
    if (word_1cc == 0u) {
        wr8(m, c->ss, result_addr, 2u);
        c->di = les(m, c, c->ds, 0x49D6u);
        wr16(m, c->es, (uint16_t)(c->di + 0x582u), 2u);
    } else {
        for (;;) {
            uint8_t completed = rd8(m, c->ss, steps_addr);
            cmp8(c, completed, 2u);
            if (completed >= 2u)
                break;
            uint8_t done = rd8(m, c->ss, done_addr);
            cmp8(c, done, 0u);
            if (done != 0u)
                break;

            set_al(c, rd8(m, c->ss, y_addr));
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, x_addr));
            push16(m, c, c->ax);
            set_al(c, rd8(m, c->ss, dir_addr));
            push16(m, c, c->ax);
            if (!call_map_wall_nibble(m, c, 0x04CEu))
                return;

            or8(c, get_al(c), get_al(c));
            if (get_al(c) != 0u) {
                wr8(m, c->ss, done_addr, 1u);
            } else {
                uint8_t steps = inc8(c, rd8(m, c->ss, steps_addr));
                uint8_t dir;
                wr8(m, c->ss, steps_addr, steps);
                set_al(c, rd8(m, c->ss, steps_addr));
                wr8(m, c->ss, result_addr, get_al(c));
                dir = rd8(m, c->ss, dir_addr);
                set_al(c, dir);
                cmp8(c, dir, 0u);
                if (dir == 0u) {
                    wr8(m, c->ss, x_addr, dec8(c, rd8(m, c->ss, x_addr)));
                } else {
                    cmp8(c, dir, 2u);
                    if (dir == 2u) {
                        wr8(m, c->ss, y_addr, inc8(c, rd8(m, c->ss, y_addr)));
                    } else {
                        cmp8(c, dir, 4u);
                        if (dir == 4u) {
                            wr8(m, c->ss, x_addr, inc8(c, rd8(m, c->ss, x_addr)));
                        } else {
                            cmp8(c, dir, 6u);
                            if (dir == 6u)
                                wr8(m, c->ss, y_addr, dec8(c, rd8(m, c->ss, y_addr)));
                        }
                    }
                }
            }
        }
    }

    set_al(c, rd8(m, c->ss, result_addr));
    c->sp = bp;
    c->bp = pop16(m, c);
    retf(m, c, 6u);
}

DOS16_HANDLER(pr_probe_wall_nibble_for_up_to_two_steps, 0x0482u, ovl_0025_0482)
