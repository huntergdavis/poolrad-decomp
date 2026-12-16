#include "poolrad/recovered/batch7b_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch7b(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_0802_0356", 0x0802u, 0x0356u, 207u, 8u, pr_vm_body_res_0802_0356 },
        { "RES_0802_0425", 0x0802u, 0x0425u, 234u, 4u, pr_vm_body_res_0802_0425 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
