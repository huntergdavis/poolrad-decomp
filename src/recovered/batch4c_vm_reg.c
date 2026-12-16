#include "poolrad/recovered/batch4c_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch4c(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_0464_0D71", 0x0464u, 0x0D71u, 1811u, 16u, pr_vm_body_res_0464_0d71 },
        { "RES_0464_1B52", 0x0464u, 0x1B52u, 778u, 0u, pr_vm_body_res_0464_1b52 },
        { "RES_0464_1951", 0x0464u, 0x1951u, 513u, 8u, pr_vm_body_res_0464_1951 },
        { "RES_00BA_1037", 0x00BAu, 0x1037u, 60u, 2u, pr_vm_body_res_00ba_1037 },
        { "RES_0709_0626", 0x0709u, 0x0626u, 129u, 10u, pr_vm_body_res_0709_0626 },
        { "RES_0709_01DF", 0x0709u, 0x01DFu, 1036u, 12u, pr_vm_body_res_0709_01df },
        { "OVL_03B9_0000", 0x03B9u, 0x0000u, 80u, 10u, pr_vm_body_ovl_03b9_0000 },
        { "OVL_03B9_0050", 0x03B9u, 0x0050u, 32u, 8u, pr_vm_body_ovl_03b9_0050 },
        { "OVL_03B9_0070", 0x03B9u, 0x0070u, 50u, 8u, pr_vm_body_ovl_03b9_0070 },
        { "OVL_03B9_0697", 0x03B9u, 0x0697u, 113u, 6u, pr_vm_body_ovl_03b9_0697 },
        { "RES_00BA_08EF", 0x00BAu, 0x08EFu, 132u, 8u, pr_vm_body_res_00ba_08ef },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
