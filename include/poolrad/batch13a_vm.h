#ifndef POOLRAD_BATCH13A_VM_H
#define POOLRAD_BATCH13A_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch13a(void);

pr_vm_status pr_vm_body_ovl_007d_03d5(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_03d5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_0000(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_ovl_007d_02f2(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_007d_02f2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_BATCH13A_VM_H */
