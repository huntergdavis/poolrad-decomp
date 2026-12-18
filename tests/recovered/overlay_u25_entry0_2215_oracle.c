/* Checker-only registration for the two bodies under the same VM ABI. */
#include "poolrad/recovered/batch4b_vm.h"
#include "poolrad/recovered/overlay_u25_entry0_2215.h"

int pr_test_u25_entry0_2215_register(int use_lift)
{
    const pr_vm_entry entry = {
        "OVL_0025_2215", 0x0025u, 0x2215u, 5u, 0u,
        use_lift ? pr_vm_body_ovl_0025_2215 : pr_u25_entry0_2215
    };
    pr_vm_registry_clear();
    return pr_vm_register(&entry);
}
