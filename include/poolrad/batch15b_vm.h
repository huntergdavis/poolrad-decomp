#ifndef POOLRAD_BATCH15B_VM_H
#define POOLRAD_BATCH15B_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch15b(void);

pr_vm_status pr_vm_body_ovl_0077_0608(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0077_0608(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_006c_0000(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_006c_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_03bd_0174(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_03bd_0174(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0025_12fb(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0025_12fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_0000(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_01fb(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_01fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_0282(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_0282(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_03a0(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_03a0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_08ef(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_08ef(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_0973(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_0973(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_0bb8(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_0bb8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_1037(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_1037(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_1073(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_1073(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_10e6(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_10e6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_1168(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_1168(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_11ea(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_11ea(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_1282(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_1282(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_1325(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_1325(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_13ab(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_13ab(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_2199(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_2199(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0709_01df(pr_vm *vm);
pr_vm_status pr_vm_run_res_0709_01df(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0709_0626(pr_vm *vm);
pr_vm_status pr_vm_run_res_0709_0626(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0464_2632(pr_vm *vm);
pr_vm_status pr_vm_run_res_0464_2632(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_046bb(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_046bb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0025_06fb(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0025_06fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_BATCH15B_VM_H */
