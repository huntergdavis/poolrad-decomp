/* Checker-only adapter: expose exactly one caller and send every direct
 * boundary, including StrLoad, through the oracle's observer. */
#include "poolrad/borland_rtl.h"
#include "poolrad/recovered/overlay_u25_entry8_054e.h"

pr_vm_status pr_vm_body_ovl_0025_054e(pr_vm *vm);

int pr_test_u25_entry8_register(int use_lift)
{
    const pr_vm_entry entry = {
        "OVL_0025_054E", 0x0025u, 0x054Eu, 353u, 10u,
        use_lift ? pr_vm_body_ovl_0025_054e : pr_u25_entry8_054e
    };
    pr_vm_registry_clear();
    return pr_vm_register(&entry);
}
