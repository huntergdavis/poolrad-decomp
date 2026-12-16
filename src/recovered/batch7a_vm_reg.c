#include "poolrad/batch7a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch7a(void)
{
    static const pr_vm_entry entries[] = {
        { "RES_00BA_2199", 0x00BAu, 0x2199u, 143u, 10u, pr_vm_body_res_00ba_2199 },
        { "OVL_03C6_0BE7", 0x03C6u, 0x0BE7u, 40u, 4u, pr_vm_body_ovl_03c6_0be7 },
        { "OVL_03C6_0C0F", 0x03C6u, 0x0C0Fu, 40u, 4u, pr_vm_body_ovl_03c6_0c0f },
        { "OVL_03C6_0C37", 0x03C6u, 0x0C37u, 40u, 4u, pr_vm_body_ovl_03c6_0c37 },
        { "OVL_03C2_0909", 0x03C2u, 0x0909u, 720u, 14u, pr_vm_body_ovl_03c2_0909 },
        { "RES_00BA_23B7", 0x00BAu, 0x23B7u, 36u, 4u, pr_vm_body_res_00ba_23b7 },
        { "OVL_03C6_0C5F", 0x03C6u, 0x0C5Fu, 90u, 4u, pr_vm_body_ovl_03c6_0c5f },
        { "OVL_03C6_0000", 0x03C6u, 0x0000u, 104u, 12u, pr_vm_body_ovl_03c6_0000 },
        { "OVL_03C2_057B", 0x03C2u, 0x057Bu, 910u, 10u, pr_vm_body_ovl_03c2_057b },
        { "OVL_03C2_0422", 0x03C2u, 0x0422u, 345u, 20u, pr_vm_body_ovl_03c2_0422 },
        { "OVL_03C2_002E", 0x03C2u, 0x002Eu, 370u, 0u, pr_vm_body_ovl_03c2_002e },
        { "OVL_03C2_01A0", 0x03C2u, 0x01A0u, 300u, 4u, pr_vm_body_ovl_03c2_01a0 },
        { "OVL_03C2_02CC", 0x03C2u, 0x02CCu, 342u, 4u, pr_vm_body_ovl_03c2_02cc },
        { "OVL_03C2_0000", 0x03C2u, 0x0000u, 46u, 2u, pr_vm_body_ovl_03c2_0000 },
        { "RES_00BA_0B73", 0x00BAu, 0x0B73u, 69u, 4u, pr_vm_body_res_00ba_0b73 },
        { "RES_00BA_1037", 0x00BAu, 0x1037u, 60u, 2u, pr_vm_body_res_00ba_1037 },
        { "RES_00BA_148B", 0x00BAu, 0x148Bu, 126u, 2u, pr_vm_body_res_00ba_148b },
        { "RES_00BA_2433", 0x00BAu, 0x2433u, 296u, 6u, pr_vm_body_res_00ba_2433 },
        { "RES_0464_1B52", 0x0464u, 0x1B52u, 778u, 0u, pr_vm_body_res_0464_1b52 },
        { "RES_0802_094A", 0x0802u, 0x094Au, 19u, 2u, pr_vm_body_res_0802_094a },
        { "RES_0802_095D", 0x0802u, 0x095Du, 11u, 0u, pr_vm_body_res_0802_095d },
        { "RES_0899_0104", 0x0899u, 0x0104u, 30u, 0u, pr_vm_body_res_0899_0104 },
        { "RES_0709_00A0", 0x0709u, 0x00A0u, 23u, 2u, pr_vm_body_res_0709_00a0 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
