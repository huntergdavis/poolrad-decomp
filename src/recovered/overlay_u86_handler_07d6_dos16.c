#include "dos16.h"
#define DOS16_SEG_07EC 0x2345u
#define DOS16_SEG_080C 0x2345u
#define DOS16_SEG_0823 0x2345u
#define DOS16_SEG_0849 0x2345u
#define DOS16_SEG_0860 0x2345u
#define DOS16_SEG_0883 0x369Cu
DOS16_CALL_FAR(00B0, 0048)
DOS16_CALL_FAR(00BA, 26C2)

static void ovl_0086_07d6(machine *m, cpu *c) {
  uint8_t mode;
  uint16_t res;

  push16(m, c, c->bp);
  c->bp = c->sp;
  c->sp = sub16(c, c->sp, 4);

  mode = rd8(m, c->ss, (uint16_t)(c->bp + 6));
  set_al(c, mode);

  if ((cmp8(c, mode, 0x28), flag_z(c))) {
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 6);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x07EE)) {
      return;
    }
    c->ax = (uint16_t)get_al(c);
    c->dx = 0x000A;
    mul16(c, c->dx);
    res = c->ax;
  } else if ((cmp8(c, mode, 0x39), flag_z(c)) || (cmp8(c, mode, 0x3D), flag_z(c))) {
    set_al(c, 5);
    push16(m, c, c->ax);
    set_al(c, 4);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x080E)) {
      return;
    }
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    res = (uint16_t)get_al(c);
  } else if ((cmp8(c, mode, 0x3B), flag_z(c))) {
    set_al(c, 1);
    push16(m, c, c->ax);
    set_al(c, 4);
    push16(m, c, c->ax);
    if (!call_00B0_0048(m, c, 0x0825)) {
      return;
    }
    c->ax = (uint16_t)get_al(c);
    c->dx = 0x000A;
    mul16(c, c->dx);
    res = add16(c, c->ax, 0x0028);
  } else if ((cmp8(c, mode, 0x3F), flag_z(c))) {
    if ((cmp8(c, rd8(m, c->ds, 0x49F3), 5), flag_z(c))) {
      set_al(c, 2);
      push16(m, c, c->ax);
      set_al(c, 0x0A);
      push16(m, c, c->ax);
      if (!call_00B0_0048(m, c, 0x084B)) {
        return;
      }
      c->ax = (uint16_t)get_al(c);
      c->dx = 0x000A;
      mul16(c, c->dx);
      res = c->ax;
    } else {
      set_al(c, 1);
      push16(m, c, c->ax);
      set_al(c, 0x0A);
      push16(m, c, c->ax);
      if (!call_00B0_0048(m, c, 0x0862)) {
        return;
      }
      c->ax = add16(c, (uint16_t)get_al(c), 0x000A);
      c->dx = 0x000A;
      mul16(c, c->dx);
      res = c->ax;
    }
  } else if ((cmp8(c, mode, 0x43), flag_z(c))) {
    res = 0x05A0;
  } else {
    push16(m, c, c->ax);
    if (!call_00BA_26C2(m, c, 0x0885)) {
      return;
    }
    c->dx = (uint16_t)get_al(c);
    mode = rd8(m, c->ss, (uint16_t)(c->bp + 6));
    set_cl(c, 4);
    c->di = shl16(c, (uint16_t)mode, 4);
    c->ax = (uint16_t)rd8(m, c->ds, (uint16_t)(c->di + 0x31FF));
    mul16(c, c->dx);
    c->dx = c->ax;
    mode = rd8(m, c->ss, (uint16_t)(c->bp + 6));
    set_cl(c, 4);
    c->di = shl16(c, (uint16_t)mode, 4);
    res = add16(c, (uint16_t)rd8(m, c->ds, (uint16_t)(c->di + 0x31FE)), c->dx);
  }

  wr16(m, c->ss, (uint16_t)(c->bp - 4), res);
  wr16(m, c->ss, (uint16_t)(c->bp - 2), res);
  c->ax = res;
  c->sp = c->bp;
  c->bp = pop16(m, c);
  retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_0086_07d6, 0x07D6u, ovl_0086_07d6)
