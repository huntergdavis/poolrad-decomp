#ifndef POOLRAD_RECOVERED_BATCH7B_VM_H
#define POOLRAD_RECOVERED_BATCH7B_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch7b(void);

pr_vm_status pr_vm_body_res_0802_0356(pr_vm *vm);
pr_vm_status pr_vm_run_res_0802_0356(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_res_0802_0425(pr_vm *vm);
pr_vm_status pr_vm_run_res_0802_0425(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_RECOVERED_BATCH7B_VM_H */
