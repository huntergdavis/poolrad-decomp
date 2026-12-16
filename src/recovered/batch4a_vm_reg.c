#include "poolrad/recovered/batch4a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch4a(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_0464_0D71", 0x0464u, 0x0D71u, 1811u, 16u, pr_vm_body_res_0464_0d71 },
        { "RES_0464_1B52", 0x0464u, 0x1B52u, 778u, 0u, pr_vm_body_res_0464_1b52 },
        { "RES_0464_1951", 0x0464u, 0x1951u, 513u, 8u, pr_vm_body_res_0464_1951 },
        { "OVL_03B9_0000", 0x03B9u, 0x0000u, 80u, 10u, pr_vm_body_ovl_03b9_0000 },
        { "OVL_03B9_0050", 0x03B9u, 0x0050u, 32u, 8u, pr_vm_body_ovl_03b9_0050 },
        { "OVL_03B9_0070", 0x03B9u, 0x0070u, 50u, 8u, pr_vm_body_ovl_03b9_0070 },
        { "OVL_03BD_05F3", 0x03BDu, 0x05F3u, 10u, 0u, pr_vm_body_ovl_03bd_05f3 },
        { "RES_00BA_1073", 0x00BAu, 0x1073u, 58u, 2u, pr_vm_body_res_00ba_1073 },
        { "RES_00BA_10AD", 0x00BAu, 0x10ADu, 57u, 4u, pr_vm_body_res_00ba_10ad },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
