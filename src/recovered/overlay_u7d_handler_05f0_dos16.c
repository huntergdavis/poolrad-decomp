#include "dos16.h"
#define DOS16_SEG_0636 0x2345u
#define DOS16_SEG_063B 0x369Cu
#define DOS16_SEG_067A 0x369Cu
#define DOS16_SEG_0698 0x2345u
#define DOS16_SEG_069D 0x369Cu
#define DOS16_SEG_06D0 0x369Cu
DOS16_CALL_FAR(0AF8, 0B0B)
DOS16_CALL_FAR(0709, 0626)
DOS16_CALL_NEAR(0565)

static void ovl_007d_05f0(machine *m, cpu *c) {
  int8_t i;
  uint8_t sel;
  uint8_t row;

  push16(m, c, c->bp);
  c->bp = c->sp;
  c->sp = sub16(c, c->sp, 0x0110);

  for (i = 0; i <= 6; i++) {
    wr8(m, c->ss, (uint16_t)(c->bp - 1), (uint8_t)i);
    c->di = (uint16_t)((int16_t)i * 2);
    wr16(m, c->ss, (uint16_t)(c->bp + c->di - 0x000F), 0x000A);
  }

  sel = rd8(m, c->ss, (uint16_t)(c->bp + 6));
  set_al(c, sel);
  cbw(c);
  c->di = shl16(c, c->ax, 1);
  wr16(m, c->ss, (uint16_t)(c->bp + c->di - 0x000F), 0x000F);

  set_al(c, 1);
  push16(m, c, c->ax);
  set_al(c, 0x11);
  push16(m, c, c->ax);
  set_al(c, 0x0A);
  push16(m, c, c->ax);
  c->di = (uint16_t)(c->bp - 0x001B);
  push16(m, c, c->ss);
  push16(m, c, c->di);
  c->di = 0x05E3;
  push16(m, c, c->cs);
  push16(m, c, c->di);
  if (!call_0AF8_0B0B(m, c, 0x0638)) {
    return;
  }
  if (!call_0709_0626(m, c, 0x063D)) {
    return;
  }

  row = 0x0B;
  wr8(m, c->ss, (uint16_t)(c->bp - 0x0010), row);

  for (i = 4; i >= 3; i--) {
    wr8(m, c->ss, (uint16_t)(c->bp - 1), (uint8_t)i);

    row = rd8(m, c->ss, (uint16_t)(c->bp - 0x0010));
    set_al(c, row);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    set_al(c, 0x11);
    push16(m, c, c->ax);
    set_al(c, (uint8_t)i);
    cbw(c);
    c->di = shl16(c, c->ax, 1);
    set_al(c, rd8(m, c->ss, (uint16_t)(c->bp + c->di - 0x000F)));
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0110);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    set_al(c, (uint8_t)i);
    cbw(c);
    c->di = shl16(c, c->ax, 1);
    set_al(c, rd8(m, c->ds, (uint16_t)(c->di + 0x6DC2)));
    push16(m, c, c->ax);
    if (!call_near_0565(m, c, 0x0677)) {
      return;
    }
    if (!call_0709_0626(m, c, 0x067C)) {
      return;
    }

    row = rd8(m, c->ss, (uint16_t)(c->bp - 0x0010));
    set_al(c, row);
    set_ah(c, xor8(c, get_ah(c), get_ah(c)));
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    c->ax = inc16(c, c->ax);
    push16(m, c, c->ax);
    set_al(c, 0x11);
    push16(m, c, c->ax);
    set_al(c, 0x0A);
    push16(m, c, c->ax);
    c->di = (uint16_t)(c->bp - 0x0012);
    push16(m, c, c->ss);
    push16(m, c, c->di);
    c->di = 0x05EE;
    push16(m, c, c->cs);
    push16(m, c, c->di);
    if (!call_0AF8_0B0B(m, c, 0x069A)) {
      return;
    }
    if (!call_0709_0626(m, c, 0x069F)) {
      return;
    }

    row = (uint8_t)(rd8(m, c->ss, (uint16_t)(c->bp - 0x0010)) + 3u);
    wr8(m, c->ss, (uint16_t)(c->bp - 0x0010), row);
  }

  row = rd8(m, c->ss, (uint16_t)(c->bp - 0x0010));
  c->ax = (uint16_t)((uint16_t)row + 1u);
  push16(m, c, c->ax);
  set_al(c, 0x11);
  push16(m, c, c->ax);
  set_al(c, rd8(m, c->ss, (uint16_t)(c->bp - 0x000B)));
  push16(m, c, c->ax);
  c->di = (uint16_t)(c->bp - 0x0110);
  push16(m, c, c->ss);
  push16(m, c, c->di);
  c->ax = 10;
  mul16(c, rd16(m, c->ds, 0x6DC6));
  c->ax = add16(c, c->ax, rd16(m, c->ds, 0x6DC4));
  push16(m, c, c->ax);
  if (!call_near_0565(m, c, 0x06CD)) {
    return;
  }
  if (!call_0709_0626(m, c, 0x06D2)) {
    return;
  }

  c->sp = c->bp;
  c->bp = pop16(m, c);
  retf(m, c, 2);
}

DOS16_HANDLER(pr_ovl_007d_05f0, 0x05F0u, ovl_007d_05f0)
