/* The start-up order of START.EXE and the 44 empty unit initializations.
 * Each empty original is PUSH BP; MOV BP,SP; POP BP; RETF and nothing else: a Turbo Pascal unit
 * without initialization code. They count for nothing (class empty_unit_init) and stand here so
 * that a port has the whole sequence. Checked by tools/overlay/startup_units.py. */
#include "poolrad/recovered/startup_units.h"

static void ovl_0017_0809(void) {}
static void ovl_0019_0359(void) {}
static void ovl_001c_3508(void) {}
static void ovl_001e_0f32(void) {}
static void ovl_0020_1671(void) {}
static void ovl_0023_0798(void) {}
static void ovl_0025_2215(void) {}
static void ovl_002f_127a(void) {}
static void ovl_0031_1922(void) {}
static void ovl_0033_1f8d(void) {}
static void ovl_0036_0615(void) {}
static void ovl_0038_38a9(void) {}
static void ovl_005e_3c6d(void) {}
static void ovl_0068_10a7(void) {}
static void ovl_006a_1fd9(void) {}
static void ovl_006c_4454(void) {}
static void ovl_006f_23e0(void) {}
static void ovl_0075_08f6(void) {}
static void ovl_0077_2b0d(void) {}
static void ovl_007d_0e60(void) {}
static void ovl_007f_2256(void) {}
static void ovl_0086_37b0(void) {}
static void ovl_009b_045e(void) {}
static void ovl_009e_1932(void) {}
static void ovl_03b0_1245(void) {}
static void ovl_03b4_02a0(void) {}
static void ovl_03b6_0283(void) {}
static void ovl_03b9_07c0(void) {}
static void ovl_03bd_1206(void) {}
static void ovl_03c2_0bd9(void) {}
static void ovl_03c6_12fb(void) {}
static void ovl_03ce_0640(void) {}
static void ovl_03d2_00f7(void) {}
static void ovl_040c_02ad(void) {}
static void res_image_03c3e(void) {}
static void res_image_03da0(void) {}
static void res_image_03ed0(void) {}
static void res_image_04277(void) {}
static void res_image_0708a(void) {}
static void res_image_08012(void) {}
static void res_image_08988(void) {}
static void res_image_08acc(void) {}
static void res_image_08cb2(void) {}
static void res_image_0a310(void) {}

const pr_startup_unit pr_startup_units[PR_STARTUP_UNITS] = {
    {0x0006, 0x0AF8, 0x0000, NULL, NULL},
    {0x000B, 0x0A40, 0x0000, NULL, NULL},
    {0x0010, 0x0A31, 0x0000, "RES_IMAGE_0A310", res_image_0a310},
    {0x0015, 0x08AE, 0x01D2, "RES_IMAGE_08CB2", res_image_08cb2},
    {0x001A, 0x0899, 0x013C, "RES_IMAGE_08ACC", res_image_08acc},
    {0x001F, 0x0802, 0x0968, "RES_IMAGE_08988", res_image_08988},
    {0x0024, 0x0709, 0x0F82, "RES_IMAGE_08012", res_image_08012},
    {0x0029, 0x0464, 0x2A4A, "RES_IMAGE_0708A", res_image_0708a},
    {0x002E, 0x042B, 0x00A4, "RES_IMAGE_04354", NULL},
    {0x0033, 0x0428, 0x0020, "OVL_040C_02AD", ovl_040c_02ad},
    {0x0038, 0x03F1, 0x0367, "RES_IMAGE_04277", res_image_04277},
    {0x003D, 0x03EE, 0x0020, "OVL_03D2_00F7", ovl_03d2_00f7},
    {0x0042, 0x03ED, 0x0000, "RES_IMAGE_03ED0", res_image_03ed0},
    {0x0047, 0x03E9, 0x0020, "OVL_03CE_0640", ovl_03ce_0640},
    {0x004C, 0x03E0, 0x0020, "OVL_03C6_12FB", ovl_03c6_12fb},
    {0x0051, 0x03DB, 0x0020, "OVL_03C2_0BD9", ovl_03c2_0bd9},
    {0x0056, 0x03DA, 0x0000, "RES_IMAGE_03DA0", res_image_03da0},
    {0x005B, 0x03D5, 0x0020, "OVL_03BD_1206", ovl_03bd_1206},
    {0x0060, 0x03D0, 0x0020, "OVL_03B9_07C0", ovl_03b9_07c0},
    {0x0065, 0x03CD, 0x0020, "OVL_03B6_0283", ovl_03b6_0283},
    {0x006A, 0x03CA, 0x0020, "OVL_03B4_02A0", ovl_03b4_02a0},
    {0x006F, 0x03C5, 0x0020, "OVL_03B0_1245", ovl_03b0_1245},
    {0x0074, 0x00BA, 0x309E, "RES_IMAGE_03C3E", res_image_03c3e},
    {0x0079, 0x00B0, 0x0020, "OVL_009E_1932", ovl_009e_1932},
    {0x007E, 0x00AC, 0x0020, "OVL_009B_045E", ovl_009b_045e},
    {0x0083, 0x0096, 0x0020, "OVL_0086_37B0", ovl_0086_37b0},
    {0x0088, 0x008F, 0x0020, "OVL_007F_2256", ovl_007f_2256},
    {0x008D, 0x008C, 0x0020, "OVL_007D_0E60", ovl_007d_0e60},
    {0x0092, 0x0085, 0x0020, "OVL_0077_2B0D", ovl_0077_2b0d},
    {0x0097, 0x0082, 0x0020, "OVL_0075_08F6", ovl_0075_08f6},
    {0x009C, 0x007C, 0x0020, "OVL_006F_23E0", ovl_006f_23e0},
    {0x00A1, 0x0078, 0x0020, "OVL_006C_4454", ovl_006c_4454},
    {0x00A6, 0x0075, 0x0020, "OVL_006A_1FD9", ovl_006a_1fd9},
    {0x00AB, 0x0072, 0x0020, "OVL_0068_10A7", ovl_0068_10a7},
    {0x00B0, 0x0068, 0x0020, "OVL_005E_3C6D", ovl_005e_3c6d},
    {0x00B5, 0x0041, 0x0020, "OVL_0038_38A9", ovl_0038_38a9},
    {0x00BA, 0x003E, 0x0020, "OVL_0036_0615", ovl_0036_0615},
    {0x00BF, 0x003B, 0x0020, "OVL_0033_1F8D", ovl_0033_1f8d},
    {0x00C4, 0x0038, 0x0020, "OVL_0031_1922", ovl_0031_1922},
    {0x00C9, 0x0035, 0x0020, "OVL_002F_127A", ovl_002f_127a},
    {0x00CE, 0x002B, 0x0020, "OVL_0025_2215", ovl_0025_2215},
    {0x00D3, 0x0028, 0x0020, "OVL_0023_0798", ovl_0023_0798},
    {0x00D8, 0x0025, 0x0020, "OVL_0020_1671", ovl_0020_1671},
    {0x00DD, 0x0022, 0x0020, "OVL_001E_0F32", ovl_001e_0f32},
    {0x00E2, 0x001F, 0x0020, "OVL_001C_3508", ovl_001c_3508},
    {0x00E7, 0x001C, 0x0020, "OVL_0019_0359", ovl_0019_0359},
    {0x00EC, 0x0019, 0x0020, "OVL_0017_0809", ovl_0017_0809},
    {0x00F1, 0x0016, 0x0020, "OVL_0016_00AC", NULL},
};

bool pr_startup_run(bool (*real)(void *context, const pr_startup_unit *unit), void *context)
{
    for (size_t i = 0; i < PR_STARTUP_UNITS; ++i) {
        const pr_startup_unit *unit = &pr_startup_units[i];
        if (unit->empty)
            unit->empty();
        else if (!real || !real(context, unit))
            return false;
    }
    return true;
}
