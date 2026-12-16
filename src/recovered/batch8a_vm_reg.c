#include "poolrad/recovered/batch8a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch8a(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_00BA_2199", 0x00BAu, 0x2199u, 143u, 10u, pr_vm_body_res_00ba_2199 },
        { "RES_00BA_1037", 0x00BAu, 0x1037u, 60u, 2u, pr_vm_body_res_00ba_1037 },
        { "RES_0709_0626", 0x0709u, 0x0626u, 129u, 10u, pr_vm_body_res_0709_0626 },
        { "RES_0709_01DF", 0x0709u, 0x01DFu, 1036u, 12u, pr_vm_body_res_0709_01df },
        { "RES_00BA_0442", 0x00BAu, 0x0442u, 805u, 16u, pr_vm_body_res_00ba_0442 },
        { "OVL_0025_156D", 0x0025u, 0x156Du, 279u, 8u, pr_vm_body_ovl_0025_156d },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
