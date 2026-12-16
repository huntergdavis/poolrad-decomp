#include "poolrad/recovered/batch4b_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch4b(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_0017_0809", 0x0017u, 0x0809u, 5u, 0u, pr_vm_body_ovl_0017_0809 },
        { "OVL_0019_0359", 0x0019u, 0x0359u, 5u, 0u, pr_vm_body_ovl_0019_0359 },
        { "OVL_001C_3508", 0x001Cu, 0x3508u, 5u, 0u, pr_vm_body_ovl_001c_3508 },
        { "OVL_001E_0F32", 0x001Eu, 0x0F32u, 5u, 0u, pr_vm_body_ovl_001e_0f32 },
        { "OVL_0020_1671", 0x0020u, 0x1671u, 5u, 0u, pr_vm_body_ovl_0020_1671 },
        { "OVL_0023_0798", 0x0023u, 0x0798u, 5u, 0u, pr_vm_body_ovl_0023_0798 },
        { "OVL_0025_2215", 0x0025u, 0x2215u, 5u, 0u, pr_vm_body_ovl_0025_2215 },
        { "OVL_002F_127A", 0x002Fu, 0x127Au, 5u, 0u, pr_vm_body_ovl_002f_127a },
        { "OVL_0031_1922", 0x0031u, 0x1922u, 5u, 0u, pr_vm_body_ovl_0031_1922 },
        { "OVL_0033_1F8D", 0x0033u, 0x1F8Du, 5u, 0u, pr_vm_body_ovl_0033_1f8d },
        { "OVL_0036_0615", 0x0036u, 0x0615u, 5u, 0u, pr_vm_body_ovl_0036_0615 },
        { "OVL_0038_38A9", 0x0038u, 0x38A9u, 5u, 0u, pr_vm_body_ovl_0038_38a9 },
        { "OVL_005E_3C6D", 0x005Eu, 0x3C6Du, 5u, 0u, pr_vm_body_ovl_005e_3c6d },
        { "OVL_0068_10A7", 0x0068u, 0x10A7u, 5u, 0u, pr_vm_body_ovl_0068_10a7 },
        { "OVL_006A_1FD9", 0x006Au, 0x1FD9u, 5u, 0u, pr_vm_body_ovl_006a_1fd9 },
        { "OVL_006C_4454", 0x006Cu, 0x4454u, 5u, 0u, pr_vm_body_ovl_006c_4454 },
        { "OVL_006F_23E0", 0x006Fu, 0x23E0u, 5u, 0u, pr_vm_body_ovl_006f_23e0 },
        { "OVL_0075_08F6", 0x0075u, 0x08F6u, 5u, 0u, pr_vm_body_ovl_0075_08f6 },
        { "OVL_0077_2B0D", 0x0077u, 0x2B0Du, 5u, 0u, pr_vm_body_ovl_0077_2b0d },
        { "OVL_007D_0E60", 0x007Du, 0x0E60u, 5u, 0u, pr_vm_body_ovl_007d_0e60 },
        { "OVL_007F_2256", 0x007Fu, 0x2256u, 5u, 0u, pr_vm_body_ovl_007f_2256 },
        { "OVL_0086_3092", 0x0086u, 0x3092u, 5u, 0u, pr_vm_body_ovl_0086_3092 },
        { "OVL_0086_37B0", 0x0086u, 0x37B0u, 5u, 0u, pr_vm_body_ovl_0086_37b0 },
        { "OVL_009B_045E", 0x009Bu, 0x045Eu, 5u, 0u, pr_vm_body_ovl_009b_045e },
        { "OVL_009E_1932", 0x009Eu, 0x1932u, 5u, 0u, pr_vm_body_ovl_009e_1932 },
        { "OVL_03B0_1245", 0x03B0u, 0x1245u, 5u, 0u, pr_vm_body_ovl_03b0_1245 },
        { "OVL_03B4_02A0", 0x03B4u, 0x02A0u, 5u, 0u, pr_vm_body_ovl_03b4_02a0 },
        { "OVL_03B6_0283", 0x03B6u, 0x0283u, 5u, 0u, pr_vm_body_ovl_03b6_0283 },
        { "OVL_03B9_07C0", 0x03B9u, 0x07C0u, 5u, 0u, pr_vm_body_ovl_03b9_07c0 },
        { "OVL_03BD_1206", 0x03BDu, 0x1206u, 5u, 0u, pr_vm_body_ovl_03bd_1206 },
        { "OVL_03C2_0BD9", 0x03C2u, 0x0BD9u, 5u, 0u, pr_vm_body_ovl_03c2_0bd9 },
        { "OVL_03C6_12FB", 0x03C6u, 0x12FBu, 5u, 0u, pr_vm_body_ovl_03c6_12fb },
        { "OVL_03CE_0640", 0x03CEu, 0x0640u, 5u, 0u, pr_vm_body_ovl_03ce_0640 },
        { "OVL_03D2_00F7", 0x03D2u, 0x00F7u, 5u, 0u, pr_vm_body_ovl_03d2_00f7 },
        { "OVL_040C_02AD", 0x040Cu, 0x02ADu, 5u, 0u, pr_vm_body_ovl_040c_02ad },
        { "RES_0802_0356", 0x0802u, 0x0356u, 207u, 8u, pr_vm_body_res_0802_0356 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
