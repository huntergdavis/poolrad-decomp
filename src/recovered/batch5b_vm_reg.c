#include "poolrad/recovered/batch5b_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch5b(void)
{
    static const pr_vm_entry entries[] = {
        { "RPRO_04640", 0x0464u, 0x0000u, 123u, 6u, pr_vm_body_rpro_04640 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
