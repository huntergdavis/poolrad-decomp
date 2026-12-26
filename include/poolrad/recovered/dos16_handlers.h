#ifndef POOLRAD_RECOVERED_DOS16_HANDLERS_H
#define POOLRAD_RECOVERED_DOS16_HANDLERS_H

#include <stddef.h>
#include <stdint.h>

/* Original routines in readable C on flat RAM. Each takes the machine as it is at the
 * routine's first instruction and leaves it as the original does. Most are entered by a
 * far call and end in RETF. Some are entered by a near call and end in RET, or by an
 * interrupt and end in IRET, and some never return: the Halt, a DOS call that ends the
 * program, or a far jump through memory. */
#define PR_DOS16_RAM_SIZE 0x100000u

typedef struct {
    uint16_t ax, bx, cx, dx, si, di, bp, sp, cs, ip, ds, es, ss, flags;
} pr_dos16_cpu;

typedef enum {
    PR_DOS16_OK = 0,
    PR_DOS16_ARGUMENT,   /* null pointer, RAM not 1 MiB, or IP not the entry; nothing changed */
    PR_DOS16_CALL_ABORT, /* the callback refused an outside call; state is as at the callee's entry */
    PR_DOS16_TRANSFER    /* an outside call came back to another CS:IP or with another BP; state is as it left it */
} pr_dos16_status;

/* Runs one outside call. The return address is pushed and CS:IP is the target.
 * seg and off are the call's segment and offset in the original file; seg is 0
 * for a near call inside the unit. Return 0 to refuse the call.
 * An outside routine returns with the caller's BP; otherwise the C stops with
 * PR_DOS16_TRANSFER. docs/re/DOS16_OUTSIDE_CALLS.md says what is known of the original's. */
/* A routine with IN, OUT, INT or a far jump through memory reports each one to the
 * same callback, with one of these as seg. off is the port, the interrupt number or,
 * for the jump, the offset of the jump instruction itself, not where it goes. CS:IP is
 * the instruction; for the jump CS:IP is already the target, and the routine does not
 * go on. For IN the callback sets AL. For IN, OUT and INT the
 * callback also sets IP to the address behind the instruction; any other value stops the C
 * with PR_DOS16_TRANSFER. After INT 21h with AH=4Ch the routine does not go on either. */
#define PR_DOS16_EVENT_OUT 0xFFF0u
#define PR_DOS16_EVENT_IN 0xFFF1u
#define PR_DOS16_EVENT_INT 0xFFF2u
#define PR_DOS16_EVENT_JUMP 0xFFF3u

typedef int (*pr_dos16_call)(void *context, uint16_t seg, uint16_t off,
                             uint8_t *ram, pr_dos16_cpu *cpu);

typedef pr_dos16_status pr_dos16_handler(uint8_t *ram, size_t ram_size, pr_dos16_cpu *cpu,
                                         pr_dos16_call call, void *context);

pr_dos16_handler pr_ovl_0019_00fd;
pr_dos16_handler pr_ovl_001c_0bd1;
pr_dos16_handler pr_ovl_001c_179b;
pr_dos16_handler pr_ovl_0031_0fc1;
pr_dos16_handler pr_ovl_0033_1244;
pr_dos16_handler pr_ovl_0033_1e31;
pr_dos16_handler pr_ovl_0038_0058;
pr_dos16_handler pr_ovl_0038_0775;
pr_dos16_handler pr_ovl_0038_09c0;
pr_dos16_handler pr_ovl_0038_0b1b;
pr_dos16_handler pr_ovl_0038_0c4b;
pr_dos16_handler pr_ovl_0038_10de;
pr_dos16_handler pr_ovl_005e_2414;
pr_dos16_handler pr_ovl_005e_3b93;
pr_dos16_handler pr_ovl_0068_073b;
pr_dos16_handler pr_ovl_006c_1f37;
pr_dos16_handler pr_ovl_005e_0191;
pr_dos16_handler pr_ovl_03b0_0d9a;
pr_dos16_handler pr_ovl_005e_20c3;
pr_dos16_handler pr_ovl_0077_1cee;
pr_dos16_handler pr_ovl_001c_1ef8;
pr_dos16_handler pr_ovl_006c_056c;
pr_dos16_handler pr_ovl_0020_0000;
pr_dos16_handler pr_res_0464_2632;
pr_dos16_handler pr_ovl_007d_0000;
pr_dos16_handler pr_ovl_0036_002d;
pr_dos16_handler pr_ovl_006c_209f;
pr_dos16_handler pr_res_00ba_1a29;
pr_dos16_handler pr_ovl_006c_29ae;
pr_dos16_handler pr_ovl_006c_382d;
pr_dos16_handler pr_res_0464_1484;
pr_dos16_handler pr_res_00ba_1073;
pr_dos16_handler pr_res_00ba_16ec;
pr_dos16_handler pr_ovl_03bd_05fd;
pr_dos16_handler pr_res_0464_1e5c;
pr_dos16_handler pr_ovl_007f_19b2;
pr_dos16_handler pr_ovl_005e_2dfa;
pr_dos16_handler pr_res_08ae_160b;
pr_dos16_handler pr_ovl_009e_02fa;
pr_dos16_handler pr_ovl_0086_3092;
pr_dos16_handler pr_ovl_0025_054e;
pr_dos16_handler pr_ovl_0025_1a6f;
pr_dos16_handler pr_ovl_006f_01b8;
pr_dos16_handler pr_ovl_006f_02ae;
pr_dos16_handler pr_ovl_03b9_00a2;
pr_dos16_handler pr_ovl_006a_0fbc;
pr_dos16_handler pr_ovl_006f_1602;
pr_dos16_handler pr_ovl_0017_0627;
pr_dos16_handler pr_ovl_001c_0450;
pr_dos16_handler pr_ovl_001c_2775;
pr_dos16_handler pr_ovl_001c_32f8;
pr_dos16_handler pr_ovl_0020_04c9;
pr_dos16_handler pr_ovl_002f_031a;
pr_dos16_handler pr_ovl_005e_0712;
pr_dos16_handler pr_ovl_005e_08b2;
pr_dos16_handler pr_ovl_005e_1406;
pr_dos16_handler pr_ovl_005e_1e16;
pr_dos16_handler pr_ovl_0068_0294;
pr_dos16_handler pr_ovl_0068_0d6d;
pr_dos16_handler pr_ovl_006c_42ed;
pr_dos16_handler pr_ovl_007f_0ceb;
pr_dos16_handler pr_ovl_03b0_03bd;
pr_dos16_handler pr_ovl_03c6_0e11;
pr_dos16_handler pr_ovl_0031_13ca;
pr_dos16_handler pr_ovl_006f_069e;
pr_dos16_handler pr_ovl_0077_004a;
pr_dos16_handler pr_ovl_0077_0ef8;
pr_dos16_handler pr_ovl_0086_1b11;
pr_dos16_handler pr_ovl_001c_2f2d;
pr_dos16_handler pr_res_0802_0000;
pr_dos16_handler pr_res_0802_0020;
pr_dos16_handler pr_res_0802_0175;
pr_dos16_handler pr_res_08ae_0000;
pr_dos16_handler pr_res_08ae_006c;
pr_dos16_handler pr_res_08ae_00dc;
pr_dos16_handler pr_res_08ae_017b;
pr_dos16_handler pr_res_08ae_01a5;
pr_dos16_handler pr_res_08ae_137c;
pr_dos16_handler pr_res_08ae_13b1;
pr_dos16_handler pr_res_08ae_13ea;
pr_dos16_handler pr_res_08ae_1477;
pr_dos16_handler pr_res_08ae_14ec;
pr_dos16_handler pr_res_08ae_157a;
pr_dos16_handler pr_res_08ae_1742;
pr_dos16_handler pr_res_08ae_17ae;
pr_dos16_handler pr_res_08ae_181a;
pr_dos16_handler pr_ovl_0016_0042;
pr_dos16_handler pr_ovl_0016_00ac;
pr_dos16_handler pr_ovl_002f_007a;
pr_dos16_handler pr_ovl_0033_19f5;
pr_dos16_handler pr_ovl_0086_0c20;
pr_dos16_handler pr_ovl_0086_30d9;
pr_dos16_handler pr_ovl_009e_0000;
pr_dos16_handler pr_res_0000_00f6;
pr_dos16_handler pr_res_0709_0000;
pr_dos16_handler pr_ovl_001c_19b0;
pr_dos16_handler pr_ovl_001e_0510;
pr_dos16_handler pr_ovl_0031_0b3c;
pr_dos16_handler pr_ovl_0077_0ab3;
pr_dos16_handler pr_ovl_0038_2122;
pr_dos16_handler pr_ovl_002f_09df;
pr_dos16_handler pr_ovl_0020_0ecd;
pr_dos16_handler pr_ovl_0086_2c43;
pr_dos16_handler pr_ovl_005e_2908;
pr_dos16_handler pr_ovl_001e_09d7;
pr_dos16_handler pr_ovl_0023_0030;
pr_dos16_handler pr_ovl_0031_07f2;
pr_dos16_handler pr_ovl_005e_0e82;
pr_dos16_handler pr_ovl_005e_116a;
pr_dos16_handler pr_ovl_006a_05a4;
pr_dos16_handler pr_ovl_006a_0b5b;
pr_dos16_handler pr_ovl_006c_0161;
pr_dos16_handler pr_ovl_006f_1d58;
pr_dos16_handler pr_ovl_0077_2156;
pr_dos16_handler pr_ovl_0077_24a7;
pr_dos16_handler pr_ovl_0086_008a;
pr_dos16_handler pr_ovl_0086_295b;
pr_dos16_handler pr_ovl_005e_37e4;
pr_dos16_handler pr_ovl_0068_0989;
pr_dos16_handler pr_ovl_0077_14d0;
pr_dos16_handler pr_res_00ba_0442;
pr_dos16_handler pr_ovl_03c6_07d4;
pr_dos16_handler pr_ovl_001c_10d1;
pr_dos16_handler pr_ovl_0025_156d;
pr_dos16_handler pr_ovl_006a_04a1;
pr_dos16_handler pr_ovl_006c_33e7;
pr_dos16_handler pr_ovl_007d_03d5;
pr_dos16_handler pr_ovl_0086_2385;
pr_dos16_handler pr_ovl_0023_053e;
pr_dos16_handler pr_ovl_005e_3558;
pr_dos16_handler pr_ovl_006c_306d;
pr_dos16_handler pr_ovl_0086_2764;
pr_dos16_handler pr_res_042b_00a4;
pr_dos16_handler pr_ovl_001c_1db1;
pr_dos16_handler pr_ovl_0031_000f;
pr_dos16_handler pr_ovl_0031_10d7;
pr_dos16_handler pr_ovl_005e_1884;
pr_dos16_handler pr_ovl_005e_1b1e;
pr_dos16_handler pr_ovl_006a_090a;
pr_dos16_handler pr_ovl_006a_18e5;
pr_dos16_handler pr_ovl_007d_0721;
pr_dos16_handler pr_ovl_007d_09e7;
pr_dos16_handler pr_ovl_0086_08c3;
pr_dos16_handler pr_ovl_0086_1658;
pr_dos16_handler pr_ovl_009e_1344;
pr_dos16_handler pr_ovl_03bd_0000;
pr_dos16_handler pr_res_00ba_09e3;
pr_dos16_handler pr_res_00ba_255b;
pr_dos16_handler pr_res_00ba_1feb;
pr_dos16_handler pr_ovl_005e_0d23;
pr_dos16_handler pr_res_00ba_0767;
pr_dos16_handler pr_ovl_002f_10f6;
pr_dos16_handler pr_ovl_001e_00bf;
pr_dos16_handler pr_ovl_002f_01f6;
pr_dos16_handler pr_res_03f1_0000;
pr_dos16_handler pr_ovl_03b0_1140;
pr_dos16_handler pr_ovl_0075_06b3;
pr_dos16_handler pr_ovl_0017_0206;
pr_dos16_handler pr_ovl_002f_0e45;
pr_dos16_handler pr_ovl_005e_2aa0;
pr_dos16_handler pr_ovl_03b9_0050;
pr_dos16_handler pr_ovl_03b9_0070;
pr_dos16_handler pr_ovl_03b9_0697;
pr_dos16_handler pr_res_0802_0356;
pr_dos16_handler pr_ovl_006a_1780;
pr_dos16_handler pr_ovl_009e_0160;
pr_dos16_handler pr_ovl_006a_1c59;
pr_dos16_handler pr_ovl_005e_0627;
pr_dos16_handler pr_ovl_001e_0d09;
pr_dos16_handler pr_ovl_0020_0916;
pr_dos16_handler pr_ovl_0020_0d38;
pr_dos16_handler pr_ovl_005e_3389;
pr_dos16_handler pr_ovl_006f_0aec;
pr_dos16_handler pr_ovl_006a_1a97;
pr_dos16_handler pr_ovl_005e_3a86;
pr_dos16_handler pr_ovl_03c6_052b;
pr_dos16_handler pr_ovl_0075_02a4;
pr_dos16_handler pr_ovl_0086_151b;
pr_dos16_handler pr_ovl_0077_0608;
pr_dos16_handler pr_ovl_005e_02f9;
pr_dos16_handler pr_ovl_0086_328a;
pr_dos16_handler pr_ovl_009e_0fd2;
pr_dos16_handler pr_res_0464_00ff;
pr_dos16_handler pr_ovl_0086_232f;
pr_dos16_handler pr_ovl_0038_165d;
pr_dos16_handler pr_ovl_0038_1671;
pr_dos16_handler pr_ovl_0038_1685;
pr_dos16_handler pr_ovl_0038_170b;
pr_dos16_handler pr_ovl_0038_2901;
pr_dos16_handler pr_ovl_0038_317a;
pr_dos16_handler pr_ovl_03c6_0105;
pr_dos16_handler pr_res_0464_00cf;
pr_dos16_handler pr_ovl_0025_0511;
pr_dos16_handler pr_ovl_0038_0bcf;
pr_dos16_handler pr_ovl_009e_100a;
pr_dos16_handler pr_ovl_009e_1041;
pr_dos16_handler pr_ovl_001c_3171;
pr_dos16_handler pr_ovl_03b9_0000;
pr_dos16_handler pr_ovl_03b6_0207;
pr_dos16_handler pr_ovl_0025_1788;
pr_dos16_handler pr_ovl_03bd_0174;
pr_dos16_handler pr_res_00ba_272a;
pr_dos16_handler pr_ovl_03bd_05f3;
pr_dos16_handler pr_res_0709_0071;
pr_dos16_handler pr_res_0464_1596;
pr_dos16_handler pr_res_0464_2a0d;
pr_dos16_handler pr_ovl_0017_0000;
pr_dos16_handler pr_res_0709_017c;
pr_dos16_handler pr_res_0464_0000;
pr_dos16_handler pr_res_0464_1509;
pr_dos16_handler pr_res_0709_0b66;
pr_dos16_handler pr_ovl_006a_077a;
pr_dos16_handler pr_ovl_0086_190f;
pr_dos16_handler pr_ovl_001e_02ed;
pr_dos16_handler pr_ovl_03d2_0004;
pr_dos16_handler pr_ovl_001c_2ccf;
pr_dos16_handler pr_ovl_0075_0006;
pr_dos16_handler pr_ovl_0023_0361;
pr_dos16_handler pr_ovl_0020_0c06;
pr_dos16_handler pr_ovl_009e_0026;
pr_dos16_handler pr_ovl_0031_0545;
pr_dos16_handler pr_ovl_0031_03e4;
pr_dos16_handler pr_ovl_001c_0c74;
pr_dos16_handler pr_ovl_03c6_0127;
pr_dos16_handler pr_ovl_0077_1f52;
pr_dos16_handler pr_ovl_002f_0666;
pr_dos16_handler pr_ovl_006c_35be;
pr_dos16_handler pr_res_00ba_290b;
pr_dos16_handler pr_ovl_03ce_01c8;
pr_dos16_handler pr_ovl_001c_31b4;
pr_dos16_handler pr_ovl_0020_0b14;
pr_dos16_handler pr_ovl_0020_12e8;
pr_dos16_handler pr_ovl_0020_1527;
pr_dos16_handler pr_ovl_002f_0880;
pr_dos16_handler pr_ovl_0038_0233;
pr_dos16_handler pr_ovl_0038_1cad;
pr_dos16_handler pr_ovl_005e_26b0;
pr_dos16_handler pr_ovl_005e_2c3d;
pr_dos16_handler pr_ovl_006a_036c;
pr_dos16_handler pr_ovl_006f_0482;
pr_dos16_handler pr_ovl_006f_1262;
pr_dos16_handler pr_ovl_0077_0d70;
pr_dos16_handler pr_ovl_0077_1a8a;
pr_dos16_handler pr_ovl_007d_0c9a;
pr_dos16_handler pr_ovl_0086_1f41;
pr_dos16_handler pr_ovl_009e_0ae7;
pr_dos16_handler pr_ovl_009e_0f06;
pr_dos16_handler pr_ovl_03b4_0000;
pr_dos16_handler pr_ovl_03c6_0996;
pr_dos16_handler pr_res_00ba_2b5e;
pr_dos16_handler pr_res_00ba_08ef;
pr_dos16_handler pr_res_00ba_10ad;
pr_dos16_handler pr_res_00ba_1892;
pr_dos16_handler pr_res_00ba_19de;
pr_dos16_handler pr_res_00ba_234a;
pr_dos16_handler pr_res_00ba_27d9;
pr_dos16_handler pr_res_00ba_2b88;
pr_dos16_handler pr_res_00ba_2c48;
pr_dos16_handler pr_res_03f1_02e8;
pr_dos16_handler pr_res_0464_007b;
pr_dos16_handler pr_res_0709_0c3f;
pr_dos16_handler pr_res_0802_0212;
pr_dos16_handler pr_res_0802_0425;
pr_dos16_handler pr_res_0899_0122;
pr_dos16_handler pr_ovl_001c_0951;
pr_dos16_handler pr_ovl_001c_0994;
pr_dos16_handler pr_ovl_001c_25cb;
pr_dos16_handler pr_ovl_001c_2ac1;
pr_dos16_handler pr_ovl_001c_2b33;
pr_dos16_handler pr_ovl_001c_2dd3;
pr_dos16_handler pr_ovl_002f_0d45;
pr_dos16_handler pr_ovl_002f_0fff;
pr_dos16_handler pr_ovl_0038_017f;
pr_dos16_handler pr_ovl_0038_0a65;
pr_dos16_handler pr_ovl_0038_12fb;
pr_dos16_handler pr_ovl_0038_1399;
pr_dos16_handler pr_ovl_0038_1699;
pr_dos16_handler pr_ovl_0038_16e6;
pr_dos16_handler pr_ovl_0038_2730;
pr_dos16_handler pr_ovl_0038_2866;
pr_dos16_handler pr_ovl_0038_28bf;
pr_dos16_handler pr_ovl_0038_2eda;
pr_dos16_handler pr_ovl_005e_0c6a;
pr_dos16_handler pr_ovl_005e_1085;
pr_dos16_handler pr_ovl_005e_39d2;
pr_dos16_handler pr_ovl_006a_13f1;
pr_dos16_handler pr_ovl_007d_0925;
pr_dos16_handler pr_ovl_0086_0f4f;
pr_dos16_handler pr_ovl_0086_11dd;
pr_dos16_handler pr_ovl_0086_12a5;
pr_dos16_handler pr_ovl_0086_185b;
pr_dos16_handler pr_ovl_0086_2540;
pr_dos16_handler pr_ovl_0086_28bc;
pr_dos16_handler pr_ovl_0086_2f4d;
pr_dos16_handler pr_ovl_009e_1081;
pr_dos16_handler pr_ovl_03b0_10d1;
pr_dos16_handler pr_ovl_0038_1e77;
pr_dos16_handler pr_ovl_001c_03b4;
pr_dos16_handler pr_ovl_001c_0856;
pr_dos16_handler pr_ovl_001c_0f08;
pr_dos16_handler pr_ovl_001c_2b7e;
pr_dos16_handler pr_ovl_001c_2e10;
pr_dos16_handler pr_ovl_001e_0013;
pr_dos16_handler pr_ovl_001e_0249;
pr_dos16_handler pr_ovl_001e_0928;
pr_dos16_handler pr_ovl_0025_1684;
pr_dos16_handler pr_ovl_0038_1168;
pr_dos16_handler pr_ovl_0038_18b5;
pr_dos16_handler pr_ovl_0038_1aaa;
pr_dos16_handler pr_ovl_0038_2f57;
pr_dos16_handler pr_ovl_005e_0123;
pr_dos16_handler pr_ovl_0068_0818;
pr_dos16_handler pr_ovl_006a_1e6f;
pr_dos16_handler pr_ovl_006f_0010;
pr_dos16_handler pr_ovl_006f_22d5;
pr_dos16_handler pr_ovl_0077_1734;
pr_dos16_handler pr_ovl_0077_299c;
pr_dos16_handler pr_ovl_007d_0871;
pr_dos16_handler pr_ovl_0086_136e;
pr_dos16_handler pr_ovl_0086_13d8;
pr_dos16_handler pr_ovl_0086_1439;
pr_dos16_handler pr_ovl_0086_206f;
pr_dos16_handler pr_ovl_0086_228a;
pr_dos16_handler pr_ovl_0086_2bb7;
pr_dos16_handler pr_ovl_0086_2e4d;
pr_dos16_handler pr_ovl_0086_2ee5;
pr_dos16_handler pr_ovl_0086_2fd0;
pr_dos16_handler pr_ovl_03b4_016d;
pr_dos16_handler pr_ovl_03c6_1298;
pr_dos16_handler pr_ovl_001c_0001;
pr_dos16_handler pr_ovl_001c_02e0;
pr_dos16_handler pr_ovl_001c_0817;
pr_dos16_handler pr_ovl_001c_2aa2;
pr_dos16_handler pr_ovl_001e_0401;
pr_dos16_handler pr_ovl_001e_0751;
pr_dos16_handler pr_ovl_001e_083a;
pr_dos16_handler pr_ovl_0025_20cc;
pr_dos16_handler pr_ovl_0031_0203;
pr_dos16_handler pr_ovl_0038_070f;
pr_dos16_handler pr_ovl_0038_0fac;
pr_dos16_handler pr_ovl_0038_1545;
pr_dos16_handler pr_ovl_0038_15eb;
pr_dos16_handler pr_ovl_0038_176f;
pr_dos16_handler pr_ovl_0038_19d9;
pr_dos16_handler pr_ovl_0038_1a19;
pr_dos16_handler pr_ovl_0038_1a4c;
pr_dos16_handler pr_ovl_0038_23a4;
pr_dos16_handler pr_ovl_0038_23c2;
pr_dos16_handler pr_ovl_0038_2610;
pr_dos16_handler pr_ovl_0038_2c1c;
pr_dos16_handler pr_ovl_005e_0000;
pr_dos16_handler pr_ovl_005e_2998;
pr_dos16_handler pr_ovl_006c_34df;
pr_dos16_handler pr_ovl_0086_100f;
pr_dos16_handler pr_ovl_0086_1040;
pr_dos16_handler pr_ovl_0086_106b;
pr_dos16_handler pr_ovl_0086_10a7;
pr_dos16_handler pr_ovl_0086_1190;
pr_dos16_handler pr_ovl_0086_14c7;
pr_dos16_handler pr_ovl_0086_19c3;
pr_dos16_handler pr_ovl_0086_1a8a;
pr_dos16_handler pr_ovl_0086_2217;
pr_dos16_handler pr_ovl_0086_24d6;
pr_dos16_handler pr_ovl_0086_2892;
pr_dos16_handler pr_ovl_0086_2c09;
pr_dos16_handler pr_ovl_0086_2e02;
pr_dos16_handler pr_ovl_0086_3058;
pr_dos16_handler pr_ovl_009e_1656;
pr_dos16_handler pr_ovl_03c6_02d5;
pr_dos16_handler pr_ovl_007d_0b0a;
pr_dos16_handler pr_ovl_007d_0bb2;
pr_dos16_handler pr_ovl_0086_0a91;
pr_dos16_handler pr_ovl_0086_266b;
pr_dos16_handler pr_ovl_0086_331a;
pr_dos16_handler pr_ovl_009e_0c4f;
pr_dos16_handler pr_ovl_009e_0cb7;
pr_dos16_handler pr_ovl_009e_0d63;
pr_dos16_handler pr_ovl_009e_175d;
pr_dos16_handler pr_ovl_009e_1869;
pr_dos16_handler pr_ovl_03bd_10c7;
pr_dos16_handler pr_ovl_03c6_00e3;
pr_dos16_handler pr_ovl_03c6_0af8;
pr_dos16_handler pr_ovl_03ce_0022;

#endif
