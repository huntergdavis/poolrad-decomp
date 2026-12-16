#ifndef POOLRAD_BORLAND_RTL_H
#define POOLRAD_BORLAND_RTL_H

#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Registers 18 core Borland Turbo Pascal System (0x0AF8) procedures,
 * Halt/RunError declared boundaries (0x00DF, 0x00E2), and all 404 INT 3Fh
 * public overlay stub trampolines on the unified pr_vm registry.
 * Supporting compiler runtime infrastructure; 0 game-function credit. */
void pr_borland_rtl_register_all(void);

pr_vm_status pr_vm_body_res_0af8_023f(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0254(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0308(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_03d3(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0432(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0491(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_04a2(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_04f7(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0567(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_056c(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_05c1(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0778(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_079c(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_07b8(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_081c(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_084a(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_087b(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_08e1(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0919(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0a04(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0a3f(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0a5b(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0afc(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0b0b(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0b25(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0b57(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0b98(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0c10(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0c3b(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0c68(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0cbc(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0d12(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_0dc0(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_10d9(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_1118(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_119a(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_11c0(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_11d6(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_120f(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_1254(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_12ce(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_1366(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_13b1(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_13e2(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_14b6(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_1685(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_16a8(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_1712(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_1800(pr_vm *vm);
pr_vm_status pr_vm_body_res_0af8_182a(pr_vm *vm);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_BORLAND_RTL_H */
