#ifndef POOLRAD_RECOVERED_RESIDENT_0464_FLUSH_1B52_CPU_H
#define POOLRAD_RECOVERED_RESIDENT_0464_FLUSH_1B52_CPU_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_res0464_flush_1b52(void);

pr_vm_status pr_vm_body_res_0464_1b52(pr_vm *vm);
pr_vm_status pr_vm_run_res_0464_1b52(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_RECOVERED_RESIDENT_0464_FLUSH_1B52_CPU_H */
