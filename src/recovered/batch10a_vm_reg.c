#include "poolrad/batch10a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch10a(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_0A40_02FD", 0x0A40u, 0x02FDu, 52u, 0u, pr_vm_body_res_0a40_02fd },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
