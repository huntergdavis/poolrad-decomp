#ifndef POOLRAD_RECOVERED_OVERLAY_U3C6_02D5_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U3C6_02D5_CPU_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_ovl03c6_02d5(void);

pr_vm_status pr_vm_body_ovl_03c6_02d5(pr_vm *vm);
pr_vm_status pr_vm_run_ovl_03c6_02d5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_RECOVERED_OVERLAY_U3C6_02D5_CPU_H */
