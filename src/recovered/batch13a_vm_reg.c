#include "poolrad/batch13a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch13a(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_007D_03D5", 0x007Du, 0x03D5u, 165u, 4u, pr_vm_body_ovl_007d_03d5 },
        { "OVL_007D_0000", 0x007Du, 0x0000u, 754u, 4u, pr_vm_body_ovl_007d_0000 },
        { "OVL_007D_02F2", 0x007Du, 0x02F2u, 177u, 4u, pr_vm_body_ovl_007d_02f2 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
