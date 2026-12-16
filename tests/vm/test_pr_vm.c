#include "poolrad/vm.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int int16_stub(pr_vm *vm, uint8_t intno, pr_cpu *cpu_inout, void *user_ctx)
{
    (void)vm; (void)user_ctx;
    if (intno != 0x16u) return 1;
    if ((cpu_inout->ax >> 8u) != 0x00u) return 1;
    cpu_inout->ax = 0x1E61u;       /* BIOS read-key result */
    cpu_inout->flags = 0x0242u;    /* ZF clear, IF set, R1 set */
    return 0;
}

static pr_vm_status dummy_leaf_callee(pr_vm *vm)
{
    uint16_t arg = pr_tp_arg16(vm, 6u);
    pr_tp_enter(vm, 4u);
    /* note: after pr_tp_enter, BP points to saved BP, so [BP+6] is first far-call arg */
    arg = pr_tp_arg16(vm, 6u);
    vm->cpu.ax = pr_vm_add16(vm, arg, 0x002Au);
    pr_tp_leave_retf(vm, 2u);
    return PR_VM_OK;
}

int main(void)
{
    uint8_t *ram = (uint8_t *)calloc(1u, PR_BUS_RAM_SIZE);
    pr_ega *ega = (pr_ega *)calloc(1u, sizeof(pr_ega));
    pr_bus bus;
    pr_vm vm;
    pr_vm_entry entry;
    char str_buf[32];

    assert(ram != NULL && ega != NULL);
    pr_ega_reset(ega);
    memset(&bus, 0, sizeof(bus));
    bus.ram = ram;
    bus.ega = ega;

    pr_vm_registry_clear();
    pr_vm_init(&vm, &bus, 10000u);

    /* 1. Verify exact 8086 ALU/shift/neg flags match Unicorn 2.1.4 ground truth */
    vm.cpu.flags = 0x0002u;
    assert(pr_vm_shl16(&vm, 0x8001u, 1u) == 0x0002u);
    assert(vm.cpu.flags == 0x0803u);

    vm.cpu.flags = 0x0002u;
    assert(pr_vm_shr16(&vm, 0x8001u, 1u) == 0x4000u);
    assert(vm.cpu.flags == 0x0807u);

    vm.cpu.flags = 0x0002u;
    assert(pr_vm_sar16(&vm, 0x8001u, 1u) == 0xC000u);
    assert(vm.cpu.flags == 0x0087u);

    vm.cpu.flags = 0x0002u;
    assert(pr_vm_neg16(&vm, 0x0001u) == 0xFFFFu);
    assert(vm.cpu.flags == 0x0097u);

    /* INC/DEC preserve CF */
    vm.cpu.flags = 0x0003u;
    assert(pr_vm_inc16(&vm, 0x7FFFu) == 0x8000u);
    assert((vm.cpu.flags & PR_FLAG_CF) != 0u);
    assert((vm.cpu.flags & PR_FLAG_OF) != 0u);

    /* CBW / CWD */
    vm.cpu.ax = 0x1280u;
    pr_vm_cbw(&vm);
    assert(vm.cpu.ax == 0xFF80u);
    pr_vm_cwd(&vm);
    assert(vm.cpu.dx == 0xFFFFu);

    /* 2. Verify Pascal string & stack/relocated far-call dispatch */
    vm.cpu.ds = 0x2000u;
    vm.cpu.ss = 0x3000u;
    vm.cpu.sp = 0x1000u;
    vm.cpu.cs = 0x1824u; /* relocated caller (canonical 0x1000 + load_base 0x0824) */
    vm.load_base = 0x0824u;
    const pr_vm_seg_binding binding = { 0x4500u, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u; /* overlay pool binding */

    pr_tp_write_pstr(&vm, vm.cpu.ds, 0x0100u, 20u, "POOLRAD", 7u);
    assert(pr_tp_read_pstr(&vm, vm.cpu.ds, 0x0100u, str_buf, sizeof(str_buf)) == 7u);
    assert(strcmp(str_buf, "POOLRAD") == 0);

    memset(&entry, 0, sizeof(entry));
    entry.id = "OVL_0086_9999";
    entry.canonical_seg = 0x0086u;
    entry.offset = 0x0100u;
    entry.body_bytes = 16u;
    entry.retf_pop = 2u;
    entry.fn = dummy_leaf_callee;
    assert(pr_vm_register(&entry) == 0);

    pr_vm_push16(&vm, 0x0100u); /* Pascal word arg */
    assert(pr_vm_call_far(&vm, 0x0234u, 0x0086u, 0x0100u) == PR_VM_OK);
    assert(vm.cpu.ax == 0x012Au);
    assert(vm.cpu.cs == 0x1824u);
    assert(vm.cpu.ip == 0x0234u);
    assert(vm.cpu.sp == 0x1000u);

    /* 3. Verify INT nn is refused without a service and dispatched through one with it */
    vm.cpu.ip = 0x0100u;
    assert(pr_vm_int(&vm, 0x16u) == PR_VM_ERR_UNSUPPORTED);
    vm.on_int = int16_stub;
    vm.cpu.ax = 0x0000u;
    assert(pr_vm_int(&vm, 0x16u) == PR_VM_OK);
    assert(vm.cpu.ax == 0x1E61u);
    assert(vm.cpu.flags == 0x0242u);
    vm.cpu.ax = 0x0100u;
    assert(pr_vm_int(&vm, 0x16u) == PR_VM_ERR_ARG);

    /* 4. Verify EGA planar write through pr_vm -> pr_bus */
    assert(pr_vm_out(&vm, 0x03C4u, 0x0202u, 2u) == PR_VM_OK); /* plane 1 map mask */
    pr_vm_wr8(&vm, 0xA000u, 0x0010u, 0xA5u);
    assert(ega->plane[1][0x0010u] == 0xA5u);
    assert(ega->plane[0][0x0010u] == 0x00u);

    free(ega);
    free(ram);
    printf("pr_vm unit tests passed\n");
    return 0;
}
