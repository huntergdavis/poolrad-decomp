#include "dos16.h" /* OVL_03B0_06FB: Step 4 stable address. */
DOS16_CALL_FAR(0709, 05EB)

static void ovl_03b0_06fb(machine *m, cpu *c) {
  push16(m, c, c->bp);
  c->bp = c->sp;
  set_al(c, 0x00);
  push16(m, c, c->ax);
  set_al(c, 0x18);
  push16(m, c, c->ax);
  set_al(c, 0x00);
  push16(m, c, c->ax);
  set_al(c, 0x28);
  push16(m, c, c->ax);
  if (!call_0709_05EB(m, c, 0x070F)) {
    return;
  }
  c->bp = pop16(m, c);
  retf(m, c, 0);
}

DOS16_HANDLER(pr_clear_status_row_with_spaces, 0x06FBu, ovl_03b0_06fb)
