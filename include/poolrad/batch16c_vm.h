#ifndef POOLRAD_BATCH16C_VM_H
#define POOLRAD_BATCH16C_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch16c(void);

pr_vm_status pr_vm_body_ovl_006c_209f(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_209f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006c_29ae(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_29ae(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006c_306d(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_306d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006c_33e7(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_33e7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006c_382d(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_382d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006c_42ed(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_42ed(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_0010(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_0010(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_01b8(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_01b8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_02ae(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_02ae(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_0482(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_0482(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_069e(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_069e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_0aec(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_0aec(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_1262(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_1262(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_1602(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_1602(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_1d58(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_1d58(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006f_22d5(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006f_22d5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0075_0006(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0075_0006(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0075_02a4(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0075_02a4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0075_06b3(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0075_06b3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_004a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_004a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_0ab3(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_0ab3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_0d70(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_0d70(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_0ef8(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_0ef8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_14d0(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_14d0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_1734(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_1734(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_1a8a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_1a8a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_1cee(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_1cee(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_1f52(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_1f52(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_2156(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_2156(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_24a7(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_24a7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0077_299c(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_299c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0000(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0721(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0721(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0871(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0871(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0925(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0925(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_09e7(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_09e7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0b0a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0b0a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0bb2(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0bb2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0c9a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0c9a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007f_0ceb(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007f_0ceb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007f_19b2(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007f_19b2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_008a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_008a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_08c3(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_08c3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_0a91(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_0a91(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_0c20(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_0c20(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_0f4f(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_0f4f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_100f(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_100f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1040(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1040(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_106b(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_106b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_10a7(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_10a7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_10e9(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_10e9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1123(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1123(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1162(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1162(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1190(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1190(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_11dd(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_11dd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_12a5(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_12a5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_136e(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_136e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_13d8(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_13d8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1439(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1439(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1499(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1499(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_14c7(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_14c7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_151b(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_151b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1658(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1658(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_17e9(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_17e9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1822(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1822(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_185b(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_185b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_190f(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_190f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_19c3(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_19c3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1a16(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1a16(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1a4f(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1a4f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1a8a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1a8a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1acc(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1acc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0086_1b11(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0086_1b11(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_BATCH16C_VM_H */
