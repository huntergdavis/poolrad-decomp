#ifndef POOLRAD_BATCH12A_VM_H
#define POOLRAD_BATCH12A_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch12a(void);

pr_vm_status pr_vm_body_ovl_0038_317a(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0038_317a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_009e_0026(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_009e_0026(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0038_2901(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0038_2901(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_0038_0fac(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_0038_0fac(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_BATCH12A_VM_H */
