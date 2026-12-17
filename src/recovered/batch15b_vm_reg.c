#include "poolrad/batch15b_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch15b(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_0077_0608", 0x0077u, 0x0608u, 761u, 0u, pr_vm_body_ovl_0077_0608 },
        { "OVL_006C_0000", 0x006Cu, 0x0000u, 353u, 4u, pr_vm_body_ovl_006c_0000 },
        { "OVL_03BD_0174", 0x03BDu, 0x0174u, 157u, 0u, pr_vm_body_ovl_03bd_0174 },
        { "OVL_0025_12FB", 0x0025u, 0x12FBu, 626u, 4u, pr_vm_body_ovl_0025_12fb },
        { "RES_00BA_0000", 0x00BAu, 0x0000u, 507u, 4u, pr_vm_body_res_00ba_0000 },
        { "RES_00BA_01FB", 0x00BAu, 0x01FBu, 135u, 8u, pr_vm_body_res_00ba_01fb },
        { "RES_00BA_0282", 0x00BAu, 0x0282u, 286u, 16u, pr_vm_body_res_00ba_0282 },
        { "RES_00BA_03A0", 0x00BAu, 0x03A0u, 162u, 4u, pr_vm_body_res_00ba_03a0 },
        { "RES_00BA_08EF", 0x00BAu, 0x08EFu, 132u, 8u, pr_vm_body_res_00ba_08ef },
        { "RES_00BA_0973", 0x00BAu, 0x0973u, 112u, 10u, pr_vm_body_res_00ba_0973 },
        { "RES_00BA_0BB8", 0x00BAu, 0x0BB8u, 1151u, 4u, pr_vm_body_res_00ba_0bb8 },
        { "RES_00BA_1037", 0x00BAu, 0x1037u, 60u, 2u, pr_vm_body_res_00ba_1037 },
        { "RES_00BA_1073", 0x00BAu, 0x1073u, 58u, 2u, pr_vm_body_res_00ba_1073 },
        { "RES_00BA_10E6", 0x00BAu, 0x10E6u, 130u, 4u, pr_vm_body_res_00ba_10e6 },
        { "RES_00BA_1168", 0x00BAu, 0x1168u, 130u, 4u, pr_vm_body_res_00ba_1168 },
        { "RES_00BA_11EA", 0x00BAu, 0x11EAu, 152u, 4u, pr_vm_body_res_00ba_11ea },
        { "RES_00BA_1282", 0x00BAu, 0x1282u, 163u, 4u, pr_vm_body_res_00ba_1282 },
        { "RES_00BA_1325", 0x00BAu, 0x1325u, 134u, 4u, pr_vm_body_res_00ba_1325 },
        { "RES_00BA_13AB", 0x00BAu, 0x13ABu, 224u, 4u, pr_vm_body_res_00ba_13ab },
        { "RES_00BA_2199", 0x00BAu, 0x2199u, 143u, 10u, pr_vm_body_res_00ba_2199 },
        { "RES_0709_01DF", 0x0709u, 0x01DFu, 1036u, 12u, pr_vm_body_res_0709_01df },
        { "RES_0709_0626", 0x0709u, 0x0626u, 129u, 10u, pr_vm_body_res_0709_0626 },
        { "RES_0464_2632", 0x0464u, 0x2632u, 987u, 18u, pr_vm_body_res_0464_2632 },
        { "RPRO_046BB", 0x0464u, 0x007Bu, 84u, 6u, pr_vm_body_rpro_046bb },
        { "OVL_0025_06FB", 0x0025u, 0x06FBu, 91u, 2u, pr_vm_body_ovl_0025_06fb },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
