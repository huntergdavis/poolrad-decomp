#ifndef POOLRAD_RECOVERED_BATCH5A_VM_H
#define POOLRAD_RECOVERED_BATCH5A_VM_H

#include "poolrad/recovered/memory_bus.h"
#include "poolrad/vm.h"

#ifdef __cplusplus
extern "C" {
#endif

void pr_vm_register_batch5a(void);

pr_vm_status pr_vm_body_rpro_03c3e(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_03c3e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_03da0(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_03da0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_03ed0(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_03ed0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_04277(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_04277(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_046bb(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_046bb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_05ac4(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_05ac4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_05b49(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_05b49(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_05bd6(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_05bd6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_0708a(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_0708a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_07090(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_07090(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_08012(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_08012(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_08988(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_08988(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_08acc(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_08acc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_08cb2(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_08cb2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);
pr_vm_status pr_vm_body_rpro_0a310(pr_vm *vm);
pr_vm_status pr_vm_run_rpro_0a310(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget);

#ifdef __cplusplus
}
#endif

#endif /* POOLRAD_RECOVERED_BATCH5A_VM_H */
