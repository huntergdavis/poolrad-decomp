/* Checker-only registration. Observe all boundaries before dispatch. */
#include "poolrad/recovered/overlay_u25_entry18_1a6f.h"

pr_vm_status pr_vm_body_ovl_0025_1a6f(pr_vm *vm);

int pr_test_u25_entry18_register(int use_lift)
{
    const pr_vm_entry entry = {
        "OVL_0025_1A6F", 0x0025u, 0x1A6Fu, 596u, 2u,
        use_lift ? pr_vm_body_ovl_0025_1a6f : pr_u25_entry18_1a6f
    };
    pr_vm_registry_clear();
    return pr_vm_register(&entry);
}
