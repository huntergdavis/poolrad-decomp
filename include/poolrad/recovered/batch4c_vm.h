#ifndef POOLRAD_RECOVERED_BATCH4C_VM_H
#define POOLRAD_RECOVERED_BATCH4C_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch4c(void);

pr_vm_status pr_vm_body_res_0464_0d71(pr_vm *vm);
pr_vm_status pr_vm_run_res_0464_0d71(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0464_1b52(pr_vm *vm);
pr_vm_status pr_vm_run_res_0464_1b52(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0464_1951(pr_vm *vm);
pr_vm_status pr_vm_run_res_0464_1951(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_1037(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_1037(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0709_0626(pr_vm *vm);
pr_vm_status pr_vm_run_res_0709_0626(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0709_01df(pr_vm *vm);
pr_vm_status pr_vm_run_res_0709_01df(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_03b9_0000(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_03b9_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_03b9_0050(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_03b9_0050(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_03b9_0070(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_03b9_0070(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_03b9_0697(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_03b9_0697(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_00ba_08ef(pr_vm *vm);
pr_vm_status pr_vm_run_res_00ba_08ef(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_RECOVERED_BATCH4C_VM_H */
