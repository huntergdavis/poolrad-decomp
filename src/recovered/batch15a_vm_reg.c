#include "poolrad/batch15a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch15a(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_0038_0058", 0x0038u, 0x0058u, 181u, 10u, pr_vm_body_ovl_0038_0058 },
        { "OVL_0038_1545", 0x0038u, 0x1545u, 166u, 6u, pr_vm_body_ovl_0038_1545 },
        { "OVL_0038_165D", 0x0038u, 0x165Du, 20u, 10u, pr_vm_body_ovl_0038_165d },
        { "OVL_0038_1671", 0x0038u, 0x1671u, 20u, 10u, pr_vm_body_ovl_0038_1671 },
        { "OVL_0038_1685", 0x0038u, 0x1685u, 20u, 10u, pr_vm_body_ovl_0038_1685 },
        { "OVL_0038_170B", 0x0038u, 0x170Bu, 20u, 10u, pr_vm_body_ovl_0038_170b },
        { "OVL_009E_0160", 0x009Eu, 0x0160u, 410u, 6u, pr_vm_body_ovl_009e_0160 },
        { "OVL_009E_02FA", 0x009Eu, 0x02FAu, 2029u, 6u, pr_vm_body_ovl_009e_02fa },
        { "OVL_009E_0D63", 0x009Eu, 0x0D63u, 128u, 8u, pr_vm_body_ovl_009e_0d63 },
        { "OVL_009E_0DE3", 0x009Eu, 0x0DE3u, 75u, 4u, pr_vm_body_ovl_009e_0de3 },
        { "RES_00BA_0767", 0x00BAu, 0x0767u, 392u, 4u, pr_vm_body_res_00ba_0767 },
        { "RES_00BA_0973", 0x00BAu, 0x0973u, 112u, 10u, pr_vm_body_res_00ba_0973 },
        { "RES_00BA_1037", 0x00BAu, 0x1037u, 60u, 2u, pr_vm_body_res_00ba_1037 },
        { "RES_00BA_17E3", 0x00BAu, 0x17E3u, 51u, 0u, pr_vm_body_res_00ba_17e3 },
        { "RES_00BA_1816", 0x00BAu, 0x1816u, 124u, 10u, pr_vm_body_res_00ba_1816 },
        { "RES_00BA_2199", 0x00BAu, 0x2199u, 143u, 10u, pr_vm_body_res_00ba_2199 },
        { "RES_03F1_0137", 0x03F1u, 0x0137u, 433u, 8u, pr_vm_body_res_03f1_0137 },
        { "RES_0709_00A0", 0x0709u, 0x00A0u, 23u, 2u, pr_vm_body_res_0709_00a0 },
        { "RES_0709_00B7", 0x0709u, 0x00B7u, 197u, 12u, pr_vm_body_res_0709_00b7 },
        { "RES_0709_01DF", 0x0709u, 0x01DFu, 1036u, 12u, pr_vm_body_res_0709_01df },
        { "RES_0709_0626", 0x0709u, 0x0626u, 129u, 10u, pr_vm_body_res_0709_0626 },
        { "RES_0709_0DBE", 0x0709u, 0x0DBEu, 21u, 0u, pr_vm_body_res_0709_0dbe },
        { "RES_0A40_029C", 0x0A40u, 0x029Cu, 33u, 2u, pr_vm_body_res_0a40_029c },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
