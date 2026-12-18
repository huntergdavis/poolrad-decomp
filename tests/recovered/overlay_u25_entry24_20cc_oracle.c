/* Checker-only registration. The top-level calls go through the oracle's
 * observer; Str's nested SYSTEM:1254 call uses the existing VM body. */
#include "poolrad/borland_rtl.h"
#include "poolrad/recovered/overlay_u25_entry24_20cc.h"

pr_vm_status pr_vm_body_ovl_0025_20cc(pr_vm *vm);

int pr_test_u25_entry24_register(int use_lift)
{
    const pr_vm_entry entry = {
        "OVL_0025_20CC", 0x0025u, 0x20CCu, 329u, 6u,
        use_lift ? pr_vm_body_ovl_0025_20cc : pr_u25_entry24_20cc
    };
    const pr_vm_entry str_helper = {
        "RES_0AF8_1254", 0x0AF8u, 0x1254u, 82u, 0u, pr_vm_body_res_0af8_1254
    };
    pr_vm_registry_clear();
    if (pr_vm_register(&str_helper) != 0)
        return -1;
    return pr_vm_register(&entry);
}
