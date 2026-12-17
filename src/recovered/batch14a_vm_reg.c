#include "poolrad/batch14a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch14a(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_03CE_00F1", 0x03CEu, 0x00F1u, 93u, 8u, pr_vm_body_ovl_03ce_00f1 },
        { "OVL_03C6_0068", 0x03C6u, 0x0068u, 123u, 0u, pr_vm_body_ovl_03c6_0068 },
        { "RES_0464_08D4", 0x0464u, 0x08D4u, 1181u, 16u, pr_vm_body_res_0464_08d4 },
        { "OVL_03C6_07D4", 0x03C6u, 0x07D4u, 450u, 6u, pr_vm_body_ovl_03c6_07d4 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
