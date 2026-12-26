/* Contract of the routines written on dos16.h: argument checks, a normal return,
 * a refused outside call and an outside call that comes back elsewhere or without the
 * caller's BP. Needs no game files. What the routines compute is checked by check_dos16_handlers.py. */
#include "poolrad/recovered/dos16_handlers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char *name;
    pr_dos16_handler *run;
    uint16_t entry, argument_bytes;
    unsigned calls;                    /* outside calls when RAM is 0 and every callee returns AL = 1 */
} row;

static const row rows[] = {
    {"OVL_0019_00FD", pr_ovl_0019_00fd, 0x00FD, 0, 27},
    {"OVL_0038_0775", pr_ovl_0038_0775, 0x0775, 10, 4},
    {"OVL_0038_0B1B", pr_ovl_0038_0b1b, 0x0B1B, 10, 2},
    {"OVL_0038_0C4B", pr_ovl_0038_0c4b, 0x0C4B, 10, 2},
    {"OVL_0033_1244", pr_ovl_0033_1244, 0x1244, 0, 6},
    {"OVL_0038_09C0", pr_ovl_0038_09c0, 0x09C0, 10, 1},
    {"OVL_0038_10DE", pr_ovl_0038_10de, 0x10DE, 10, 2},
    {"OVL_009E_0C4F", pr_ovl_009e_0c4f, 0x0C4F, 6, 1},
    {"OVL_009E_0D63", pr_ovl_009e_0d63, 0x0D63, 8, 1},
    {"OVL_03C6_00E3", pr_ovl_03c6_00e3, 0x00E3, 0, 0},
    {"OVL_001C_0BD1", pr_ovl_001c_0bd1, 0x0BD1, 0, 10},
    {"OVL_007D_0B0A", pr_ovl_007d_0b0a, 0x0B0A, 0, 0},
    {"OVL_009E_0CB7", pr_ovl_009e_0cb7, 0x0CB7, 10, 2},
    {"OVL_03C6_0AF8", pr_ovl_03c6_0af8, 0x0AF8, 10, 5},
    {"OVL_001C_179B", pr_ovl_001c_179b, 0x179B, 0, 3},
    {"OVL_0031_0FC1", pr_ovl_0031_0fc1, 0x0FC1, 4, 3},
    {"OVL_0033_1E31", pr_ovl_0033_1e31, 0x1E31, 0, 19},
    {"OVL_0038_0058", pr_ovl_0038_0058, 0x0058, 10, 8},
    {"OVL_005E_2414", pr_ovl_005e_2414, 0x2414, 8, 6},
    {"OVL_005E_3B93", pr_ovl_005e_3b93, 0x3B93, 0, 2},
    {"OVL_0068_073B", pr_ovl_0068_073b, 0x073B, 0, 5},
    {"OVL_006C_1F37", pr_ovl_006c_1f37, 0x1F37, 0, 0},
    {"OVL_007D_0BB2", pr_ovl_007d_0bb2, 0x0BB2, 4, 0},
    {"OVL_0086_0A91", pr_ovl_0086_0a91, 0x0A91, 8, 0},
    {"OVL_0086_266B", pr_ovl_0086_266b, 0x266B, 0, 6},
    {"OVL_0086_331A", pr_ovl_0086_331a, 0x331A, 10, 7},
    {"OVL_009E_175D", pr_ovl_009e_175d, 0x175D, 8, 2},
    {"OVL_009E_1869", pr_ovl_009e_1869, 0x1869, 6, 6},
    {"OVL_03BD_10C7", pr_ovl_03bd_10c7, 0x10C7, 2, 16},
    {"OVL_03CE_0022", pr_ovl_03ce_0022, 0x0022, 8, 4},
    {"OVL_001C_0001", pr_ovl_001c_0001, 0x0001, 0, 1},
    {"OVL_001C_02E0", pr_ovl_001c_02e0, 0x02E0, 0, 2},
    {"OVL_001C_0817", pr_ovl_001c_0817, 0x0817, 0, 0},
    {"OVL_001C_2AA2", pr_ovl_001c_2aa2, 0x2AA2, 0, 0},
    {"OVL_001E_0401", pr_ovl_001e_0401, 0x0401, 2, 0},
    {"OVL_001E_0751", pr_ovl_001e_0751, 0x0751, 0, 3},
    {"OVL_001E_083A", pr_ovl_001e_083a, 0x083A, 0, 3},
    {"OVL_0025_20CC", pr_ovl_0025_20cc, 0x20CC, 6, 11},
    {"OVL_0031_0203", pr_ovl_0031_0203, 0x0203, 4, 0},
    {"OVL_0038_070F", pr_ovl_0038_070f, 0x070F, 10, 0},
    {"OVL_0038_0FAC", pr_ovl_0038_0fac, 0x0FAC, 6, 0},
    {"OVL_0038_1545", pr_ovl_0038_1545, 0x1545, 6, 1},
    {"OVL_0038_15EB", pr_ovl_0038_15eb, 0x15EB, 8, 1},
    {"OVL_0038_176F", pr_ovl_0038_176f, 0x176F, 10, 2},
    {"OVL_0038_19D9", pr_ovl_0038_19d9, 0x19D9, 10, 1},
    {"OVL_0038_1A19", pr_ovl_0038_1a19, 0x1A19, 10, 2},
    {"OVL_0038_1A4C", pr_ovl_0038_1a4c, 0x1A4C, 10, 2},
    {"OVL_0038_23A4", pr_ovl_0038_23a4, 0x23A4, 10, 1},
    {"OVL_0038_23C2", pr_ovl_0038_23c2, 0x23C2, 10, 1},
    {"OVL_0038_2610", pr_ovl_0038_2610, 0x2610, 10, 0},
    {"OVL_0038_2C1C", pr_ovl_0038_2c1c, 0x2C1C, 10, 16},
    {"OVL_005E_0000", pr_ovl_005e_0000, 0x0000, 4, 4},
    {"OVL_005E_2998", pr_ovl_005e_2998, 0x2998, 8, 3},
    {"OVL_006C_34DF", pr_ovl_006c_34df, 0x34DF, 6, 4},
    {"OVL_0086_100F", pr_ovl_0086_100f, 0x100F, 0, 2},
    {"OVL_0086_1040", pr_ovl_0086_1040, 0x1040, 0, 3},
    {"OVL_0086_106B", pr_ovl_0086_106b, 0x106B, 0, 0},
    {"OVL_0086_10A7", pr_ovl_0086_10a7, 0x10A7, 0, 3},
    {"OVL_0086_1190", pr_ovl_0086_1190, 0x1190, 0, 3},
    {"OVL_0086_14C7", pr_ovl_0086_14c7, 0x14C7, 0, 4},
    {"OVL_0086_19C3", pr_ovl_0086_19c3, 0x19C3, 0, 3},
    {"OVL_0086_1A8A", pr_ovl_0086_1a8a, 0x1A8A, 0, 3},
    {"OVL_0086_2217", pr_ovl_0086_2217, 0x2217, 0, 3},
    {"OVL_0086_24D6", pr_ovl_0086_24d6, 0x24D6, 0, 3},
    {"OVL_0086_2892", pr_ovl_0086_2892, 0x2892, 0, 2},
    {"OVL_0086_2C09", pr_ovl_0086_2c09, 0x2C09, 0, 3},
    {"OVL_0086_2E02", pr_ovl_0086_2e02, 0x2E02, 0, 1},
    {"OVL_0086_3058", pr_ovl_0086_3058, 0x3058, 0, 3},
    {"OVL_009E_1656", pr_ovl_009e_1656, 0x1656, 20, 4},
    {"OVL_03C6_02D5", pr_ovl_03c6_02d5, 0x02D5, 4, 2},
    {"OVL_001C_03B4", pr_ovl_001c_03b4, 0x03B4, 0, 6},
    {"OVL_001C_0856", pr_ovl_001c_0856, 0x0856, 0, 5},
    {"OVL_001C_0F08", pr_ovl_001c_0f08, 0x0F08, 0, 11},
    {"OVL_001C_2B7E", pr_ovl_001c_2b7e, 0x2B7E, 0, 6},
    {"OVL_001C_2E10", pr_ovl_001c_2e10, 0x2E10, 0, 2},
    {"OVL_001E_0013", pr_ovl_001e_0013, 0x0013, 4, 5},
    {"OVL_001E_0249", pr_ovl_001e_0249, 0x0249, 0, 3},
    {"OVL_001E_0928", pr_ovl_001e_0928, 0x0928, 0, 2},
    {"OVL_0025_1684", pr_ovl_0025_1684, 0x1684, 18, 33},
    {"OVL_0038_1168", pr_ovl_0038_1168, 0x1168, 10, 2},
    {"OVL_0038_18B5", pr_ovl_0038_18b5, 0x18B5, 10, 4},
    {"OVL_0038_1AAA", pr_ovl_0038_1aaa, 0x1AAA, 10, 0},
    {"OVL_0038_2F57", pr_ovl_0038_2f57, 0x2F57, 10, 4},
    {"OVL_005E_0123", pr_ovl_005e_0123, 0x0123, 4, 1},
    {"OVL_0068_0818", pr_ovl_0068_0818, 0x0818, 0, 1},
    {"OVL_006A_1E6F", pr_ovl_006a_1e6f, 0x1E6F, 4, 38},
    {"OVL_006F_0010", pr_ovl_006f_0010, 0x0010, 4, 10},
    {"OVL_006F_22D5", pr_ovl_006f_22d5, 0x22D5, 4, 2},
    {"OVL_0077_1734", pr_ovl_0077_1734, 0x1734, 4, 3},
    {"OVL_0077_299C", pr_ovl_0077_299c, 0x299C, 12, 3},
    {"OVL_007D_0871", pr_ovl_007d_0871, 0x0871, 0, 0},
    {"OVL_0086_136E", pr_ovl_0086_136e, 0x136E, 0, 0},
    {"OVL_0086_13D8", pr_ovl_0086_13d8, 0x13D8, 0, 3},
    {"OVL_0086_1439", pr_ovl_0086_1439, 0x1439, 0, 4},
    {"OVL_0086_206F", pr_ovl_0086_206f, 0x206F, 0, 1},
    {"OVL_0086_228A", pr_ovl_0086_228a, 0x228A, 0, 6},
    {"OVL_0086_2BB7", pr_ovl_0086_2bb7, 0x2BB7, 0, 4},
    {"OVL_0086_2E4D", pr_ovl_0086_2e4d, 0x2E4D, 0, 2},
    {"OVL_0086_2EE5", pr_ovl_0086_2ee5, 0x2EE5, 0, 5},
    {"OVL_0086_2FD0", pr_ovl_0086_2fd0, 0x2FD0, 0, 4},
    {"OVL_03B4_016D", pr_ovl_03b4_016d, 0x016D, 0, 0},
    {"OVL_03C6_1298", pr_ovl_03c6_1298, 0x1298, 8, 4},
    {"OVL_0038_1E77", pr_ovl_0038_1e77, 0x1E77, 10, 19},
    {"OVL_001C_0951", pr_ovl_001c_0951, 0x0951, 0, 4},
    {"OVL_001C_0994", pr_ovl_001c_0994, 0x0994, 0, 6},
    {"OVL_001C_25CB", pr_ovl_001c_25cb, 0x25CB, 0, 11},
    {"OVL_001C_2AC1", pr_ovl_001c_2ac1, 0x2AC1, 0, 3},
    {"OVL_001C_2B33", pr_ovl_001c_2b33, 0x2B33, 0, 4},
    {"OVL_001C_2DD3", pr_ovl_001c_2dd3, 0x2DD3, 0, 3},
    {"OVL_002F_0D45", pr_ovl_002f_0d45, 0x0D45, 12, 4},
    {"OVL_002F_0FFF", pr_ovl_002f_0fff, 0x0FFF, 2, 0},
    {"OVL_0038_017F", pr_ovl_0038_017f, 0x017F, 10, 3},
    {"OVL_0038_0A65", pr_ovl_0038_0a65, 0x0A65, 10, 1},
    {"OVL_0038_12FB", pr_ovl_0038_12fb, 0x12FB, 10, 3},
    {"OVL_0038_1399", pr_ovl_0038_1399, 0x1399, 10, 4},
    {"OVL_0038_1699", pr_ovl_0038_1699, 0x1699, 10, 2},
    {"OVL_0038_16E6", pr_ovl_0038_16e6, 0x16E6, 10, 2},
    {"OVL_0038_2730", pr_ovl_0038_2730, 0x2730, 10, 0},
    {"OVL_0038_2866", pr_ovl_0038_2866, 0x2866, 10, 1},
    {"OVL_0038_28BF", pr_ovl_0038_28bf, 0x28BF, 10, 3},
    {"OVL_0038_2EDA", pr_ovl_0038_2eda, 0x2EDA, 10, 2},
    {"OVL_005E_0C6A", pr_ovl_005e_0c6a, 0x0C6A, 4, 6},
    {"OVL_005E_1085", pr_ovl_005e_1085, 0x1085, 8, 0},
    {"OVL_005E_39D2", pr_ovl_005e_39d2, 0x39D2, 10, 0},
    {"OVL_006A_13F1", pr_ovl_006a_13f1, 0x13F1, 4, 34},
    {"OVL_007D_0925", pr_ovl_007d_0925, 0x0925, 8, 0},
    {"OVL_0086_0F4F", pr_ovl_0086_0f4f, 0x0F4F, 6, 2},
    {"OVL_0086_11DD", pr_ovl_0086_11dd, 0x11DD, 0, 5},
    {"OVL_0086_12A5", pr_ovl_0086_12a5, 0x12A5, 0, 6},
    {"OVL_0086_185B", pr_ovl_0086_185b, 0x185B, 0, 5},
    {"OVL_0086_2540", pr_ovl_0086_2540, 0x2540, 0, 3},
    {"OVL_0086_28BC", pr_ovl_0086_28bc, 0x28BC, 12, 1},
    {"OVL_0086_2F4D", pr_ovl_0086_2f4d, 0x2F4D, 0, 3},
    {"OVL_009E_1081", pr_ovl_009e_1081, 0x1081, 6, 4},
    {"OVL_03B0_10D1", pr_ovl_03b0_10d1, 0x10D1, 10, 4},
    {"OVL_001C_31B4", pr_ovl_001c_31b4, 0x31B4, 0, 5},
    {"OVL_0020_0B14", pr_ovl_0020_0b14, 0x0B14, 16, 5},
    {"OVL_0020_12E8", pr_ovl_0020_12e8, 0x12E8, 0, 0},
    {"OVL_0020_1527", pr_ovl_0020_1527, 0x1527, 0, 5},
    {"OVL_002F_0880", pr_ovl_002f_0880, 0x0880, 4, 7},
    {"OVL_0038_0233", pr_ovl_0038_0233, 0x0233, 10, 2},
    {"OVL_0038_1CAD", pr_ovl_0038_1cad, 0x1CAD, 10, 10},
    {"OVL_005E_26B0", pr_ovl_005e_26b0, 0x26B0, 12, 12},
    {"OVL_005E_2C3D", pr_ovl_005e_2c3d, 0x2C3D, 18, 3},
    {"OVL_006A_036C", pr_ovl_006a_036c, 0x036C, 2, 1},
    {"OVL_006F_0482", pr_ovl_006f_0482, 0x0482, 2, 14},
    {"OVL_006F_1262", pr_ovl_006f_1262, 0x1262, 2, 8},
    {"OVL_0077_0D70", pr_ovl_0077_0d70, 0x0D70, 4, 2},
    {"OVL_0077_1A8A", pr_ovl_0077_1a8a, 0x1A8A, 8, 3},
    {"OVL_007D_0C9A", pr_ovl_007d_0c9a, 0x0C9A, 0, 5},
    {"OVL_0086_1F41", pr_ovl_0086_1f41, 0x1F41, 0, 5},
    {"OVL_009E_0AE7", pr_ovl_009e_0ae7, 0x0AE7, 4, 0},
    {"OVL_009E_0F06", pr_ovl_009e_0f06, 0x0F06, 10, 1},
    {"OVL_03B4_0000", pr_ovl_03b4_0000, 0x0000, 0, 2},
    {"OVL_03C6_0996", pr_ovl_03c6_0996, 0x0996, 8, 5},
    {"RES_00BA_2B5E", pr_res_00ba_2b5e, 0x2B5E, 0, 5},
    {"RES_00BA_08EF", pr_res_00ba_08ef, 0x08EF, 8, 3},
    {"RES_00BA_10AD", pr_res_00ba_10ad, 0x10AD, 4, 2},
    {"RES_00BA_1892", pr_res_00ba_1892, 0x1892, 8, 2},
    {"RES_00BA_19DE", pr_res_00ba_19de, 0x19DE, 2, 4},
    {"RES_00BA_234A", pr_res_00ba_234a, 0x234A, 4, 3},
    {"RES_00BA_27D9", pr_res_00ba_27d9, 0x27D9, 0, 2},
    {"RES_00BA_2B88", pr_res_00ba_2b88, 0x2B88, 0, 7},
    {"RES_00BA_2C48", pr_res_00ba_2c48, 0x2C48, 10, 9},
    {"RES_03F1_02E8", pr_res_03f1_02e8, 0x02E8, 16, 3},
    {"RES_0464_007B", pr_res_0464_007b, 0x007B, 6, 1},
    {"RES_0709_0C3F", pr_res_0709_0c3f, 0x0C3F, 0, 2},
    {"RES_0802_0212", pr_res_0802_0212, 0x0212, 0, 2},
    {"RES_0802_0425", pr_res_0802_0425, 0x0425, 4, 34},
    {"RES_0899_0122", pr_res_0899_0122, 0x0122, 0, 2},
    {"OVL_0017_0000", pr_ovl_0017_0000, 0x0000, 2, 3},
    {"OVL_001C_0C74", pr_ovl_001c_0c74, 0x0C74, 0, 7},
    {"OVL_001C_2CCF", pr_ovl_001c_2ccf, 0x2CCF, 0, 2},
    {"OVL_001E_02ED", pr_ovl_001e_02ed, 0x02ED, 0, 8},
    {"OVL_0020_0C06", pr_ovl_0020_0c06, 0x0C06, 0, 2},
    {"OVL_0023_0361", pr_ovl_0023_0361, 0x0361, 0, 1},
    {"OVL_002F_0666", pr_ovl_002f_0666, 0x0666, 8, 34},
    {"OVL_0031_03E4", pr_ovl_0031_03e4, 0x03E4, 4, 1},
    {"OVL_0031_0545", pr_ovl_0031_0545, 0x0545, 4, 1},
    {"OVL_006A_077A", pr_ovl_006a_077a, 0x077A, 4, 3},
    {"OVL_006C_35BE", pr_ovl_006c_35be, 0x35BE, 8, 4},
    {"OVL_0075_0006", pr_ovl_0075_0006, 0x0006, 8, 10},
    {"OVL_0077_1F52", pr_ovl_0077_1f52, 0x1F52, 8, 7},
    {"OVL_0086_190F", pr_ovl_0086_190f, 0x190F, 0, 2},
    {"OVL_009E_0026", pr_ovl_009e_0026, 0x0026, 10, 0},
    {"OVL_03BD_05F3", pr_ovl_03bd_05f3, 0x05F3, 0, 1},
    {"OVL_03C6_0127", pr_ovl_03c6_0127, 0x0127, 4, 13},
    {"OVL_03CE_01C8", pr_ovl_03ce_01c8, 0x01C8, 8, 17},
    {"OVL_03D2_0004", pr_ovl_03d2_0004, 0x0004, 10, 1},
    {"RES_00BA_290B", pr_res_00ba_290b, 0x290B, 0, 27},
    {"RES_0464_0000", pr_res_0464_0000, 0x0000, 6, 0},
    {"RES_0464_1509", pr_res_0464_1509, 0x1509, 2, 0},
    {"RES_0464_1596", pr_res_0464_1596, 0x1596, 2, 0},
    {"RES_0464_2A0D", pr_res_0464_2a0d, 0x2A0D, 4, 1},
    {"RES_0709_0071", pr_res_0709_0071, 0x0071, 2, 1},
    {"RES_0709_017C", pr_res_0709_017c, 0x017C, 0, 3},
    {"RES_0709_0B66", pr_res_0709_0b66, 0x0B66, 6, 4},
    {"OVL_001C_3171", pr_ovl_001c_3171, 0x3171, 2, 65},
    {"OVL_0025_0511", pr_ovl_0025_0511, 0x0511, 4, 2},
    {"OVL_0025_1788", pr_ovl_0025_1788, 0x1788, 40, 4},
    {"OVL_0038_0BCF", pr_ovl_0038_0bcf, 0x0BCF, 10, 2},
    {"OVL_0038_165D", pr_ovl_0038_165d, 0x165D, 10, 1},
    {"OVL_0038_1671", pr_ovl_0038_1671, 0x1671, 10, 1},
    {"OVL_0038_1685", pr_ovl_0038_1685, 0x1685, 10, 1},
    {"OVL_0038_170B", pr_ovl_0038_170b, 0x170B, 10, 1},
    {"OVL_0038_2901", pr_ovl_0038_2901, 0x2901, 10, 1},
    {"OVL_0038_317A", pr_ovl_0038_317a, 0x317A, 10, 0},
    {"OVL_0086_232F", pr_ovl_0086_232f, 0x232F, 0, 1},
    {"OVL_009E_0FD2", pr_ovl_009e_0fd2, 0x0FD2, 4, 65},
    {"OVL_009E_100A", pr_ovl_009e_100a, 0x100A, 4, 16},
    {"OVL_009E_1041", pr_ovl_009e_1041, 0x1041, 4, 2},
    {"OVL_03B6_0207", pr_ovl_03b6_0207, 0x0207, 0, 6},
    {"OVL_03B9_0000", pr_ovl_03b9_0000, 0x0000, 10, 0},
    {"OVL_03BD_0174", pr_ovl_03bd_0174, 0x0174, 0, 4},
    {"OVL_03C6_0105", pr_ovl_03c6_0105, 0x0105, 0, 0},
    {"RES_00BA_272A", pr_res_00ba_272a, 0x272A, 2, 6},
    {"RES_0464_00CF", pr_res_0464_00cf, 0x00CF, 2, 1},
    {"RES_0464_00FF", pr_res_0464_00ff, 0x00FF, 0, 1},
    {"OVL_0017_0206", pr_ovl_0017_0206, 0x0206, 0, 71},
    {"OVL_001E_00BF", pr_ovl_001e_00bf, 0x00BF, 6, 10},
    {"OVL_001E_0D09", pr_ovl_001e_0d09, 0x0D09, 0, 134},
    {"OVL_0020_0916", pr_ovl_0020_0916, 0x0916, 4, 13},
    {"OVL_0020_0D38", pr_ovl_0020_0d38, 0x0D38, 8, 1},
    {"OVL_002F_01F6", pr_ovl_002f_01f6, 0x01F6, 4, 1},
    {"OVL_002F_0E45", pr_ovl_002f_0e45, 0x0E45, 8, 16},
    {"OVL_002F_10F6", pr_ovl_002f_10f6, 0x10F6, 0, 1},
    {"OVL_005E_02F9", pr_ovl_005e_02f9, 0x02F9, 16, 17},
    {"OVL_005E_0627", pr_ovl_005e_0627, 0x0627, 4, 1},
    {"OVL_005E_2AA0", pr_ovl_005e_2aa0, 0x2AA0, 14, 10},
    {"OVL_005E_3389", pr_ovl_005e_3389, 0x3389, 6, 1},
    {"OVL_005E_3A86", pr_ovl_005e_3a86, 0x3A86, 10, 2},
    {"OVL_006A_1780", pr_ovl_006a_1780, 0x1780, 0, 1},
    {"OVL_006A_1A97", pr_ovl_006a_1a97, 0x1A97, 0, 15},
    {"OVL_006A_1C59", pr_ovl_006a_1c59, 0x1C59, 0, 1},
    {"OVL_006F_0AEC", pr_ovl_006f_0aec, 0x0AEC, 12, 35},
    {"OVL_0075_02A4", pr_ovl_0075_02a4, 0x02A4, 0, 46},
    {"OVL_0075_06B3", pr_ovl_0075_06b3, 0x06B3, 2, 29},
    {"OVL_0077_0608", pr_ovl_0077_0608, 0x0608, 0, 29},
    {"OVL_0086_151B", pr_ovl_0086_151b, 0x151B, 0, 3},
    {"OVL_0086_328A", pr_ovl_0086_328a, 0x328A, 10, 0},
    {"OVL_009E_0160", pr_ovl_009e_0160, 0x0160, 6, 2},
    {"OVL_03B0_1140", pr_ovl_03b0_1140, 0x1140, 6, 1},
    {"OVL_03B9_0050", pr_ovl_03b9_0050, 0x0050, 8, 1},
    {"OVL_03B9_0070", pr_ovl_03b9_0070, 0x0070, 8, 1},
    {"OVL_03B9_0697", pr_ovl_03b9_0697, 0x0697, 6, 1},
    {"OVL_03C6_052B", pr_ovl_03c6_052b, 0x052B, 6, 3},
    {"RES_03F1_0000", pr_res_03f1_0000, 0x0000, 10, 8},
    {"RES_0802_0356", pr_res_0802_0356, 0x0356, 8, 6},
    {"OVL_0031_000F", pr_ovl_0031_000f, 0x000F, 4, 6},
    {"OVL_0031_10D7", pr_ovl_0031_10d7, 0x10D7, 4, 1},
    {"OVL_005E_0D23", pr_ovl_005e_0d23, 0x0D23, 4, 4},
    {"OVL_005E_1884", pr_ovl_005e_1884, 0x1884, 18, 12},
    {"OVL_005E_1B1E", pr_ovl_005e_1b1e, 0x1B1E, 12, 2},
    {"OVL_006A_090A", pr_ovl_006a_090a, 0x090A, 0, 69},
    {"OVL_006A_18E5", pr_ovl_006a_18e5, 0x18E5, 0, 2},
    {"OVL_007D_0721", pr_ovl_007d_0721, 0x0721, 0, 5},
    {"OVL_007D_09E7", pr_ovl_007d_09e7, 0x09E7, 8, 0},
    {"OVL_0086_08C3", pr_ovl_0086_08c3, 0x08C3, 14, 1},
    {"OVL_0086_1658", pr_ovl_0086_1658, 0x1658, 0, 0},
    {"OVL_009E_1344", pr_ovl_009e_1344, 0x1344, 10, 1},
    {"OVL_03BD_0000", pr_ovl_03bd_0000, 0x0000, 6, 607},
    {"RES_00BA_0767", pr_res_00ba_0767, 0x0767, 4, 5},
    {"RES_00BA_09E3", pr_res_00ba_09e3, 0x09E3, 4, 10},
    {"RES_00BA_1FEB", pr_res_00ba_1feb, 0x1FEB, 10, 2},
    {"RES_00BA_255B", pr_res_00ba_255b, 0x255B, 8, 6},
    {"OVL_001C_10D1", pr_ovl_001c_10d1, 0x10D1, 0, 13},
    {"OVL_001C_1DB1", pr_ovl_001c_1db1, 0x1DB1, 0, 6},
    {"OVL_0023_053E", pr_ovl_0023_053e, 0x053E, 0, 132},
    {"OVL_0025_156D", pr_ovl_0025_156d, 0x156D, 8, 0},
    {"OVL_005E_3558", pr_ovl_005e_3558, 0x3558, 18, 37},
    {"OVL_006A_04A1", pr_ovl_006a_04a1, 0x04A1, 0, 69},
    {"OVL_006C_306D", pr_ovl_006c_306d, 0x306D, 0, 2},
    {"OVL_006C_33E7", pr_ovl_006c_33e7, 0x33E7, 0, 261},
    {"OVL_007D_03D5", pr_ovl_007d_03d5, 0x03D5, 4, 1},
    {"OVL_0086_2385", pr_ovl_0086_2385, 0x2385, 0, 1},
    {"OVL_0086_2764", pr_ovl_0086_2764, 0x2764, 8, 3},
    {"RES_042B_00A4", pr_res_042b_00a4, 0x00A4, 0, 95},
    {"OVL_001E_09D7", pr_ovl_001e_09d7, 0x09D7, 0, 73},
    {"OVL_0023_0030", pr_ovl_0023_0030, 0x0030, 16, 5},
    {"OVL_0031_07F2", pr_ovl_0031_07f2, 0x07F2, 4, 6},
    {"OVL_005E_0E82", pr_ovl_005e_0e82, 0x0E82, 8, 0},
    {"OVL_005E_116A", pr_ovl_005e_116a, 0x116A, 4, 17},
    {"OVL_005E_37E4", pr_ovl_005e_37e4, 0x37E4, 10, 42},
    {"OVL_0068_0989", pr_ovl_0068_0989, 0x0989, 0, 1},
    {"OVL_006A_05A4", pr_ovl_006a_05a4, 0x05A4, 0, 24},
    {"OVL_006A_0B5B", pr_ovl_006a_0b5b, 0x0B5B, 0, 69},
    {"OVL_006C_0161", pr_ovl_006c_0161, 0x0161, 0, 261},
    {"OVL_006F_1D58", pr_ovl_006f_1d58, 0x1D58, 0, 80},
    {"OVL_0077_14D0", pr_ovl_0077_14d0, 0x14D0, 4, 2},
    {"OVL_0077_2156", pr_ovl_0077_2156, 0x2156, 0, 3},
    {"OVL_0077_24A7", pr_ovl_0077_24a7, 0x24A7, 0, 4},
    {"OVL_0086_008A", pr_ovl_0086_008a, 0x008A, 6, 260},
    {"OVL_0086_295B", pr_ovl_0086_295b, 0x295B, 8, 4},
    {"OVL_03C6_07D4", pr_ovl_03c6_07d4, 0x07D4, 6, 50},
    {"RES_00BA_0442", pr_res_00ba_0442, 0x0442, 16, 0},
    {"OVL_001C_19B0", pr_ovl_001c_19b0, 0x19B0, 0, 21},
    {"OVL_001E_0510", pr_ovl_001e_0510, 0x0510, 0, 2},
    {"OVL_0020_0ECD", pr_ovl_0020_0ecd, 0x0ECD, 0, 66},
    {"OVL_002F_09DF", pr_ovl_002f_09df, 0x09DF, 8, 2},
    {"OVL_0031_0B3C", pr_ovl_0031_0b3c, 0x0B3C, 4, 1},
    {"OVL_0038_2122", pr_ovl_0038_2122, 0x2122, 6, 4},
    {"OVL_005E_2908", pr_ovl_005e_2908, 0x2908, 4, 0},
    {"OVL_0077_0AB3", pr_ovl_0077_0ab3, 0x0AB3, 4, 3},
    {"OVL_0086_2C43", pr_ovl_0086_2c43, 0x2C43, 0, 0},
    {"OVL_0016_0042", pr_ovl_0016_0042, 0x0042, 2, 0},
    {"OVL_0016_00AC", pr_ovl_0016_00ac, 0x00AC, 0, 0},
    {"OVL_002F_007A", pr_ovl_002f_007a, 0x007A, 0, 2},
    {"OVL_0033_19F5", pr_ovl_0033_19f5, 0x19F5, 0, 4},
    {"RES_0802_0000", pr_res_0802_0000, 0x0000, 6, 1},
    {"RES_0802_0020", pr_res_0802_0020, 0x0020, 6, 1},
    {"RES_0802_0175", pr_res_0802_0175, 0x0175, 8, 1},
    {"RES_08AE_0000", pr_res_08ae_0000, 0x0000, 0, 2},
    {"RES_08AE_006C", pr_res_08ae_006c, 0x006C, 2, 2},
    {"RES_08AE_00DC", pr_res_08ae_00dc, 0x00DC, 2, 3},
    {"RES_08AE_017B", pr_res_08ae_017b, 0x017B, 0, 4},
    {"RES_08AE_01A5", pr_res_08ae_01a5, 0x01A5, 2, 1},
    {"RES_08AE_1742", pr_res_08ae_1742, 0x1742, 2, 0},
    {"RES_08AE_17AE", pr_res_08ae_17ae, 0x17AE, 2, 0},
    {"RES_08AE_181A", pr_res_08ae_181a, 0x181A, 2, 0},
    {"OVL_0017_0627", pr_ovl_0017_0627, 0x0627, 0, 6},
    {"OVL_001C_0450", pr_ovl_001c_0450, 0x0450, 0, 8},
    {"OVL_001C_2775", pr_ovl_001c_2775, 0x2775, 0, 19},
    {"OVL_001C_32F8", pr_ovl_001c_32f8, 0x32F8, 0, 7},
    {"OVL_0020_04C9", pr_ovl_0020_04c9, 0x04C9, 0, 0},
    {"OVL_002F_031A", pr_ovl_002f_031a, 0x031A, 4, 1},
    {"OVL_005E_0712", pr_ovl_005e_0712, 0x0712, 6, 0},
    {"OVL_005E_08B2", pr_ovl_005e_08b2, 0x08B2, 6, 4},
    {"OVL_005E_1406", pr_ovl_005e_1406, 0x1406, 14, 9},
    {"OVL_005E_1E16", pr_ovl_005e_1e16, 0x1E16, 10, 3},
    {"OVL_0068_0294", pr_ovl_0068_0294, 0x0294, 0, 0},
    {"OVL_0068_0D6D", pr_ovl_0068_0d6d, 0x0D6D, 0, 3},
    {"OVL_006C_42ED", pr_ovl_006c_42ed, 0x42ED, 8, 1},
    {"OVL_007F_0CEB", pr_ovl_007f_0ceb, 0x0CEB, 0, 5},
    {"OVL_03B0_03BD", pr_ovl_03b0_03bd, 0x03BD, 22, 8},
    {"OVL_03C6_0E11", pr_ovl_03c6_0e11, 0x0E11, 4, 4},
    {"OVL_0031_13CA", pr_ovl_0031_13ca, 0x13CA, 4, 6},
    {"OVL_006F_069E", pr_ovl_006f_069e, 0x069E, 8, 77},
    {"OVL_0077_004A", pr_ovl_0077_004a, 0x004A, 0, 45},
    {"OVL_0077_0EF8", pr_ovl_0077_0ef8, 0x0EF8, 4, 1},
    {"OVL_0086_1B11", pr_ovl_0086_1b11, 0x1B11, 0, 13},
    {"OVL_001C_2F2D", pr_ovl_001c_2f2d, 0x2F2D, 0, 1},
    {"OVL_009E_02FA", pr_ovl_009e_02fa, 0x02FA, 6, 1},
    {"OVL_0086_3092", pr_ovl_0086_3092, 0x3092, 0, 0},
    {"OVL_0025_054E", pr_ovl_0025_054e, 0x054E, 10, 3},
    {"OVL_0025_1A6F", pr_ovl_0025_1a6f, 0x1A6F, 2, 0},
    {"OVL_006F_01B8", pr_ovl_006f_01b8, 0x01B8, 4, 67},
    {"OVL_006F_02AE", pr_ovl_006f_02ae, 0x02AE, 0, 67},
    {"OVL_03B9_00A2", pr_ovl_03b9_00a2, 0x00A2, 12, 11},
    {"OVL_006A_0FBC", pr_ovl_006a_0fbc, 0x0FBC, 0, 9},
    {"OVL_006F_1602", pr_ovl_006f_1602, 0x1602, 0, 91},
    {"OVL_006C_056C", pr_ovl_006c_056c, 0x056C, 0, 32},
    {"OVL_006C_382D", pr_ovl_006c_382d, 0x382D, 0, 31},
    {"RES_0464_1484", pr_res_0464_1484, 0x1484, 2, 0},
    {"RES_00BA_1073", pr_res_00ba_1073, 0x1073, 2, 2},
    {"RES_00BA_16EC", pr_res_00ba_16ec, 0x16EC, 12, 5},
    {"OVL_03BD_05FD", pr_ovl_03bd_05fd, 0x05FD, 6, 75},
    {"RES_0464_1E5C", pr_res_0464_1e5c, 0x1E5C, 16, 2},
    {"OVL_007F_19B2", pr_ovl_007f_19b2, 0x19B2, 4, 2},
    {"OVL_005E_2DFA", pr_ovl_005e_2dfa, 0x2DFA, 22, 4},
    {"OVL_001C_1EF8", pr_ovl_001c_1ef8, 0x1EF8, 0, 42},
    {"OVL_0020_0000", pr_ovl_0020_0000, 0x0000, 4, 7},
    {"RES_0464_2632", pr_res_0464_2632, 0x2632, 18, 1},
    {"OVL_007D_0000", pr_ovl_007d_0000, 0x0000, 4, 1},
    {"OVL_0036_002D", pr_ovl_0036_002d, 0x002D, 0, 77},
    {"OVL_006C_209F", pr_ovl_006c_209f, 0x209F, 0, 72},
    {"RES_00BA_1A29", pr_res_00ba_1a29, 0x1A29, 12, 319},
    {"OVL_006C_29AE", pr_ovl_006c_29ae, 0x29AE, 0, 3},
};

/* Argument bytes that each outside routine removes. The callback gets segment 0 for a
 * near call, so those are listed by the unit or resident segment of the caller. */
typedef struct { uint16_t place, off, bytes; } callee;
static const callee far_callees[] = {
    {0x0022, 0x0025, 0}, {0x0025, 0x0025, 0}, {0x0028, 0x0025, 0}, {0x0028, 0x002A, 8}, {0x002B, 0x0025, 2},
    {0x002B, 0x002A, 2}, {0x002B, 0x002F, 0}, {0x002B, 0x0034, 2}, {0x002B, 0x0039, 14}, {0x002B, 0x003E, 6},
    {0x002B, 0x0043, 4}, {0x002B, 0x0048, 10}, {0x002B, 0x004D, 4}, {0x002B, 0x0052, 4}, {0x002B, 0x005C, 6},
    {0x002B, 0x0061, 18}, {0x002B, 0x0066, 40}, {0x002B, 0x007A, 2}, {0x002B, 0x007F, 0}, {0x002B, 0x0084, 10},
    {0x002B, 0x0089, 6}, {0x002B, 0x0093, 8}, {0x002B, 0x0098, 6}, {0x0035, 0x0025, 0}, {0x0038, 0x0025, 4},
    {0x003B, 0x0025, 0}, {0x0041, 0x0025, 0}, {0x0068, 0x0025, 4}, {0x0068, 0x002A, 4}, {0x0068, 0x002F, 6},
    {0x0068, 0x0034, 6},
    {0x0068, 0x0039, 4}, {0x0068, 0x003E, 4}, {0x0068, 0x0043, 8}, {0x0068, 0x0048, 8}, {0x0068, 0x004D, 4},
    {0x0068, 0x0052, 8}, {0x0068, 0x0057, 8}, {0x0068, 0x005C, 18}, {0x0068, 0x006B, 8}, {0x0068, 0x0070, 8},
    {0x0068, 0x0075, 18}, {0x0068, 0x007A, 8}, {0x0068, 0x007F, 0}, {0x0068, 0x0084, 4}, {0x0068, 0x0089, 10},
    {0x0068, 0x0098, 0}, {0x0072, 0x0025, 0}, {0x0072, 0x002A, 0}, {0x0075, 0x0025, 4}, {0x0075, 0x002A, 0},
    {0x0078, 0x0025, 0}, {0x0078, 0x002A, 4}, {0x0078, 0x002F, 0}, {0x007C, 0x0025, 4}, {0x007C, 0x002A, 4},
    {0x007C, 0x002F, 2}, {0x007C, 0x0034, 8}, {0x007C, 0x0039, 12}, {0x007C, 0x0043, 2}, {0x007C, 0x0048, 0},
    {0x007C, 0x004D, 0}, {0x007C, 0x0052, 4}, {0x007C, 0x0057, 4}, {0x0082, 0x0025, 0}, {0x0082, 0x002A, 2},
    {0x0085, 0x0025, 0}, {0x0085, 0x002A, 0}, {0x0085, 0x002F, 4}, {0x0085, 0x0034, 0}, {0x0085, 0x0039, 4},
    {0x0085, 0x003E, 4}, {0x0085, 0x0043, 4}, {0x0085, 0x0048, 8}, {0x0085, 0x0052, 2}, {0x0085, 0x0057, 4},
    {0x0085, 0x005C, 12}, {0x008C, 0x0025, 4}, {0x008C, 0x002A, 0}, {0x008F, 0x002A, 0}, {0x008F, 0x002F, 0},
    {0x008F, 0x0034, 0}, {0x008F, 0x0039, 8}, {0x008F, 0x003E, 8}, {0x008F, 0x0043, 12}, {0x008F, 0x0048, 8},
    {0x008F, 0x004D, 8}, {0x008F, 0x0052, 2}, {0x008F, 0x0057, 2}, {0x008F, 0x005C, 4}, {0x008F, 0x0061, 6},
    {0x008F, 0x0066, 4}, {0x0096, 0x0025, 6}, {0x0096, 0x002A, 2}, {0x0096, 0x002F, 2}, {0x0096, 0x0039, 10},
    {0x0096, 0x003E, 4}, {0x0096, 0x0043, 10}, {0x0096, 0x0048, 10}, {0x0096, 0x004D, 0}, {0x0096, 0x0052, 0},
    {0x00AC, 0x0025, 4}, {0x00AC, 0x002A, 4}, {0x00AC, 0x002F, 4}, {0x00AC, 0x0034, 4}, {0x00B0, 0x0025, 12},
    {0x00B0, 0x002A, 10}, {0x00B0, 0x002F, 6}, {0x00B0, 0x0034, 4}, {0x00B0, 0x0039, 6}, {0x00B0, 0x003E, 10},
    {0x00B0, 0x0043, 8}, {0x00B0, 0x0048, 4}, {0x00B0, 0x004D, 4}, {0x00B0, 0x0052, 12}, {0x00B0, 0x0057, 10},
    {0x00B0, 0x005C, 4}, {0x00B0, 0x0061, 4}, {0x00B0, 0x0066, 4}, {0x00B0, 0x006B, 6}, {0x00B0, 0x0075, 12},
    {0x00B0, 0x007A, 12}, {0x00B0, 0x007F, 10}, {0x00B0, 0x0084, 20}, {0x00B0, 0x0089, 8}, {0x00B0, 0x008E, 6},
    {0x00BA, 0x0442, 16}, {0x00BA, 0x0767, 4}, {0x00BA, 0x08EF, 8}, {0x00BA, 0x0973, 10}, {0x00BA, 0x09E3, 4},
    {0x00BA, 0x0B73, 4}, {0x00BA, 0x0BB8, 4}, {0x00BA, 0x1037, 2}, {0x00BA, 0x1073, 2}, {0x00BA, 0x10AD, 4},
    {0x00BA, 0x1168, 4}, {0x00BA, 0x148B, 2}, {0x00BA, 0x1509, 8}, {0x00BA, 0x15F7, 8}, {0x00BA, 0x1693, 4},
    {0x00BA, 0x16EC, 12}, {0x00BA, 0x17E3, 0}, {0x00BA, 0x1816, 10}, {0x00BA, 0x1892, 8}, {0x00BA, 0x19DE, 2},
    {0x00BA, 0x1A29, 12}, {0x00BA, 0x1FEB, 10}, {0x00BA, 0x2199, 10}, {0x00BA, 0x2228, 6}, {0x00BA, 0x234A, 4},
    {0x00BA, 0x23B7, 4}, {0x00BA, 0x23DB, 0}, {0x00BA, 0x2433, 6}, {0x00BA, 0x255B, 8}, {0x00BA, 0x2637, 4},
    {0x00BA, 0x2686, 4}, {0x00BA, 0x26C2, 2}, {0x00BA, 0x27D9, 0}, {0x00BA, 0x290B, 0}, {0x00BA, 0x2B5E, 0},
    {0x00BA, 0x2B88, 0}, {0x00BA, 0x2C48, 10}, {0x00BA, 0x2E03, 4}, {0x00BA, 0x2E46, 4}, {0x00BA, 0x2E8B, 8},
    {0x00BA, 0x2F57, 6}, {0x03C5, 0x0025, 6}, {0x03C5, 0x002A, 22}, {0x03C5, 0x002F, 0}, {0x03C5, 0x0034, 40},
    {0x03C5, 0x0039, 10}, {0x03C5, 0x003E, 6}, {0x03C5, 0x0043, 4}, {0x03CA, 0x0025, 0}, {0x03CA, 0x002A, 0},
    {0x03CD, 0x0025, 4}, {0x03CD, 0x002A, 0}, {0x03D0, 0x0025, 10}, {0x03D0, 0x002A, 12}, {0x03D0, 0x002F, 4},
    {0x03D0, 0x0034, 0}, {0x03D0, 0x0039, 6}, {0x03D0, 0x003E, 4}, {0x03D0, 0x0043, 6}, {0x03D5, 0x0025, 8},
    {0x03D5, 0x002A, 6}, {0x03D5, 0x002F, 6}, {0x03D5, 0x0034, 4}, {0x03D5, 0x0039, 6}, {0x03D5, 0x003E, 4},
    {0x03D5, 0x0043, 2}, {0x03DB, 0x0025, 2}, {0x03DB, 0x002A, 4}, {0x03DB, 0x002F, 4}, {0x03DB, 0x0034, 10},
    {0x03DB, 0x0039, 20}, {0x03DB, 0x003E, 14}, {0x03E0, 0x002A, 0}, {0x03E0, 0x002F, 0}, {0x03E0, 0x0034, 4},
    {0x03E0, 0x0039, 0}, {0x03E0, 0x003E, 12}, {0x03E0, 0x0043, 6}, {0x03E0, 0x0048, 4}, {0x03E0, 0x004D, 6},
    {0x03E0, 0x0052, 8}, {0x03E0, 0x0057, 10}, {0x03E0, 0x005C, 4}, {0x03E0, 0x0061, 4}, {0x03E0, 0x0066, 4},
    {0x03E0, 0x006B, 4}, {0x03E0, 0x0070, 14}, {0x03E0, 0x0075, 4}, {0x03E0, 0x007A, 10}, {0x03E0, 0x007F, 8},
    {0x03E9, 0x0025, 8}, {0x03E9, 0x002A, 8}, {0x03E9, 0x002F, 2}, {0x03E9, 0x0034, 8}, {0x03E9, 0x0039, 10},
    {0x03EE, 0x0025, 10}, {0x03F1, 0x0000, 10}, {0x03F1, 0x0137, 8}, {0x03F1, 0x02E8, 16}, {0x0428, 0x0025, 4},
    {0x0428, 0x002A, 10}, {0x0464, 0x00CF, 2}, {0x0464, 0x00FF, 0}, {0x0464, 0x0111, 14}, {0x0464, 0x02A5, 14},
    {0x0464, 0x0D71, 16}, {0x0464, 0x15C7, 8}, {0x0464, 0x1951, 8}, {0x0464, 0x1B52, 0}, {0x0464, 0x1E5C, 16},
    {0x0464, 0x248E, 12}, {0x0464, 0x2595, 4}, {0x0464, 0x2632, 18}, {0x0464, 0x2A0D, 4}, {0x0709, 0x0071, 2},
    {0x0709, 0x00A0, 2}, {0x0709, 0x017C, 0}, {0x0709, 0x01DF, 12}, {0x0709, 0x0626, 10}, {0x0709, 0x0768, 16},
    {0x0709, 0x09E3, 8}, {0x0709, 0x0B66, 6}, {0x0709, 0x0BF5, 6}, {0x0709, 0x0C3F, 0}, {0x0709, 0x0CAB, 0},
    {0x0709, 0x0D68, 6}, {0x0709, 0x0DBE, 0}, {0x0709, 0x0DD3, 8}, {0x0802, 0x0212, 0}, {0x0802, 0x025D, 14},
    {0x0802, 0x02EB, 4}, {0x0802, 0x0356, 8}, {0x0802, 0x0425, 4}, {0x0802, 0x0716, 18}, {0x0802, 0x094A, 2},
    {0x0802, 0x095D, 0}, {0x0899, 0x0000, 0}, {0x0899, 0x0059, 0}, {0x0899, 0x0104, 0}, {0x0899, 0x0122, 0},
    {0x08AE, 0x00DC, 2}, {0x08AE, 0x017B, 0}, {0x08AE, 0x01A5, 2}, {0x0A32, 0x000B, 6}, {0x0A32, 0x00A2, 16},
    {0x0A40, 0x029C, 2}, {0x0A40, 0x02FD, 0}, {0x0AA2, 0x0012, 4}, {0x0AA2, 0x01A3, 4}, {0x0AA2, 0x01F2, 0},
    {0x0AF8, 0x00E9, 0}, {0x0AF8, 0x023F, 2}, {0x0AF8, 0x0254, 6}, {0x0AF8, 0x029C, 0}, {0x0AF8, 0x02B8, 0},
    {0x0AF8, 0x04A2, 0}, {0x0AF8, 0x04F7, 8}, {0x0AF8, 0x0567, 4}, {0x0AF8, 0x056C, 4}, {0x0AF8, 0x05C1, 4},
    {0x0AF8, 0x081C, 4}, {0x0AF8, 0x084A, 4}, {0x0AF8, 0x0898, 0}, {0x0AF8, 0x08E1, 6}, {0x0AF8, 0x0919, 6},
    {0x0AF8, 0x09AF, 6}, {0x0AF8, 0x0A04, 4}, {0x0AF8, 0x0A3F, 10}, {0x0AF8, 0x0A5B, 0}, {0x0AF8, 0x0A76, 0},
    {0x0AF8, 0x0AFC, 0}, {0x0AF8, 0x0B0B, 4}, {0x0AF8, 0x0B25, 10}, {0x0AF8, 0x0B57, 8}, {0x0AF8, 0x0B98, 4},
    {0x0AF8, 0x0C10, 8}, {0x0AF8, 0x0C3B, 2}, {0x0AF8, 0x0C68, 12}, {0x0AF8, 0x0CBC, 8}, {0x0AF8, 0x0DC0, 6},
    {0x0AF8, 0x118C, 0}, {0x0AF8, 0x119A, 0}, {0x0AF8, 0x119E, 0}, {0x0AF8, 0x11C0, 2}, {0x0AF8, 0x1247, 0},
    {0x0AF8, 0x1366, 12},
    {0x0AF8, 0x13B1, 8}, {0x0AF8, 0x13E2, 8}, {0x0AF8, 0x1410, 6}, {0x0AF8, 0x1419, 6}, {0x0AF8, 0x1491, 4},
    {0x0AF8, 0x14FB, 14}, {0x0AF8, 0x1502, 14}, {0x0AF8, 0x1563, 8}, {0x0AF8, 0x15C5, 4}, {0x0AF8, 0x161F, 4},
    {0x0AF8, 0x1685, 10}, {0x0AF8, 0x16A8, 8}, {0x0AF8, 0x16BC, 2}, {0x0AF8, 0x17D6, 4}, {0x0AF8, 0x182A, 2},
};
static const callee near_callees[] = {
    {0x0017, 0x0000, 2}, {0x0017, 0x0206, 0}, {0x001C, 0x0001, 0}, {0x001C, 0x00F4, 0}, {0x001C, 0x0111, 0},
    {0x001C, 0x0126, 0}, {0x001C, 0x01A3, 0}, {0x001C, 0x0234, 0}, {0x001C, 0x0292, 0}, {0x001C, 0x02E0, 0},
    {0x001C, 0x03B4, 0}, {0x001C, 0x0450, 0}, {0x001C, 0x0817, 0}, {0x001C, 0x0856, 0}, {0x001C, 0x0951, 0},
    {0x001C, 0x0994, 0}, {0x001C, 0x0A09, 0}, {0x001C, 0x0A9F, 0}, {0x001C, 0x0AED, 0}, {0x001C, 0x0B52, 0},
    {0x001C, 0x0BD1, 0}, {0x001C, 0x0C74, 0}, {0x001C, 0x0DEF, 0}, {0x001C, 0x0E5E, 0}, {0x001C, 0x0EBC, 0},
    {0x001C, 0x0F08, 0}, {0x001C, 0x10D1, 0}, {0x001C, 0x125D, 0}, {0x001C, 0x12C6, 0}, {0x001C, 0x1435, 0},
    {0x001C, 0x1629, 0}, {0x001C, 0x16C9, 0}, {0x001C, 0x179B, 0}, {0x001C, 0x18F8, 0}, {0x001C, 0x19B0, 0},
    {0x001C, 0x1DB1, 0}, {0x001C, 0x1EF8, 0}, {0x001C, 0x25CB, 0}, {0x001C, 0x266A, 0}, {0x001C, 0x271F, 0},
    {0x001C, 0x2775, 0}, {0x001C, 0x2AA2, 0}, {0x001C, 0x2AC1, 0}, {0x001C, 0x2AEB, 0}, {0x001C, 0x2B14, 0},
    {0x001C, 0x2B33, 0}, {0x001C, 0x2B7E, 0}, {0x001C, 0x2C03, 0}, {0x001C, 0x2CCF, 0}, {0x001C, 0x2DD3, 0},
    {0x001C, 0x2E10, 0}, {0x001C, 0x2E7D, 0}, {0x001C, 0x2F2D, 0}, {0x001C, 0x3171, 2}, {0x001C, 0x31B4, 0},
    {0x001E, 0x0013, 4}, {0x001E, 0x00BF, 6}, {0x001E, 0x0249, 0}, {0x001E, 0x02ED, 0}, {0x001E, 0x0401, 2},
    {0x001E, 0x0510, 0}, {0x001E, 0x0751, 0}, {0x001E, 0x083A, 0}, {0x001E, 0x0928, 0}, {0x001E, 0x09D7, 0},
    {0x0020, 0x0000, 4}, {0x0020, 0x0355, 4}, {0x0020, 0x04C9, 0}, {0x0020, 0x0916, 4}, {0x0020, 0x0B14, 16},
    {0x0020, 0x0C06, 0}, {0x0020, 0x0D38, 8}, {0x0020, 0x0ECD, 0}, {0x0020, 0x11AC, 0}, {0x0020, 0x12E8, 0},
    {0x0023, 0x0030, 16}, {0x0023, 0x0239, 8}, {0x0023, 0x0361, 0}, {0x0025, 0x0511, 4}, {0x0025, 0x156D, 8},
    {0x002F, 0x0000, 0}, {0x002F, 0x0131, 4}, {0x002F, 0x01F6, 4}, {0x002F, 0x031A, 4}, {0x002F, 0x0666, 8},
    {0x002F, 0x0880, 4}, {0x002F, 0x09DF, 8}, {0x002F, 0x0D45, 12}, {0x002F, 0x0E45, 8}, {0x002F, 0x0FFF, 2},
    {0x002F, 0x10F6, 0}, {0x002F, 0x122B, 4}, {0x0031, 0x0203, 4}, {0x0031, 0x02EB, 8}, {0x0031, 0x03E4, 4},
    {0x0031, 0x0545, 4}, {0x0031, 0x0675, 12}, {0x0031, 0x07F2, 4}, {0x0031, 0x0B3C, 4}, {0x0031, 0x0F4F, 4},
    {0x0031, 0x0FC1, 4}, {0x0031, 0x10D7, 4}, {0x0031, 0x128D, 8}, {0x0031, 0x13CA, 4}, {0x0033, 0x0810, 0},
    {0x0033, 0x11B4, 0}, {0x0033, 0x1244, 0}, {0x0033, 0x12E1, 0}, {0x0033, 0x1577, 2}, {0x0033, 0x19F5, 0},
    {0x0038, 0x0000, 2}, {0x0038, 0x001F, 10}, {0x0038, 0x0058, 10}, {0x0038, 0x0FAC, 6}, {0x0038, 0x1545, 6},
    {0x0038, 0x15EB, 8}, {0x0038, 0x2002, 2}, {0x0038, 0x2122, 6}, {0x005E, 0x0123, 4}, {0x005E, 0x0191, 10},
    {0x005E, 0x02F9, 16}, {0x005E, 0x0627, 4}, {0x005E, 0x0D23, 4}, {0x005E, 0x0E52, 2}, {0x005E, 0x0E82, 8},
    {0x005E, 0x1085, 8}, {0x005E, 0x1351, 8}, {0x005E, 0x1406, 14}, {0x005E, 0x17F6, 8}, {0x005E, 0x1884, 18},
    {0x005E, 0x1B1E, 12}, {0x005E, 0x1BF8, 8}, {0x005E, 0x2574, 8}, {0x005E, 0x263D, 8}, {0x005E, 0x26B0, 12},
    {0x005E, 0x2908, 4}, {0x005E, 0x2998, 8}, {0x005E, 0x2AA0, 14}, {0x005E, 0x2C3D, 18}, {0x005E, 0x2DFA, 22},
    {0x005E, 0x32E6, 6}, {0x005E, 0x3389, 6}, {0x005E, 0x3558, 18}, {0x005E, 0x37E4, 10}, {0x0068, 0x0000, 6},
    {0x0068, 0x0109, 6}, {0x0068, 0x0236, 2}, {0x0068, 0x0294, 0}, {0x0068, 0x04DF, 0}, {0x0068, 0x05EE, 2},
    {0x0068, 0x0648, 0}, {0x0068, 0x068D, 0}, {0x0068, 0x073B, 0}, {0x0068, 0x0818, 0}, {0x006A, 0x0000, 4},
    {0x006A, 0x0159, 4}, {0x006A, 0x019C, 4}, {0x006A, 0x0214, 0}, {0x006A, 0x025C, 4}, {0x006A, 0x036C, 2},
    {0x006A, 0x04A1, 0}, {0x006A, 0x05A4, 0}, {0x006A, 0x077A, 4}, {0x006A, 0x0824, 0}, {0x006A, 0x090A, 0},
    {0x006A, 0x0B5B, 0}, {0x006A, 0x0E37, 8}, {0x006A, 0x0FBC, 0}, {0x006A, 0x13F1, 4}, {0x006A, 0x14A9, 0},
    {0x006A, 0x1601, 0}, {0x006A, 0x1780, 0}, {0x006A, 0x18E5, 0}, {0x006A, 0x1A97, 0}, {0x006A, 0x1C59, 0},
    {0x006C, 0x056C, 0}, {0x006C, 0x1F37, 0}, {0x006C, 0x2033, 4}, {0x006C, 0x209F, 0}, {0x006C, 0x29AE, 0},
    {0x006C, 0x306D, 0}, {0x006C, 0x3291, 4}, {0x006C, 0x33E7, 0}, {0x006C, 0x34DF, 6}, {0x006C, 0x35BE, 8},
    {0x006C, 0x382D, 0}, {0x006C, 0x3F31, 4}, {0x006C, 0x3FB3, 4}, {0x006C, 0x408C, 4}, {0x006C, 0x4235, 6},
    {0x006C, 0x42ED, 8}, {0x006F, 0x0010, 4}, {0x006F, 0x01B8, 4}, {0x006F, 0x02AE, 0}, {0x006F, 0x032F, 8},
    {0x006F, 0x0482, 2}, {0x006F, 0x069E, 8}, {0x006F, 0x0AEC, 12}, {0x006F, 0x0EC4, 6}, {0x006F, 0x1446, 4},
    {0x006F, 0x1D58, 0}, {0x0075, 0x0006, 8}, {0x0077, 0x004A, 0}, {0x0077, 0x050D, 0}, {0x0077, 0x0608, 0},
    {0x0077, 0x0901, 4}, {0x0077, 0x0D70, 4}, {0x0077, 0x0EF8, 4}, {0x0077, 0x14D0, 4}, {0x0077, 0x1734, 4},
    {0x0077, 0x17ED, 4}, {0x0077, 0x189D, 4}, {0x0077, 0x1A8A, 8}, {0x0077, 0x1CEE, 4}, {0x0077, 0x1F52, 8},
    {0x0077, 0x2156, 0}, {0x0077, 0x24A7, 0}, {0x0077, 0x275B, 8}, {0x0077, 0x28BE, 4}, {0x0077, 0x299C, 12},
    {0x007D, 0x0000, 4}, {0x007D, 0x02F2, 4}, {0x007D, 0x03A3, 0}, {0x007D, 0x03D5, 4}, {0x007D, 0x047A, 4},
    {0x007D, 0x05F0, 2}, {0x007D, 0x0721, 0}, {0x007D, 0x0871, 0}, {0x007D, 0x0925, 8}, {0x007D, 0x09E7, 8},
    {0x007D, 0x0B0A, 0}, {0x007D, 0x0BB2, 4}, {0x007F, 0x0054, 10}, {0x007F, 0x0203, 2}, {0x007F, 0x0294, 8},
    {0x007F, 0x0A88, 8}, {0x007F, 0x0B93, 8}, {0x0086, 0x07D6, 2}, {0x0086, 0x08C3, 14}, {0x0086, 0x0F4F, 6},
    {0x0086, 0x228A, 0}, {0x0086, 0x2764, 8}, {0x0086, 0x28BC, 12}, {0x0086, 0x295B, 8}, {0x009E, 0x0000, 12},
    {0x009E, 0x0026, 10}, {0x009E, 0x0160, 6}, {0x009E, 0x02FA, 6}, {0x009E, 0x0D63, 8}, {0x009E, 0x0DE3, 4},
    {0x009E, 0x0E52, 12}, {0x009E, 0x0FD2, 4}, {0x009E, 0x100A, 4}, {0x009E, 0x1656, 20}, {0x00BA, 0x0442, 16},
    {0x00BA, 0x0767, 4}, {0x00BA, 0x08EF, 8}, {0x00BA, 0x0973, 10}, {0x00BA, 0x0B73, 4}, {0x00BA, 0x1037, 2},
    {0x00BA, 0x1073, 2}, {0x00BA, 0x16EC, 12}, {0x00BA, 0x17E3, 0}, {0x00BA, 0x1816, 10}, {0x00BA, 0x1892, 8},
    {0x00BA, 0x19DE, 2}, {0x00BA, 0x2199, 10}, {0x00BA, 0x272A, 2}, {0x00BA, 0x290B, 0}, {0x03B0, 0x00CB, 6},
    {0x03B0, 0x01DA, 4}, {0x03B0, 0x03BD, 22}, {0x03B4, 0x0000, 0}, {0x03B4, 0x00C7, 4}, {0x03B4, 0x00FB, 4},
    {0x03B4, 0x012F, 4}, {0x03B9, 0x0000, 10}, {0x03B9, 0x0050, 8}, {0x03B9, 0x0070, 8}, {0x03B9, 0x048F, 4},
    {0x03BD, 0x0000, 6}, {0x03BD, 0x0174, 0}, {0x03BD, 0x0211, 8}, {0x03BD, 0x031F, 4}, {0x03BD, 0x047B, 6},
    {0x03BD, 0x05F3, 0}, {0x03C6, 0x0000, 12}, {0x03C6, 0x0068, 0}, {0x03C6, 0x0127, 4}, {0x03C6, 0x02D5, 4},
    {0x03C6, 0x03A0, 0}, {0x03C6, 0x04BE, 12}, {0x03C6, 0x052B, 6}, {0x03C6, 0x06E9, 4}, {0x03C6, 0x071A, 6},
    {0x03C6, 0x07D4, 6}, {0x03C6, 0x0996, 8}, {0x03C6, 0x0BE7, 4}, {0x03C6, 0x0C0F, 4}, {0x03C6, 0x0C5F, 4},
    {0x03F1, 0x0000, 10}, {0x03F1, 0x0137, 8}, {0x0464, 0x007B, 6}, {0x0464, 0x00CF, 2}, {0x0464, 0x248E, 12},
    {0x0464, 0x2595, 4}, {0x0709, 0x09E3, 8}, {0x0802, 0x0040, 10}, {0x0802, 0x02EB, 4}, {0x0802, 0x0356, 8},
    {0x0899, 0x0059, 0}, {0x08AE, 0x0000, 0}, {0x08AE, 0x006C, 2}, {0x08AE, 0x137C, 0}, {0x08AE, 0x13B1, 0},
    {0x08AE, 0x1742, 2}, {0x08AE, 0x17AE, 2}, {0x08AE, 0x181A, 2},
};

typedef struct { uint16_t unit, entry; unsigned calls, refuse, misreturn, wrong_bp; pr_dos16_cpu at_call; } host;
static uint8_t ram[PR_DOS16_RAM_SIZE], snapshot[PR_DOS16_RAM_SIZE];
static unsigned checks, failures;

static void expect(int ok, const char *name, const char *what)
{
    ++checks;
    if (!ok) {
        ++failures;
        printf("FAIL %s: %s\n", name, what);
    }
}
static uint16_t word(uint16_t seg, uint16_t off)
{
    size_t at = ((size_t)seg << 4) + off;
    return (uint16_t)(ram[at] | ram[at + 1u] << 8);
}
static int outside(void *context, uint16_t seg, uint16_t off, uint8_t *memory, pr_dos16_cpu *cpu)
{
    host *h = context;
    ++h->calls;
    if (h->calls > 1000u) { /* never hang */
        expect(0, "stub", "more than 1000 outside calls");
        return 0;
    }
    if (h->calls == h->refuse) {
        h->at_call = *cpu;
        memcpy(snapshot, memory, sizeof snapshot);
        return 0;
    }
    const callee *list = seg ? far_callees : near_callees;
    size_t count = seg ? sizeof far_callees / sizeof *far_callees : sizeof near_callees / sizeof *near_callees;
    uint16_t place = seg ? seg : h->unit;
    for (size_t i = 0; i < count; ++i) {
        if (list[i].place != place || list[i].off != off)
            continue;
        cpu->ip = word(cpu->ss, cpu->sp);
        cpu->cs = word(cpu->ss, (uint16_t)(cpu->sp + 2u));
        cpu->sp = (uint16_t)(cpu->sp + 4u + list[i].bytes);
        cpu->ax = 1u;
        if (h->calls > 32u) { /* let a loop that waits for a certain answer end */
            cpu->ax = (uint16_t)h->calls;
            cpu->flags ^= 0x40u;
        }
        if (h->calls > 64u) { /* a search that goes on while something is found, and the script loop, which runs until DS:442E is set */
            cpu->ax = 0u;
            memory[0x3442Eu] = 1u;
        }
        if (h->calls > 128u && seg == 0x03C5u && off == 0x002Au) /* a menu that only the key E ends */
            cpu->ax = 0x45u;
        if (h->calls > 256u && h->unit == 0x006Cu && seg == 0x03C5u && off == 0x002Au) /* a menu that only the key K ends */
            cpu->ax = 0x4Bu;
        if (h->calls > 256u && h->unit == 0x006Cu && cpu->ip == 0x02FDu) { /* 6Ch +0161h: the key L with its entry on and the mode set ends the menu */
            cpu->ax = 0x4Cu;
            memory[((uint32_t)cpu->ds << 4) + 0x0768u] = 1u;
            memory[((uint32_t)cpu->ds << 4) + 0x49F3u] = 1u;
        }
        if (h->calls > 256u && h->unit == 0x0086u && cpu->ip == 0x01EDu) /* 86h +008Ah: the key is not one that repeats the list */
            cpu->flags &= (uint16_t)~0x40u;
        /* These zero-filled smoke fixtures use the ordinary finite paths. */
        if (h->unit == 0x001Cu && h->entry == 0x32F8u && cpu->ip == 0x339Au)
            memory[(((size_t)cpu->ds << 4) + 0x49FFu) & (PR_DOS16_RAM_SIZE - 1u)] = 1u;
        if (h->unit == 0x005Eu && h->entry == 0x1406u && cpu->ip == 0x1452u)
            cpu->ax = 0u; /* not a special target: no special counter is populated */
        if (h->unit == 0x006Cu && h->entry == 0x056Cu && cpu->ip == 0x077Au)
            cpu->ax = 0u; /* cancel the synthetic race picker */
        if (h->unit == 0x006Cu && h->entry == 0x382Du) {
            if (cpu->ip == 0x39FEu)
                cpu->ax = 0x58u; /* synthetic key outside the editor's menu string */
            if (cpu->ip == 0x3E52u)
                cpu->flags &= (uint16_t)~0x40u; /* key not in the menu string */
            if (cpu->ip == 0x3F1Cu)
                cpu->ax = 0x59u; /* accept confirmation */
        }
        if (h->unit == 0x006Cu && h->entry == 0x42EDu && cpu->ip == 0x4303u)
            cpu->ax = cpu->dx = 0u; /* zero result from the initial conversion */
        if (h->unit == 0x03B0u && h->entry == 0x03BDu && cpu->ip == 0x0577u)
            cpu->ax = 0x1Bu; /* Escape ends this menu */
        if (h->calls == h->misreturn) {
            cpu->ip ^= 1u;
            h->at_call = *cpu;
            memcpy(snapshot, memory, sizeof snapshot);
        }
        if (h->calls == h->wrong_bp) {
            cpu->bp ^= 2u;
            h->at_call = *cpu;
            memcpy(snapshot, memory, sizeof snapshot);
        }
        return 1;
    }
    expect(0, "stub", "unknown callee");
    return 0;
}
static pr_dos16_cpu start(const row *r)
{
    pr_dos16_cpu cpu = {0};
    memset(ram, 0, sizeof ram);
    cpu.cs = 0xF000u; cpu.ip = r->entry; cpu.ds = 0x3000u; cpu.ss = 0xE000u; cpu.sp = 0x8000u; cpu.bp = 0x4321u; cpu.flags = 2u;
    ram[0xE8000] = 0x78u; ram[0xE8001] = 0x56u;   /* return IP */
    ram[0xE8002] = 0x34u; ram[0xE8003] = 0x12u;   /* return CS */
    ram[0xE800B] = 0x40u;                         /* far pointers 4000:0000 and 5000:0000 */
    ram[0xE800F] = 0x50u;
    return cpu;
}

unsigned test_dos16_adc16(unsigned *checks); /* test_dos16_adc16.c */
unsigned test_dos16_helpers(unsigned *checks); /* test_dos16_helpers.c */

int main(void)
{
    failures += test_dos16_adc16(&checks);
    failures += test_dos16_helpers(&checks);
    for (size_t i = 0; i < sizeof rows / sizeof *rows; ++i) {
        const row *r = &rows[i];
        const uint16_t unit = (uint16_t)strtoul(r->name + 4, NULL, 16);
        host h = {.unit = unit, .entry = r->entry};
        pr_dos16_cpu cpu = start(r), before = cpu;
        expect(r->run(NULL, sizeof ram, &cpu, outside, &h) == PR_DOS16_ARGUMENT, r->name, "null RAM");
        expect(r->run(ram, sizeof ram - 1u, &cpu, outside, &h) == PR_DOS16_ARGUMENT, r->name, "RAM size");
        expect(r->run(ram, sizeof ram, NULL, outside, &h) == PR_DOS16_ARGUMENT, r->name, "null CPU");
        expect(r->run(ram, sizeof ram, &cpu, NULL, &h) == PR_DOS16_ARGUMENT, r->name, "null callback");
        ++cpu.ip;
        expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_ARGUMENT, r->name, "entry IP");
        --cpu.ip;
        expect(!memcmp(&cpu, &before, sizeof cpu) && h.calls == 0u, r->name, "argument errors change nothing");

        expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_OK, r->name, "normal status");
        expect(cpu.ip == 0x5678u && cpu.cs == 0x1234u && cpu.bp == 0x4321u &&
               cpu.sp == (uint16_t)(0x8004u + r->argument_bytes), r->name, "normal return");
        expect(h.calls == r->calls, r->name, "number of outside calls");

        for (unsigned k = 1; k <= r->calls; ++k) {
            h = (host){.unit = unit, .entry = r->entry};
            h.refuse = k;
            cpu = start(r);
            expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_CALL_ABORT, r->name, "refused call status");
            expect(h.calls == k && !memcmp(&cpu, &h.at_call, sizeof cpu) && !memcmp(ram, snapshot, sizeof ram), r->name, "refused call state");
            h = (host){.unit = unit, .entry = r->entry};
            h.misreturn = k;
            cpu = start(r);
            expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_TRANSFER, r->name, "transfer status");
            expect(h.calls == k && !memcmp(&cpu, &h.at_call, sizeof cpu) && !memcmp(ram, snapshot, sizeof ram), r->name, "transfer state");
            h = (host){.unit = unit, .entry = r->entry};
            h.wrong_bp = k;
            cpu = start(r);
            expect(r->run(ram, sizeof ram, &cpu, outside, &h) == PR_DOS16_TRANSFER, r->name, "changed BP status");
            expect(h.calls == k && !memcmp(&cpu, &h.at_call, sizeof cpu) && !memcmp(ram, snapshot, sizeof ram), r->name, "changed BP state");
        }
    }
    printf("dos16 handlers: %u checks, %u failed\n", checks, failures);
    return failures != 0u;
}
