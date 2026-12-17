#include "poolrad/batch12a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch12a(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_0038_317A", 0x0038u, 0x317Au, 33u, 10u, pr_vm_body_ovl_0038_317a },
        { "OVL_009E_0026", 0x009Eu, 0x0026u, 314u, 10u, pr_vm_body_ovl_009e_0026 },
        { "OVL_0038_2901", 0x0038u, 0x2901u, 20u, 10u, pr_vm_body_ovl_0038_2901 },
        { "OVL_0038_0FAC", 0x0038u, 0x0FACu, 113u, 6u, pr_vm_body_ovl_0038_0fac },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
