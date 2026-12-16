#include "poolrad/recovered/batch6a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch6a(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_03C6_04BE", 0x03C6u, 0x04BEu, 109u, 12u, pr_vm_body_ovl_03c6_04be },
        { "OVL_03C6_0000", 0x03C6u, 0x0000u, 104u, 12u, pr_vm_body_ovl_03c6_0000 },
        { "OVL_03C6_06E9", 0x03C6u, 0x06E9u, 49u, 4u, pr_vm_body_ovl_03c6_06e9 },
        { "OVL_03CE_00F1", 0x03CEu, 0x00F1u, 93u, 8u, pr_vm_body_ovl_03ce_00f1 },
        { "OVL_03C6_0BE7", 0x03C6u, 0x0BE7u, 40u, 4u, pr_vm_body_ovl_03c6_0be7 },
        { "OVL_03C6_0C0F", 0x03C6u, 0x0C0Fu, 40u, 4u, pr_vm_body_ovl_03c6_0c0f },
        { "OVL_03C6_0C37", 0x03C6u, 0x0C37u, 40u, 4u, pr_vm_body_ovl_03c6_0c37 },
        { "OVL_03C2_0909", 0x03C2u, 0x0909u, 720u, 14u, pr_vm_body_ovl_03c2_0909 },
        { "RES_00BA_2E03", 0x00BAu, 0x2E03u, 67u, 4u, pr_vm_body_res_00ba_2e03 },
        { "RES_0464_08D4", 0x0464u, 0x08D4u, 1181u, 16u, pr_vm_body_res_0464_08d4 },
        { "OVL_03C6_0C5F", 0x03C6u, 0x0C5Fu, 90u, 4u, pr_vm_body_ovl_03c6_0c5f },
        { "OVL_03C2_057B", 0x03C2u, 0x057Bu, 910u, 10u, pr_vm_body_ovl_03c2_057b },
        { "OVL_03C2_0422", 0x03C2u, 0x0422u, 345u, 20u, pr_vm_body_ovl_03c2_0422 },
        { "OVL_03C2_002E", 0x03C2u, 0x002Eu, 370u, 0u, pr_vm_body_ovl_03c2_002e },
        { "OVL_03C2_01A0", 0x03C2u, 0x01A0u, 300u, 4u, pr_vm_body_ovl_03c2_01a0 },
        { "OVL_03C2_02CC", 0x03C2u, 0x02CCu, 342u, 4u, pr_vm_body_ovl_03c2_02cc },
        { "OVL_03C2_0000", 0x03C2u, 0x0000u, 46u, 2u, pr_vm_body_ovl_03c2_0000 },
        { "OVL_03C6_052B", 0x03C6u, 0x052Bu, 446u, 6u, pr_vm_body_ovl_03c6_052b },
        { "RES_00BA_255B", 0x00BAu, 0x255Bu, 220u, 8u, pr_vm_body_res_00ba_255b },
        { "OVL_005E_1B1E", 0x005Eu, 0x1B1Eu, 218u, 12u, pr_vm_body_ovl_005e_1b1e },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
