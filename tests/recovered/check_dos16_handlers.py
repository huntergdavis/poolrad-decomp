#!/usr/bin/env python3
"""Original-byte full-state parity for routines written on src/recovered/dos16.h.

    check_dos16_handlers.py OVL_0038_0775 | RES_00BA_2B5E | all | --compile-only

A case file names the original by "unit" (an overlay unit of GAME.OVR) or by
"segment" (a resident segment of START.EXE, after its loader has expanded it).

Each case fills 1 MiB of RAM and all registers from its seed, changes the bytes
listed in dos16_cases/<ID>.json, and runs the original instructions in Unicorn
and the C from that same state. Outside calls are stubs, the same on both sides:
they set AX, BX, CX, DX, SI, DI, ES and FLAGS from the seed, may change listed
memory, and return as the callee's own RETF does. Compared are the state at
every outside call (14 registers and all RAM) and the state at the end. In a
case with "stop" the C's callback refuses that call; the C must return
CALL_ABORT with the state at the callee's entry. A row passes only if its cases
that run to the end reach every instruction; cases with "stop" do not count. The only
exception is an instruction that dos16_unreachable.json names and
dos16_unreachable.py proves, in the same run, can never run.

A case file may declare forms that most routines do not have. Each form is on
only when its key is there, and is refused when the bytes do not call for it. The
forms cover what the routines that need them use and nothing more:

    "ret": "ret" | "iret" | "noreturn"   ends in RET, IRET or the Halt; without it, RETF
    "events": ["in", "int", "ljmp", "out"]   which of these it runs:
        IN AL,imm8    OUT imm8,AL    OUT DX,AL
        INT 10h with AH=00h, 0Fh or 13h; INT 21h with AH=25h or 35h
        INT 21h with AH=4Ch, which ends the program and so the run, like the Halt
        JMP FAR CS:[address]
    "jtabs": [[site, table, count, [targets]]]   a resident routine's jump table, for one
        dispatcher only: cmp bl,N / jae / jmp / sub bh,bh / sub bl,N / add bl,bl /
        jmp [bx+table]. count must be the 100h-N entries those bytes allow, and no
        jump of the walked code may pass by the compare.
    "unit_header": {"exe_sha256": h, "offset": n}   an overlay unit whose header is at
        offset n of the expanded START.EXE (at most 512 stubs); find_units does not list it
    "long_run": reason                   a case runs more than 20000 instructions, at most 30000
    a call with "indirect": 1            "off" is an LCALL [address] or [DI+address], "args"
        what its callee removes. dos16_targets.py compares it with the RETF n of the
        targets the program stores, and each case's live target is compared too when it
        is a routine that can be followed; any other live target is synthetic, and the
        result line says so
    a call with "near_true": 1           CALL without PUSH CS to a routine that ends in
        plain RET; "jtabs" on the call if the callee leaves through one

IN, OUT, INT and the far JMP are outside events like a call: all registers and all
RAM are compared there and the stub answers for the hardware or the handler. After
an IN, OUT or INT the stub leaves IP behind the instruction, and the C stops if that
is not the next address it names. A case may set what an INT returns: "int":
{"<event number>": {"ax": .., "flags": ..}}, for AX, BX, CX, ES and FLAGS. Refused:
a reply for an INT that does not return before the case's stop; "al" for an OUT and a
poke at an IN, OUT or INT that the original reaches, the event a case stops at and the
INT that ends the program included; a "load" other than 0 on a near_true call; a
key of a case file that is not known; and a number that is not a JSON integer, or an
"al" or "int" key that is not a plain decimal integer (check_numbers()). Known and not
used: "note", "max_calls" and the "load" of a near call without "near_true". "al" and
pokes for events that never happen are ignored, as for calls.

AF after a shift is undefined. The library sets it to 1. This checker builds the
C with 0, as Unicorn leaves it, so it says nothing about AF after a shift.
"""
import ctypes
import functools
from hashlib import sha256
import json
import os
from pathlib import Path
import random
import re
import struct
import subprocess
import sys
import tempfile

import dos16_targets
import dos16_unreachable

if not __debug__:
    raise SystemExit("check_dos16_handlers.py needs assertions: run Python without -O")     # -O strips every assert, and so every check

CHECKER_ROWS = ("OVL_0016_0042", "OVL_0016_00AC", "OVL_0017_0000", "OVL_0017_0206",
                "OVL_0017_0627", "OVL_0019_00FD", "OVL_001C_0001", "OVL_001C_00F4",
                "OVL_001C_0111", "OVL_001C_0126", "OVL_001C_01A3", "OVL_001C_0234",
                "OVL_001C_0292", "OVL_001C_02E0",
                "OVL_001C_03B4", "OVL_001C_0450", "OVL_001C_0817", "OVL_001C_0856",
                "OVL_001C_0951", "OVL_001C_0994", "OVL_001C_0A09", "OVL_001C_0A9F",
                "OVL_001C_0AED", "OVL_001C_0B52", "OVL_001C_0BD1", "OVL_001C_0C74",
                "OVL_001C_0DEF", "OVL_001C_0E5E", "OVL_001C_0EBC", "OVL_001C_0F08", "OVL_001C_10D1",
                "OVL_001C_125D", "OVL_001C_12C6", "OVL_001C_13D7", "OVL_001C_1435",
                "OVL_001C_1629", "OVL_001C_16C9", "OVL_001C_179B", "OVL_001C_18F8",
                "OVL_001C_19B0",
                "OVL_001C_1DB1", "OVL_001C_1EF8", "OVL_001C_25CB", "OVL_001C_266A",
                "OVL_001C_271F", "OVL_001C_2775",
                "OVL_001C_2AA2", "OVL_001C_2AC1", "OVL_001C_2B14", "OVL_001C_2B33", "OVL_001C_2B7E",
                "OVL_001C_2C03", "OVL_001C_2CCF", "OVL_001C_2DD3", "OVL_001C_2E10",
                "OVL_001C_2E7D", "OVL_001C_2F2D",
                "OVL_001C_3171", "OVL_001C_31B4", "OVL_001C_32F8", "OVL_001E_0013",
                "OVL_001E_00BF", "OVL_001E_0249", "OVL_001E_02ED", "OVL_001E_0401",
                "OVL_001E_0510", "OVL_001E_0751", "OVL_001E_083A", "OVL_001E_0928",
                "OVL_001E_09D7", "OVL_001E_0D09", "OVL_0020_0000", "OVL_0020_0355", "OVL_0020_04C9",
                "OVL_0020_0916", "OVL_0020_0B14", "OVL_0020_0C06", "OVL_0020_0D38",
                "OVL_0020_0ECD", "OVL_0020_11AC", "OVL_0020_12E8", "OVL_0020_1527", "OVL_0023_0030",
                "OVL_0023_0239", "OVL_0023_0361", "OVL_0023_053E", "OVL_0025_0000",
                "OVL_0025_0136", "OVL_0025_01B6",
                "OVL_0025_0341", "OVL_0025_0411", "OVL_0025_0482", "OVL_0025_0511", "OVL_0025_054E",
                "OVL_0025_0756", "OVL_0025_07BC", "OVL_0025_0A74", "OVL_0025_0C77",
                "OVL_0025_0E0C", "OVL_0025_0F53",
                "OVL_0025_1153", "OVL_0025_12FB", "OVL_0025_156D", "OVL_0025_1684", "OVL_0025_1788",
                "OVL_0025_1951", "OVL_0025_1A6F",
                "OVL_0025_1CC3", "OVL_0025_1DF0", "OVL_0025_1EA6", "OVL_0025_1FB1",
                "OVL_0025_20CC", "OVL_002F_0000",
                "OVL_002F_007A", "OVL_002F_0131", "OVL_002F_01F6", "OVL_002F_031A",
                "OVL_002F_0666", "OVL_002F_0880", "OVL_002F_09DF", "OVL_002F_0D45",
                "OVL_002F_0E45", "OVL_002F_0FFF", "OVL_002F_10F6", "OVL_002F_122B", "OVL_0031_000F",
                "OVL_0031_0203", "OVL_0031_0255", "OVL_0031_02EB", "OVL_0031_03E4", "OVL_0031_0545",
                "OVL_0031_0675", "OVL_0031_07F2",
                "OVL_0031_0B3C", "OVL_0031_0F4F", "OVL_0031_0FC1", "OVL_0031_10D7",
                "OVL_0031_128D", "OVL_0031_13CA",
                "OVL_0033_0000", "OVL_0033_012B", "OVL_0033_01AD", "OVL_0033_0221", "OVL_0033_02BA",
                "OVL_0033_0377", "OVL_0033_040F", "OVL_0033_0615", "OVL_0033_0810",
                "OVL_0033_08A4", "OVL_0033_0B97", "OVL_0033_0BDE", "OVL_0033_0D13",
                "OVL_0033_0E9E", "OVL_0033_11B4", "OVL_0033_1244",
                "OVL_0033_12E1", "OVL_0033_1403", "OVL_0033_1434", "OVL_0033_1577", "OVL_0033_19F5",
                "OVL_0033_1E31", "OVL_0036_002D",
                "OVL_0038_0000", "OVL_0038_001F", "OVL_0038_0058", "OVL_0038_017F",
                "OVL_0038_0233", "OVL_0038_0400", "OVL_0038_04BA", "OVL_0038_05EB",
                "OVL_0038_0647", "OVL_0038_0679",
                "OVL_0038_070F",
                "OVL_0038_0775", "OVL_0038_07E0", "OVL_0038_0918", "OVL_0038_0947",
                "OVL_0038_09C0", "OVL_0038_0A65", "OVL_0038_0B1B",
                "OVL_0038_0BCF", "OVL_0038_0C4B", "OVL_0038_0CC3", "OVL_0038_0FAC", "OVL_0038_101D",
                "OVL_0038_1086", "OVL_0038_10DE",
                "OVL_0038_1168", "OVL_0038_11F9", "OVL_0038_1276", "OVL_0038_12B2", "OVL_0038_12FB",
                "OVL_0038_133F", "OVL_0038_1355", "OVL_0038_135C", "OVL_0038_1363", "OVL_0038_1399",
                "OVL_0038_1472", "OVL_0038_1490",
                "OVL_0038_14EB", "OVL_0038_1545",
                "OVL_0038_15EB", "OVL_0038_165D", "OVL_0038_1671", "OVL_0038_1685",
                "OVL_0038_1699", "OVL_0038_16BB", "OVL_0038_16E6", "OVL_0038_170B",
                "OVL_0038_1730", "OVL_0038_176F",
                "OVL_0038_18B5", "OVL_0038_1935", "OVL_0038_19D9", "OVL_0038_1A19", "OVL_0038_1A4C",
                "OVL_0038_1AAA", "OVL_0038_1BA8", "OVL_0038_1CAD", "OVL_0038_1E77",
                "OVL_0038_2002", "OVL_0038_2122",
                "OVL_0038_23A4", "OVL_0038_23C2", "OVL_0038_23EC", "OVL_0038_2556",
                "OVL_0038_25BC", "OVL_0038_2610", "OVL_0038_264B", "OVL_0038_2730",
                "OVL_0038_27D9", "OVL_0038_2814", "OVL_0038_2866", "OVL_0038_28BF", "OVL_0038_2901",
                "OVL_0038_2915", "OVL_0038_2976", "OVL_0038_2984", "OVL_0038_2992",
                "OVL_0038_29B6", "OVL_0038_29CB", "OVL_0038_29D9", "OVL_0038_29F0",
                "OVL_0038_2A11", "OVL_0038_2A87", "OVL_0038_2AE6",
                "OVL_0038_2B20", "OVL_0038_2B7D", "OVL_0038_2BC8", "OVL_0038_2C1C",
                "OVL_0038_2D38", "OVL_0038_2D88", "OVL_0038_2DE4", "OVL_0038_2E08",
                "OVL_0038_2EDA", "OVL_0038_2F57",
                "OVL_0038_30A5", "OVL_0038_3134", "OVL_0038_317A", "OVL_0038_319B",
                "OVL_0038_31A2", "OVL_005E_0000",
                "OVL_005E_0123", "OVL_005E_0191", "OVL_005E_02F9", "OVL_005E_0627",
                "OVL_005E_0712", "OVL_005E_08B2", "OVL_005E_0C6A", "OVL_005E_0D23",
                "OVL_005E_0E52", "OVL_005E_0E82", "OVL_005E_1085", "OVL_005E_116A",
                "OVL_005E_1351", "OVL_005E_1406",
                "OVL_005E_17F6", "OVL_005E_1884", "OVL_005E_1B1E", "OVL_005E_1BF8",
                "OVL_005E_1E16", "OVL_005E_20C3",
                "OVL_005E_2414", "OVL_005E_2574", "OVL_005E_263D", "OVL_005E_26B0", "OVL_005E_2879",
                "OVL_005E_2908", "OVL_005E_2998",
                "OVL_005E_2AA0", "OVL_005E_2C3D", "OVL_005E_2DFA", "OVL_005E_32E6", "OVL_005E_3389",
                "OVL_005E_3558", "OVL_005E_37E4", "OVL_005E_39D2", "OVL_005E_3A86",
                "OVL_005E_3B93", "OVL_0068_0294", "OVL_0068_04DF", "OVL_0068_073B", "OVL_0068_0818",
                "OVL_0068_0989", "OVL_0068_0D6D", "OVL_006A_0000", "OVL_006A_0159",
                "OVL_006A_019C", "OVL_006A_0214",
                "OVL_006A_025C", "OVL_006A_036C", "OVL_006A_04A1",
                "OVL_006A_05A4", "OVL_006A_077A", "OVL_006A_0824", "OVL_006A_090A", "OVL_006A_0B5B",
                "OVL_006A_0E37", "OVL_006A_0FBC", "OVL_006A_13F1", "OVL_006A_14A9",
                "OVL_006A_1601", "OVL_006A_1780", "OVL_006A_18E5",
                "OVL_006A_1A97", "OVL_006A_1C59", "OVL_006A_1E6F", "OVL_006C_0000", "OVL_006C_0161",
                "OVL_006C_056C", "OVL_006C_1F37", "OVL_006C_2033", "OVL_006C_209F", "OVL_006C_29AE",
                "OVL_006C_306D", "OVL_006C_3291", "OVL_006C_33E7", "OVL_006C_34DF", "OVL_006C_35BE",
                "OVL_006C_382D", "OVL_006C_3F31", "OVL_006C_3FB3", "OVL_006C_408C", "OVL_006C_4235",
                "OVL_006C_42ED", "OVL_006F_0010", "OVL_006F_01B8",
                "OVL_006F_02AE", "OVL_006F_032F", "OVL_006F_0482", "OVL_006F_069E", "OVL_006F_0AEC",
                "OVL_006F_0EC4", "OVL_006F_1262", "OVL_006F_1446", "OVL_006F_1602",
                "OVL_006F_1D58", "OVL_006F_22D5",
                "OVL_0075_0006", "OVL_0075_02A4", "OVL_0075_06B3", "OVL_0077_004A",
                "OVL_0077_050D", "OVL_0077_0608", "OVL_0077_0901", "OVL_0077_0AB3",
                "OVL_0077_0D70", "OVL_0077_0EF8",
                "OVL_0077_14D0", "OVL_0077_1734", "OVL_0077_17ED", "OVL_0077_189D",
                "OVL_0077_1A8A", "OVL_0077_1CEE",
                "OVL_0077_1F52", "OVL_0077_2156", "OVL_0077_24A7", "OVL_0077_275B", "OVL_0077_27DF",
                "OVL_0077_28BE", "OVL_0077_299C",
                "OVL_007D_0000", "OVL_007D_02F2", "OVL_007D_03A3", "OVL_007D_03D5", "OVL_007D_047A",
                "OVL_007D_0565", "OVL_007D_05F0", "OVL_007D_0721", "OVL_007D_0871",
                "OVL_007D_0925", "OVL_007D_09E7", "OVL_007D_0B0A", "OVL_007D_0BB2",
                "OVL_007D_0C9A", "OVL_007F_0000", "OVL_007F_0020", "OVL_007F_003A",
                "OVL_007F_0054", "OVL_007F_00A8", "OVL_007F_0203", "OVL_007F_0294", "OVL_007F_044C",
                "OVL_007F_0508", "OVL_007F_05E0", "OVL_007F_063A", "OVL_007F_0A01",
                "OVL_007F_0A88", "OVL_007F_0B93", "OVL_007F_0CEB", "OVL_007F_0F7E",
                "OVL_007F_0FD2", "OVL_007F_1010", "OVL_007F_19B2", "OVL_0086_008A",
                "OVL_0086_028D", "OVL_0086_044E", "OVL_0086_051C", "OVL_0086_059C",
                "OVL_0086_0729", "OVL_0086_07D6",
                "OVL_0086_08C3", "OVL_0086_0A91", "OVL_0086_0C20", "OVL_0086_0F4F",
                "OVL_0086_100F", "OVL_0086_1040", "OVL_0086_106B", "OVL_0086_10A7",
                "OVL_0086_10E9", "OVL_0086_1123", "OVL_0086_1162", "OVL_0086_1190",
                "OVL_0086_11DD", "OVL_0086_12A5", "OVL_0086_136E",
                "OVL_0086_13D8", "OVL_0086_1439", "OVL_0086_1499", "OVL_0086_14C7", "OVL_0086_151B",
                "OVL_0086_1658", "OVL_0086_17E9", "OVL_0086_1822", "OVL_0086_185B",
                "OVL_0086_190F", "OVL_0086_19C3",
                "OVL_0086_1A16", "OVL_0086_1A4F", "OVL_0086_1A8A", "OVL_0086_1ACC",
                "OVL_0086_1B11", "OVL_0086_1F41", "OVL_0086_206F",
                "OVL_0086_2217", "OVL_0086_225D", "OVL_0086_228A", "OVL_0086_232F",
                "OVL_0086_234C", "OVL_0086_2385",
                "OVL_0086_24D6", "OVL_0086_2540", "OVL_0086_2604", "OVL_0086_263D",
                "OVL_0086_266B", "OVL_0086_2764",
                "OVL_0086_2892", "OVL_0086_28BC", "OVL_0086_295B", "OVL_0086_2BB7",
                "OVL_0086_2C09", "OVL_0086_2C43", "OVL_0086_2E02", "OVL_0086_2E4D",
                "OVL_0086_2EE5", "OVL_0086_2F4D", "OVL_0086_2F99", "OVL_0086_2FD0",
                "OVL_0086_302A", "OVL_0086_3058",
                "OVL_0086_3092", "OVL_0086_30A2", "OVL_0086_30D9", "OVL_0086_323D",
                "OVL_0086_328A", "OVL_0086_331A",
                "OVL_0086_3413", "OVL_009B_0000", "OVL_009B_0255", "OVL_009B_0329",
                "OVL_009E_0000", "OVL_009E_0026", "OVL_009E_0160", "OVL_009E_02FA",
                "OVL_009E_0AE7", "OVL_009E_0C4F", "OVL_009E_0CB7", "OVL_009E_0D63",
                "OVL_009E_0E2E", "OVL_009E_0E52", "OVL_009E_0F06", "OVL_009E_0FD2",
                "OVL_009E_100A", "OVL_009E_1041",
                "OVL_009E_1081", "OVL_009E_10E4", "OVL_009E_110D", "OVL_009E_115C",
                "OVL_009E_1344", "OVL_009E_1656", "OVL_009E_175D",
                "OVL_009E_1869", "OVL_03B0_0000", "OVL_03B0_0067", "OVL_03B0_00CB",
                "OVL_03B0_01DA", "OVL_03B0_03BD", "OVL_03B0_06FB",
                "OVL_03B0_0711", "OVL_03B0_07A4", "OVL_03B0_08D7", "OVL_03B0_0923",
                "OVL_03B0_0969", "OVL_03B0_0A08", "OVL_03B0_0B03", "OVL_03B0_0C33",
                "OVL_03B0_0CC5", "OVL_03B0_0D9A", "OVL_03B0_10D1",
                "OVL_03B0_1140", "OVL_03B0_11F3", "OVL_03B4_0000", "OVL_03B4_00C7",
                "OVL_03B4_00FB", "OVL_03B4_012F", "OVL_03B4_016D", "OVL_03B6_0000",
                "OVL_03B6_0207",
                "OVL_03B9_0000", "OVL_03B9_0050", "OVL_03B9_0070", "OVL_03B9_00A2",
                "OVL_03B9_048F", "OVL_03B9_04F9", "OVL_03B9_05D9", "OVL_03B9_0697",
                "OVL_03B9_0708", "OVL_03BD_0000", "OVL_03BD_0174", "OVL_03BD_0211",
                "OVL_03BD_031F", "OVL_03BD_05F3",
                "OVL_03BD_05FD", "OVL_03BD_0E08", "OVL_03BD_10C7", "OVL_03C2_0000",
                "OVL_03C2_002E", "OVL_03C2_01A0",
                "OVL_03C2_02CC", "OVL_03C2_0422", "OVL_03C2_057B", "OVL_03C2_0909",
                "OVL_03C6_0000", "OVL_03C6_0068",
                "OVL_03C6_00E3", "OVL_03C6_0105",
                "OVL_03C6_0127", "OVL_03C6_02D5", "OVL_03C6_03A0", "OVL_03C6_04BE",
                "OVL_03C6_052B", "OVL_03C6_06E9", "OVL_03C6_071A", "OVL_03C6_07D4",
                "OVL_03C6_0996", "OVL_03C6_0AF8", "OVL_03C6_0CB9", "OVL_03C6_0E11",
                "OVL_03C6_10A7", "OVL_03C6_1298",
                "OVL_03CE_0022", "OVL_03CE_00F1", "OVL_03CE_014E", "OVL_03CE_01C8",
                "OVL_03CE_04FC", "OVL_03D2_0004", "OVL_040C_003B", "OVL_040C_015D", "RES_0000_00F6",
                "RES_00BA_0000", "RES_00BA_01FB", "RES_00BA_0282", "RES_00BA_03A0",
                "RES_00BA_0442", "RES_00BA_0767", "RES_00BA_08EF",
                "RES_00BA_0973", "RES_00BA_09E3",
                "RES_00BA_0B73", "RES_00BA_0BB8", "RES_00BA_1037", "RES_00BA_1073", "RES_00BA_10AD",
                "RES_00BA_10E6", "RES_00BA_1168", "RES_00BA_11EA", "RES_00BA_1282",
                "RES_00BA_1325", "RES_00BA_13AB",
                "RES_00BA_148B", "RES_00BA_1693", "RES_00BA_16EC", "RES_00BA_17E3",
                "RES_00BA_1816", "RES_00BA_1892",
                "RES_00BA_19DE", "RES_00BA_1A29", "RES_00BA_1FEB", "RES_00BA_2228", "RES_00BA_234A",
                "RES_00BA_2433", "RES_00BA_255B", "RES_00BA_2686", "RES_00BA_26C2",
                "RES_00BA_272A", "RES_00BA_27D9", "RES_00BA_290B",
                "RES_00BA_2B5E", "RES_00BA_2B88", "RES_00BA_2C48", "RES_00BA_2F57", "RES_03F1_0000",
                "RES_03F1_0137", "RES_03F1_02E8", "RES_042B_00A4", "RES_0464_0000", "RES_0464_007B",
                "RES_0464_00CF", "RES_0464_00FF", "RES_0464_0111", "RES_0464_02A5",
                "RES_0464_08D4", "RES_0464_0D71",
                "RES_0464_1484", "RES_0464_1509",
                "RES_0464_1596", "RES_0464_15C7", "RES_0464_1951", "RES_0464_1B52",
                "RES_0464_1E5C", "RES_0464_248E", "RES_0464_2595",
                "RES_0464_2632", "RES_0464_2A0D",
                "RES_0709_0000", "RES_0709_0071", "RES_0709_00A0", "RES_0709_00B7", "RES_0709_017C",
                "RES_0709_01DF", "RES_0709_05EB", "RES_0709_0626", "RES_0709_06A7",
                "RES_0709_0714", "RES_0709_0768", "RES_0709_09E3",
                "RES_0709_0B66",
                "RES_0709_0BF5", "RES_0709_0C3F", "RES_0709_0CAB", "RES_0709_0D68",
                "RES_0709_0DBE", "RES_0709_0DD3",
                "RES_0802_0000", "RES_0802_0020", "RES_0802_0040", "RES_0802_0105", "RES_0802_0175",
                "RES_0802_0193", "RES_0802_0212", "RES_0802_025D", "RES_0802_02EB",
                "RES_0802_0356", "RES_0802_0425",
                "RES_0802_050F", "RES_0802_05CD", "RES_0802_06E7", "RES_0802_0716", "RES_0802_094A",
                "RES_0802_095D", "RES_0899_0000",
                "RES_0899_0059", "RES_0899_0104", "RES_0899_0122",
                "RES_08AE_0000", "RES_08AE_006C", "RES_08AE_00DC", "RES_08AE_017B",
                "RES_08AE_01A5", "RES_08AE_137C", "RES_08AE_13B1", "RES_08AE_13EA",
                "RES_08AE_1477", "RES_08AE_14EC", "RES_08AE_157A", "RES_08AE_160B",
                "RES_08AE_1742", "RES_08AE_17AE", "RES_08AE_181A")

ROOT = Path(__file__).resolve().parents[2]
DOS = Path(os.environ.get("POOLRAD_DOS_DIR", ROOT / "resources/DOS/POOLRAD"))
OVR_SHA = "872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614"
EXE_SHA = "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
RAM_SIZE = 1 << 20
CODE_SEG = 0xF000            # where the original body is placed
REGS = ("ax", "bx", "cx", "dx", "si", "di", "bp", "sp", "cs", "ip", "ds", "es", "ss", "flags")
SCRATCH = ("ax", "bx", "cx", "dx", "si", "di", "es")   # changed by every stub
LAYOUTS = ((0x3000, 0xE000, 0x8000), (0x3000, 0x3000, 0x7000),       # DS, SS, SP
           (0xD123, 0xE000, 0x0006), (0xD123, 0xE000, 0x2106))
FLAG_BITS = 0x0ED5           # CF PF AF ZF SF IF DF OF; TF would single-step
OK, CALL_ABORT = 0, 2
INSTRUCTION_LIMIT = 20000    # instructions one case may run
LONG_RUN_LIMIT = 30000       # with "long_run"; see long_run_limit()
HALT = dos16_targets.HALT    # the Turbo Pascal Halt, which never comes back (check_callee_bp.HALT)
# The forms cover what the routines that need them use and nothing more; the rest is refused, not modelled.
INT_REGS = ("ax", "bx", "cx", "es", "flags")          # what a case may make an INT return
INT_FUNCTIONS = {0x10: (0x00, 0x0F, 0x13), 0x21: (0x25, 0x35, 0x4C)}    # {INT: its AH values}
ENDS_PROGRAM = (0x21, 0x4C)
ROW_KEYS = {"id", "source", "symbol", "unit", "segment", "start", "end", "sha256", "calls", "fixups", "cases",
            "ret", "events", "jtabs", "unit_header", "long_run"}
CALL_KEYS = {"seg", "off", "far", "load", "args", "indirect", "near_true", "jtabs"}
CASE_KEYS = {"seed", "layout", "pokes", "al", "stop", "int", "note", "max_calls"}
# the callback's "segment" for the events that are not calls, as in dos16_handlers.h
EVENT = {"out": 0xFFF0, "in": 0xFFF1, "int": 0xFFF2, "ljmp": 0xFFF3}
RETURNS = ("ret", "retf", "iret")


class Cpu(ctypes.Structure):
    _fields_ = [(name, ctypes.c_uint16) for name in REGS]


RAM_PTR = ctypes.POINTER(ctypes.c_uint8)
CALLBACK = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_uint16, ctypes.c_uint16,
                            RAM_PTR, ctypes.POINTER(Cpu))


def linear(seg, off):
    return seg * 16 + (off & 0xFFFF)


def word(ram, seg, off):
    return ram[linear(seg, off)] | ram[linear(seg, off + 1)] << 8


@functools.lru_cache(2)
def random_ram(seed):
    return random.Random(seed).randbytes(RAM_SIZE)


def poke(ram, case, call):
    for when, address, value in case["pokes"]:
        if when == call:
            data = bytes.fromhex(value)
            ram[address:address + len(data)] = data


def load(row):
    data = json.loads((Path(__file__).parent / "dos16_cases" / (row + ".json")).read_text())
    assert data["id"] == row and data["cases"]
    check_numbers(data)
    return data


def check_numbers(row):
    """Every number of a case file is a JSON integer: not a decimal, a boolean or text. 1.0 and True are equal
    to 1 and would pass a comparison, but read otherwise where a number is looked up as text.

    Hexadecimal text by design: "sha256", unit_header's "exe_sha256" and the bytes of a poke (its third
    element). The one field that may be null: a case's "stop". The keys of a case's "al" and "int" count
    events and are plain decimal integers. Texts that are not numbers ("id", "source", "symbol", "ret",
    "events", "long_run", "note") are checked where they are used.
    """
    def number(value, *where):
        assert type(value) is int, (row["id"], "a number of a case file must be an integer", where, value)

    def hexadecimal(value, pattern, *where):
        assert isinstance(value, str) and re.fullmatch(pattern, value), (
            row["id"], "not the hexadecimal text of this field", where, value)

    def numbers(holder, keys, *where):
        for key in keys:
            if key in holder:
                number(holder[key], *where, key)

    def tables(holder, *where):
        for site, table, count, targets in holder.get("jtabs", ()):
            for value in (site, table, count, *targets):
                number(value, *where, "jtabs")

    digest = "[0-9a-f]{64}"
    numbers(row, ("unit", "segment", "start", "end"))
    hexadecimal(row["sha256"], digest, "sha256")
    for site, value in row["fixups"]:
        number(site, "fixups")
        number(value, "fixups")
    tables(row)
    if "unit_header" in row:
        numbers(row["unit_header"], ("offset",), "unit_header")
        hexadecimal(row["unit_header"]["exe_sha256"], digest, "unit_header", "exe_sha256")
    for c in row["calls"]:
        numbers(c, ("seg", "off", "far", "load", "args", "indirect", "near_true"), "call")
        tables(c, "call")
    for case in row["cases"]:
        numbers(case, ("seed", "layout", "max_calls"), "case")
        if case.get("stop") is not None:
            number(case["stop"], "case", "stop")
        for when, address, data in case.get("pokes", ()):
            number(when, "poke", "event")
            number(address, "poke", "address")
            hexadecimal(data, "(?:[0-9a-fA-F]{2})*", "poke", "bytes")
        for name in ("al", "int"):
            for key in case.get(name, {}):
                assert re.fullmatch("0|[1-9][0-9]*", key), (
                    row["id"], "an event number must be a plain decimal integer", name, key)
        for value in case.get("al", {}).values():
            number(value, "case", "al")
        for values in case.get("int", {}).values():
            for value in values.values():
                number(value, "case", "int")


def resident_unit(image, ovr, unit):
    """A unit whose 32-byte header is in the expanded START.EXE; its stub paragraph is the unit number."""
    d = unit * 16
    assert image[d:d + 4] == b"\xcd\x3f\x00\x00", ("no unit header in START.EXE", hex(unit))
    offset, size, fixup_size, count = struct.unpack_from("<IHHH", image, d + 4)
    assert offset and size and offset + size + fixup_size <= len(ovr) and count <= 512, ("bad unit header", hex(unit))
    stubs = [d + 32 + 5 * k for k in range(count)]
    assert all(image[s:s + 2] == b"\xcd\x3f" for s in stubs), ("bad unit stubs", hex(unit))
    table = ovr[offset + size:offset + size + fixup_size]
    return dict(ovr_offset=offset, code_size=size, entries=[struct.unpack_from("<H", image, s + 2)[0] for s in stubs],
                fixups=[f for f, in struct.iter_unpack("<H", table)])


def program(row):
    """The unit or segment that holds the row, its loader's call segment sites, and a unit's stub words."""
    sys.path.insert(0, str(ROOT / "tools/overlay"))
    ovr, exe = (DOS / "GAME.OVR").read_bytes(), (DOS / "START.EXE").read_bytes()
    assert sha256(ovr).hexdigest() == OVR_SHA and sha256(exe).hexdigest() == EXE_SHA
    if "segment" in row:                 # a resident routine: START.EXE as its own loader expands it
        assert "unit_header" not in row, (row["id"], "unit_header is not called for")
        from resident_loader_map import relocations, unpack
        expanded, base = bytes(unpack(exe)[0]), row["segment"] * 16
        assert row["id"] == "RES_%04X_%04X" % (row["segment"], row["start"]) and "unit" not in row
        return expanded[base:base + 0x10000], [s - base for s in relocations(exe, expanded)[0]], None
    from overlay_inventory import find_units, parse_mz
    units = find_units(exe[parse_mz(exe)["header_bytes"]:], ovr)
    unit = next((u for u in units if u["stub_para"] == row["unit"]), None)
    if "unit_header" in row:
        assert unit is None, (row["id"], "unit_header is not called for")
        assert row["unit_header"] == {"exe_sha256": EXE_SHA, "offset": row["unit"] * 16}, (
            row["id"], "unit_header names another START.EXE or offset", row["unit_header"])
        from resident_loader_map import unpack
        unit = resident_unit(bytes(unpack(exe)[0]), ovr, row["unit"])
    assert unit is not None, (row["id"], "find_units does not list the unit")
    return ovr[unit["ovr_offset"]:unit["ovr_offset"] + unit["code_size"]], unit["fixups"], unit["entries"]


def never_run(row, entries):
    """The addresses the row's cases need not reach, each proved on the original bytes."""
    if not entries:
        return frozenset()
    if "segment" in row:
        from dos16_resident_unreachable import prove
        addresses, lines = prove(row, entries, DOS, ROOT)
    elif row["id"] == "OVL_001C_1EF8":
        from dos16_1ef8_unreachable import prove
        addresses, lines = prove(row, entries, DOS, ROOT)
    else:
        code, _, stub_entries = program(row)
        assert stub_entries is not None, (row["id"], "no overlay stub entries")
        addresses, lines = dos16_unreachable.prove(entries, row["start"], row["end"], row["sha256"], code, stub_entries)
    print("\n".join(lines))
    return addresses


def decoder():
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16
    cs = Cs(CS_ARCH_X86, CS_MODE_16)
    cs.detail = True
    return cs


def pointer(insn):
    """Whether a call or jump takes its target from a register or memory."""
    return "[" in insn.op_str or not insn.op_str[:1].isdigit()


def far_target(insn):
    return tuple(int(x, 16) for x in insn.op_str.split(", "))


def halts(row):
    """The call targets after which nothing runs, as written and as loaded."""
    if row.get("ret") != "noreturn":
        return frozenset()
    return frozenset((seg, c["off"]) for c in row["calls"] if c["far"] and (c["seg"], c["off"]) == HALT
                     for seg in (c["seg"], c["load"]))


def demanded(row, body):
    """The instructions the row is made of: the whole body, whatever the case file declares."""
    ins = list(decoder().disasm(body, row["start"]))
    assert sum(i.size for i in ins) == len(body), (row["id"], "the body does not decode")
    if "ret" not in row:
        assert ins[-1].mnemonic == "retf", (row["id"], "the body does not end in RETF")
        return ins
    kind = row["ret"]
    assert kind in ("ret", "iret", "noreturn"), (row["id"], "unknown ret", kind)
    returns = [i for i in ins if i.mnemonic in RETURNS]
    for i in returns:
        assert i.mnemonic == kind, (row["id"], "a return the case file does not declare", hex(i.address), i.mnemonic)
    if kind == "noreturn":
        assert any(i.mnemonic == "lcall" and not pointer(i) and far_target(i) in halts(row) for i in ins), (
            row["id"], "ret is not called for: no call of the Halt")
    else:
        assert returns, (row["id"], "ret is not called for", kind)
    return ins


def check_jumps(row, ins):
    """A jump through a register or memory needs a declared table. In a row with "ret" or "jtabs"
    every jump also goes to an instruction of the body."""
    strict = "ret" in row or "jtabs" in row
    starts = {i.address for i in ins}
    tables = {site: targets for site, _, _, targets in row.get("jtabs", ())}
    for i in ins:
        if i.mnemonic == "jmp" and pointer(i):
            assert i.address in tables, (row["id"], "a jump through a pointer without a table", hex(i.address))
            targets = tables[i.address]
        elif strict and i.mnemonic != "ljmp" and i.mnemonic.startswith(("j", "loop")):
            targets = [int(i.op_str, 0) & 0xFFFF]
        else:
            continue
        assert not strict or set(targets) <= starts, (row["id"], "a jump leaves the body or enters an instruction", hex(i.address))


def check_events(row, ins):
    """"events" names exactly the port, interrupt and far jump instructions; IN and OUT move AL only."""
    found = set()
    for i in ins:
        word = i.mnemonic.split()[-1]
        assert word not in ("int3", "into") and not word.startswith(("ins", "outs")), (
            row["id"], "not supported", hex(i.address), i.mnemonic)
        if word in EVENT:
            assert word == i.mnemonic, (row["id"], "not supported", hex(i.address), i.mnemonic)
            if word == "ljmp":
                assert re.fullmatch(r"cs:\[(0x[0-9a-f]+|\d+)\]", i.op_str), (
                    row["id"], "far jump not through CS:[address]", hex(i.address), i.op_str)
            if word in ("in", "out"):
                assert "al" in i.op_str.split(", "), (row["id"], "only 8-bit IN and OUT", hex(i.address))
            assert word != "in" or "dx" not in i.op_str, (row["id"], "only IN AL, imm8", hex(i.address))
            if word == "int":
                assert int(i.op_str, 0) in INT_FUNCTIONS, (
                    row["id"], "not a supported DOS or BIOS call", "INT %s" % i.op_str)
            found.add(word)
    assert row.get("events", []) == sorted(found) and ("events" not in row or found), (
        row["id"], "events must list exactly these", sorted(found))


def table_bound(code, site):
    """How many entries the JMP [BX+table] at site can reach, read from the compare and branch in front of it.

    The one dispatcher that is accepted, byte for byte, with the same bound N in both places:

        cmp bl,N / jae +3 / jmp elsewhere / sub bh,bh / sub bl,N / add bl,bl / jmp [bx+table]

    Behind the taken jae BL is N..0FFh, so BX is 0, 2, ... 2*(0FFh-N): 100h-N entries (N >= 80h, so the
    doubling stays in BL). None for anything else; past_the_compare() keeps other ways in out.
    """
    head = code[site - 15:site] if site >= 15 else b""
    if (len(head) != 15 or code[site:site + 2] != b"\xff\xa7" or head[2] != head[12] or head[2] < 0x80
            or (head[:2], head[3:6], head[8:12], head[13:]) != (
                b"\x80\xfb", b"\x73\x03\xe9", b"\x2a\xff\x80\xeb", b"\x02\xdb")):
        return None
    return 0x100 - head[2]


def past_the_compare(row, start, insns, tables):
    """No jump, call, table entry or entry point of the walked code lands between a table's compare and its
    jump; the one way in is the compare's own jae. insns is what was walked, tables {site: targets}."""
    ways = [(None, start)] + [(None, t) for targets in tables.values() for t in targets]
    for i in insns:
        if i.mnemonic == "lcall" and not pointer(i):
            seg, off = far_target(i)
            ways += [(i.address, off)] if seg == row.get("segment") else []
        elif i.mnemonic != "ljmp" and i.mnemonic.startswith(("j", "loop", "call")) and not pointer(i):
            ways.append((i.address, int(i.op_str, 0) & 0xFFFF))
    for site in tables:
        for at, to in ways:
            assert not site - 15 < to <= site or (at, to) == (site - 12, site - 7), (
                row["id"], "a way into the table's dispatcher passes by the compare", hex(to))


def check_table(row_id, code, insn, site, table, count, targets):
    """insn is the JMP [reg+table] at site, the table's words in the bytes are the targets, and there are as
    many as the bytes in front of the jump allow: never only as many as the case file says."""
    from capstone import x86
    assert insn is not None and insn.mnemonic == "jmp" and pointer(insn) and insn.operands[0].type == x86.X86_OP_MEM, (
        row_id, "no jump through memory", hex(site))
    m = insn.operands[0].mem
    assert (m.base in (x86.X86_REG_BX, x86.X86_REG_SI, x86.X86_REG_DI) and not m.index and not m.segment
            and m.disp == table), (row_id, "the jump does not index this table", hex(site))
    assert count == len(targets) > 0 and targets == [word(code, 0, table + 2 * k) for k in range(count)], (
        row_id, "the table in the bytes differs", hex(site))
    bound = table_bound(code, site)
    assert bound is not None, (row_id, "the bytes in front of the jump do not bound this table", hex(site))
    assert count == bound, (row_id, "the bytes allow %d entries, not %d" % (bound, count), hex(site))


def check_tables(row, code, ins):
    """Each jump table is a JMP [reg+table] of a resident routine, and its targets are the words there."""
    at = {i.address: i for i in ins}
    assert "jtabs" not in row or row["jtabs"] and "segment" in row, (row["id"], "jtabs is not called for")
    for site, table, count, targets in row.get("jtabs", ()):
        check_table(row["id"], code, at.get(site), site, table, count, targets)
    past_the_compare(row, row.get("start"), ins, {site: targets for site, _, _, targets in row.get("jtabs", ())})


def check_near_returns(row, code, ins):
    """A "near_true" call is a CALL without PUSH CS to a routine whose returns are RET "args".

    A callee that leaves through a jump table has that table in the call's "jtabs",
    written and checked like a row's own.
    """
    ends = {i.address + i.size: i for i in ins}
    for c in row["calls"]:
        if "near_true" not in c:
            assert "jtabs" not in c, (row["id"], "jtabs on a call is for a near_true callee", c["off"])
            continue
        assert c["near_true"] == 1 and not c["far"], (row["id"], "near_true is for a near call", c["off"])
        assert c["args"] == 0, (row["id"], "near_true is only for a callee that ends in plain RET", c["off"])
        assert c["load"] == 0, (row["id"], "a near_true call has load 0", c["off"])
        for i in ins:
            if i.mnemonic == "call" and int(i.op_str, 16) == c["off"]:
                before = ends.get(i.address)
                assert before is None or (before.mnemonic, before.op_str) != ("push", "cs"), (
                    row["id"], "near_true after PUSH CS", hex(i.address))
        tables, seen = {}, set()
        assert "jtabs" not in c or c["jtabs"] and "segment" in row, (row["id"], "jtabs is not called for")
        for site, table, count, targets in c.get("jtabs", ()):
            insn = next(decoder().disasm(code[site:site + 16], site, 1), None)
            check_table(row["id"], code, insn, site, table, count, targets)
            tables[site] = targets
        found, complete = dos16_targets.returns_of(code, c["off"], tables, seen)
        assert set(tables) <= seen, (row["id"], "the callee does not reach its table", hex(c["off"]))
        cs = decoder()
        walked = [next(cs.disasm(code[a:a + 16], a, 1), None) for a in seen]
        past_the_compare(row, c["off"], [i for i in walked if i is not None], tables)
        assert complete and found == {("ret", c["args"])}, (
            row["id"], "the callee does not end in RET %d" % c["args"], hex(c["off"]), sorted(found))


@functools.lru_cache(1)
def whole_program():
    return dos16_targets.load_program(DOS, OVR_SHA, EXE_SHA)


def indirect_args(row, ins):
    """Compare "args" of each call through a pointer with the RETF n of the targets the program stores."""
    args = {c["off"]: c["args"] for c in row["calls"] if "indirect" in c}
    if args:
        sites = [(i, args[i.address]) for i in ins if i.address in args]
        print("\n".join(dos16_targets.check(row["id"], sites, whole_program())))


def live_target(row_id, site, seg, off, args, synthetic):
    """Where a call through a pointer goes in this case. A routine that dos16_targets can follow must remove
    the case file's "args"; anything else is a synthetic target, named in the result line."""
    found, _ = dos16_targets.follow(whole_program(), seg, off)
    if found is None:
        synthetic.add((seg, off, args))
        return
    assert found == {("retf", args)}, (row_id, "the live target of the call does not end in RETF %d" % args,
                                       hex(site), "%04X:%04X" % (seg, off), sorted(found))


def synthetic_note(synthetic):
    """The part of the result line that names the targets whose argument bytes nothing checked."""
    if not synthetic:
        return ""
    names = sorted({"%04X:%04X" % (seg, off) for seg, off, _ in synthetic})
    shown = ", ".join(names[:4]) + (" and %d more" % (len(names) - 4) if len(names) > 4 else "")
    return ", synthetic indirect target%s %s (args %s from the case file)" % (
        "s" if len(names) > 1 else "", shown, "/".join(map(str, sorted({a for _, _, a in synthetic}))))


def check_keys(row):
    """A key this checker does not read would be ignored, so it is refused."""
    for what, keys, known in [("row", row, ROW_KEYS)] + [("call", c, CALL_KEYS) for c in row["calls"]] + [
            ("case", c, CASE_KEYS) for c in row["cases"]]:
        assert set(keys) <= known, (row["id"], "unknown key in the case file", what, sorted(set(keys) - known))


def original(row):
    """The body from GAME.OVR or START.EXE with its call segments loaded, and the stub addresses."""
    check_keys(row)
    check_numbers(row)          # also for a row that did not come through load()
    start, end = row["start"], row["end"]
    code, sites, _ = program(row)
    body = code[start:end]
    assert sha256(body).hexdigest() == row["sha256"]
    long_run_limit(row)
    ins = demanded(row, body)
    check_jumps(row, ins)
    check_events(row, ins)
    check_tables(row, code, ins)
    check_near_returns(row, code, ins)
    far, near, pointers = set(), set(), set()
    for i in ins:                        # the case file must list exactly the calls in the bytes
        if i.mnemonic == "lcall":
            if pointer(i):
                assert re.fullmatch(r"\[(di \+ )?(0x[0-9a-f]+|\d+)\]", i.op_str), (
                    row["id"], "indirect call of this form is not supported", hex(i.address), i.op_str)
                pointers.add(i.address)
            else:
                far.add(far_target(i))
        elif i.mnemonic == "call":
            assert not pointer(i), (row["id"], "near call through a pointer is not supported", hex(i.address))
            near.add((0, int(i.op_str, 16)))
    indirect = [c for c in row["calls"] if "indirect" in c]
    assert all(c["indirect"] == 1 and c["far"] and c["seg"] == 0 and c["load"] == 0 for c in indirect), (
        row["id"], "an indirect call has indirect 1, far 1, seg 0 and load 0")
    assert sorted(c["off"] for c in indirect) == sorted(pointers), (row["id"], "indirect calls", sorted(pointers))
    indirect_args(row, ins)
    direct = [c for c in row["calls"] if "indirect" not in c]
    assert {(c["seg"], c["off"]) for c in direct if c["far"]} == far
    assert {(c["seg"], c["off"]) for c in direct if not c["far"]} == near
    assert sorted(site for site, _ in row["fixups"]) == sorted(f for f in sites if start <= f < end)
    loaded = dict(row["fixups"])          # each far call goes where its loaded segment word says
    assert all(c["args"] >= 0 and c["args"] % 2 == 0 for c in row["calls"])
    load_of = {(c["seg"], c["off"]): c["load"] for c in direct if c["far"]}
    for i in ins:
        if i.mnemonic == "lcall" and not pointer(i):
            assert loaded[i.address + 3] == load_of[far_target(i)]
    image = bytearray(body)
    for site, value in row["fixups"]:
        image[site - start:site - start + 2] = value.to_bytes(2, "little")
    stubs = {linear(c["load"] if c["far"] else CODE_SEG, c["off"]): (c["seg"], c["off"], c["args"]) for c in direct}
    assert len(stubs) == len(direct)
    return bytes(image), stubs


def instruction_starts(row, image):
    return {i.address for i in demanded(row, image)}


def long_run_limit(row):
    """One fixed limit for a row that says why it needs more than the usual one.

    30000: the longest case of the only routine that needs more, OVL_0033_19F5,
    runs 28807 instructions.
    """
    if "long_run" not in row:
        return INSTRUCTION_LIMIT
    reason = row["long_run"]
    assert isinstance(reason, str) and reason.strip(), (row["id"], "long_run needs its reason")
    return LONG_RUN_LIMIT


def require_coverage(name, instructions, returned, reached, never=frozenset(), stopped=frozenset()):
    """Refuse a row whose cases never run to the end, or miss instructions when they do.

    never holds the proved addresses of never_run(). No case, stopped ones
    included, may run one of them.
    """
    assert returned, (name, "no case runs to the end")
    absent = sorted(never - instructions)
    assert not absent, (name, "listed as never run but not an instruction of the routine", [hex(a) for a in absent])
    ran = sorted(never & (reached | stopped))
    assert not ran, (name, "listed as never run but a case runs it", [hex(a) for a in ran])
    missing = sorted(instructions - never - reached)
    assert not missing, (name, "not reached by a case that runs to the end", [hex(a) for a in missing])


def load_batch_unrun(rows):
    """Exact returning-path gaps for the separately named Batch 5 limited group."""
    named = json.loads(Path(__file__).with_name("dos16_batch_5_unrun.json").read_text())
    assert isinstance(named, dict) and named.keys() <= set(rows)
    for rid, addresses in named.items():
        assert isinstance(addresses, list) and addresses, (rid, "empty unrun scope")
        assert all(isinstance(a, str) and a == f"{int(a, 16):04X}" and len(a) == 4
                   for a in addresses), (rid, "invalid unrun addresses")
        assert addresses == sorted(set(addresses)), (rid, "unsorted or repeated unrun addresses")
    return {rid: frozenset(int(a, 16) for a in addresses) for rid, addresses in named.items()}


def require_registered_coverage(name, instructions, returned, reached, never, stopped, unrun):
    if unrun:
        assert not never, (name, "do not mix unrun test scope and proved unreachable instructions")
        missing = instructions - reached
        assert missing == unrun, (name, "returning-path gap changed", sorted(missing), sorted(unrun))
    require_coverage(name, instructions - unrun, returned, reached, never, stopped)


def entry(row, image, case):
    rng = random.Random("e%d" % case["seed"])
    ram = bytearray(random_ram(case["seed"]))
    ds, ss, sp = LAYOUTS[case["layout"]]
    at = linear(CODE_SEG, row["start"])
    ram[at:at + len(image)] = image
    ret_cs, ret_ip = rng.randrange(0x1000, 0xC000), rng.randrange(0x10000)
    kind, back = row.get("ret"), linear(ret_cs, ret_ip)
    frame = [ret_ip, ret_cs]
    if kind == "ret":                    # a near return stays in the code segment
        frame, back = [ret_ip], linear(CODE_SEG, ret_ip)
    elif kind == "iret":
        frame.append(rng.randrange(0x10000) & FLAG_BITS | 2)
    for k, value in enumerate(frame):
        off = sp + 2 * k
        ram[linear(ss, off)], ram[linear(ss, off + 1)] = value & 0xFF, value >> 8
    regs = {name: rng.randrange(0x10000) for name in REGS}
    regs.update(cs=CODE_SEG, ip=row["start"], ds=ds, ss=ss, sp=sp, flags=rng.randrange(0x10000) & FLAG_BITS | 2)
    poke(ram, case, 0)
    return ram, regs, back


def stub(case, number, ram, regs, args, kind="far"):
    """What outside event number (from 1) does to the state."""
    if kind in ("halt", "exit", "ljmp"):   # nobody comes back
        return
    rng = random.Random("c%d.%d" % (case["seed"], number))
    if kind == "in":
        regs["ax"] = regs["ax"] & 0xFF00 | case["al"].get(str(number), rng.randrange(256)) & 0xFF
    elif kind != "out":
        for name in SCRATCH:
            regs[name] = rng.randrange(0x10000)
        regs["ax"] = case["al"].get(str(number), regs["ax"])
        regs["flags"] = rng.randrange(0x10000) & FLAG_BITS | 2
        if kind == "int":
            for name, value in case.get("int", {}).get(str(number), {}).items():
                assert name in INT_REGS and 0 <= value <= 0xFFFF, ("an INT cannot return this", name, value)
                assert name != "flags" or value == value & FLAG_BITS | 2, ("not a FLAGS image", value)
                regs[name] = value
        else:                            # the callee's return
            regs["ip"] = word(ram, regs["ss"], regs["sp"])
            if kind == "far":
                regs["cs"] = word(ram, regs["ss"], regs["sp"] + 2)
            regs["sp"] = (regs["sp"] + (2 if kind == "near" else 4) + args) & 0xFFFF
    poke(ram, case, number)


def event_sites(row, image):
    """Of the row's instructions: port and interrupt, transfer through a pointer, table jump."""
    if not any(key in row for key in ("events", "jtabs")) and not any("indirect" in c for c in row["calls"]):
        return {}, {}, {}
    ins = {i.address: i for i in demanded(row, image)}
    devices = {a: i for a, i in ins.items() if i.mnemonic in ("in", "out", "int")}
    transfers = {c["off"]: ("far", c["off"], c["args"]) for c in row["calls"] if "indirect" in c}
    transfers.update({a: ("ljmp", a, 0) for a, i in ins.items() if i.mnemonic == "ljmp"})
    tables = {site: (ins[site], table, targets) for site, table, _, targets in row.get("jtabs", ())}
    return devices, transfers, tables


def device_number(insn, regs):
    """The port of an IN or OUT, or the number of an INT."""
    from capstone import x86
    for op in insn.operands:
        if op.type == x86.X86_OP_IMM:
            return op.imm & 0xFF
    return regs["dx"]


def interrupt_kind(row, number, ax):
    """"exit" for the DOS call that ends the program, else "int"."""
    ah = ax >> 8
    assert ah in INT_FUNCTIONS.get(number, ()), (
        row["id"], "not a supported DOS or BIOS call", "INT %02Xh AH=%02Xh" % (number, ah))
    return "exit" if (number, ah) == ENDS_PROGRAM else "int"


def run_original(row, image, stubs, case, reached, lengths=None, synthetic=None):
    """The events, the final registers and the final RAM; lengths gets the instructions the case ran,
    synthetic the targets of indirect calls that are no known routine."""
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as x86
    ids = [getattr(x86, "UC_X86_REG_" + ("EFLAGS" if n == "flags" else n.upper())) for n in REGS]
    ram, regs, exit_at = entry(row, image, case)
    low = linear(CODE_SEG, row["start"])
    high = low + len(image)
    assert not low <= exit_at < high and exit_at not in stubs
    devices, transfers, tables = event_sites(row, image)
    bare = {linear(CODE_SEG, c["off"]) for c in row["calls"] if "near_true" in c}
    stop_at = halts(row)
    emu = Uc(UC_ARCH_X86, UC_MODE_16)
    emu.mem_map(0, RAM_SIZE)
    emu.mem_write(0, bytes(ram))
    events, done, landing = [], [], []
    synthetic = set() if synthetic is None else synthetic
    ran = [0]

    def read():
        return {name: emu.reg_read(i) & 0xFFFF for name, i in zip(REGS, ids)}

    def write(values):
        for name, i in zip(REGS, ids):
            emu.reg_write(i, values[name])

    def outside_event(kind, seg, off, args, skip=0):
        """Record the event, then end the run there or let the stub answer it."""
        state, memory = read(), bytearray(emu.mem_read(0, RAM_SIZE))
        events.append((seg, off, state, bytes(memory), kind, args, skip))
        if case["stop"] == len(events):
            done.append("stop")
            emu.emu_stop()
        elif kind in ("halt", "exit", "ljmp"):   # the routine does not go on
            done.append("return")
            emu.emu_stop()
        else:
            after = dict(state)
            stub(case, len(events), memory, after, args, kind)
            after["ip"] = (after["ip"] + skip) & 0xFFFF     # over an IN, OUT or INT
            emu.mem_write(0, bytes(memory))
            write(after)

    def on_code(_emu, address, _size, _user):
        if landing:                      # where an LCALL [mem] or JMP FAR [mem] went
            kind, site, args = landing.pop()
            if kind == "ljmp":
                outside_event(kind, EVENT[kind], site, args)
            else:
                seg, off = read()["cs"], read()["ip"]
                live_target(row["id"], site, seg, off, args, synthetic)
                outside_event(kind, seg, off, args)
        elif address in stubs:
            seg, off, args = stubs[address]
            outside_event("halt" if (seg, off) in stop_at else "near" if address in bare else "far", seg, off, args)
        elif address == exit_at:
            done.append("return")
            emu.emu_stop()
        else:
            assert low <= address < high, (row["id"], "execution left the body", hex(address))
            at = address - (CODE_SEG << 4)
            reached.add(at)
            ran[0] += 1
            if at in devices:
                insn, state = devices[at], read()
                kind, number = insn.mnemonic, device_number(insn, state)
                if kind == "int":
                    kind = interrupt_kind(row, number, state["ax"])
                outside_event(kind, EVENT[insn.mnemonic], number, 0, insn.size)
            elif at in transfers:
                landing.append(transfers[at])
            elif at in tables:           # the word this jump reads is the table's own word
                insn, table, targets = tables[at]
                state = read()
                slot = (state[insn.reg_name(insn.operands[0].mem.base)] + table) & 0xFFFF
                k, odd = divmod(slot - table, 2)
                assert not odd and 0 <= k < len(targets), (row["id"], "jump outside its table", hex(at))
                assert word(emu.mem_read(0, RAM_SIZE), state["ds"], slot) == targets[k], (
                    row["id"], "the case's table differs from the original's", hex(at))

    write(regs)
    hook = emu.hook_add(UC_HOOK_CODE, on_code)
    try:
        emu.emu_start(low, RAM_SIZE, count=long_run_limit(row))
    finally:
        # The hook closes over the emulator and the call-time RAM snapshots.
        emu.hook_del(hook)
    assert done == ["stop" if case["stop"] else "return"], (row["id"], "the case did not reach its end or stop", done)
    if lengths is not None:
        lengths.append(ran[0])
    happened = {str(k): e[4] for k, e in enumerate(events, 1)}    # with the stop's event and the ending INT
    answered = {k: kind for k, kind in happened.items() if k != str(case["stop"])}      # the stop takes no reply
    assert set(case.get("int", {})) <= {k for k, kind in answered.items() if kind == "int"}, (
        row["id"], "int values for no INT that returns")
    assert not any(happened.get(k) == "out" for k in case.get("al", {})), (
        row["id"], "al names an OUT, which takes no reply")
    assert not any(happened.get(str(when)) in ("in", "out", "int", "exit") for when, _, _ in case["pokes"] if when), (
        row["id"], "a poke at an IN, OUT or INT: no handler writes memory here")
    if case["stop"] or events and events[-1][4] == "exit":
        assert events[-1][3][low:high] == image, "the case overwrites the code"
        return events, events[-1][2], events[-1][3]
    memory = bytes(emu.mem_read(0, RAM_SIZE))
    assert memory[low:high] == image, "the case overwrites the code"
    return events, read(), memory


def difference(got_regs, got_ram, want_regs, want_ram):
    out = [(n, hex(got_regs[n]), hex(want_regs[n])) for n in REGS if got_regs[n] != want_regs[n]]
    if got_ram != want_ram:
        out.append(("RAM", [hex(i) for i in range(RAM_SIZE) if got_ram[i] != want_ram[i]][:12]))
    return out


def compare(row, image, stubs, model, number, case, reached, synthetic=None):
    lengths = []
    events, want_regs, want_ram = run_original(row, image, stubs, case, reached, lengths, synthetic)
    ram, regs, _ = entry(row, image, case)
    memory = (ctypes.c_uint8 * RAM_SIZE).from_buffer(ram)
    state, got = Cpu(**regs), []

    @CALLBACK
    def outside(_context, seg, off, _ram, cpu):
        now = {n: getattr(cpu[0], n) for n in REGS}
        got.append((seg, off, now, bytes(memory)))
        k = len(got)
        if case["stop"] == k or k > len(events) or (seg, off) != events[k - 1][:2]:
            return 0
        after = dict(now)
        kind, args, size = events[k - 1][4:]
        stub(case, k, ram, after, args, kind)
        after["ip"] = (after["ip"] + size) & 0xFFFF     # of an IN, OUT or INT, else 0: the C must name that address
        for n in REGS:
            setattr(cpu[0], n, after[n])
        return 1

    status = model(memory, RAM_SIZE, ctypes.byref(state), outside, None)
    where = (row["id"], "case", number)
    for k, (mine, theirs) in enumerate(zip(got, events), 1):
        assert mine[:2] == theirs[:2], where + ("call", k, mine[:2], "original", theirs[:2])
        delta = difference(mine[2], mine[3], theirs[2], theirs[3])
        assert not delta, where + ("state at call", k, delta)
    assert len(got) == len(events), where + ("calls", len(got), "original", len(events))
    delta = difference({n: getattr(state, n) for n in REGS}, bytes(memory), want_regs, want_ram)
    assert not delta, where + ("final state", delta)
    assert status == (CALL_ABORT if case["stop"] else OK), where + ("status", status)
    return lengths[0]


def build(rows, folder):
    library = Path(folder) / "dos16_handlers.so"
    command = ["cc", "-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-O1", "-shared", "-fPIC",
               "-DDOS16_SHIFT_AF=0", "-I", str(ROOT / "include"), "-I", str(ROOT / "src/recovered")]
    command += [str(ROOT / row["source"]) for row in rows] + ["-o", str(library)]
    subprocess.run(command, check=True)
    loaded, models = ctypes.CDLL(str(library)), {}
    for row in rows:
        model = models[row["id"]] = getattr(loaded, row["symbol"])
        model.argtypes = [RAM_PTR, ctypes.c_size_t, ctypes.POINTER(Cpu), CALLBACK, ctypes.c_void_p]
        model.restype = ctypes.c_int
    return models


def main():
    if len(sys.argv) != 2 or sys.argv[1] not in CHECKER_ROWS + ("all", "--compile-only"):
        raise SystemExit("usage: check_dos16_handlers.py ROW|all|--compile-only")
    import gc

    rows = [load(row) for row in (CHECKER_ROWS if sys.argv[1] in ("all", "--compile-only") else sys.argv[1:])]
    listed = dos16_unreachable.load_list(CHECKER_ROWS)
    named_unrun = load_batch_unrun(CHECKER_ROWS)
    with tempfile.TemporaryDirectory(prefix="poolrad-dos16-") as folder:
        models = build(rows, folder)
        if sys.argv[1] == "--compile-only":
            print("CHECKER_BUILD_OK")
            return
        for row in rows:
            image, stubs = original(row)
            never = never_run(row, listed.get(row["id"]))
            reached, stopped, returned, lengths, synthetic = set(), set(), 0, [], set()
            for number, case in enumerate(row["cases"], 1):
                lengths.append(compare(row, image, stubs, models[row["id"]], number, case,
                                       stopped if case["stop"] else reached, synthetic))
                # Callbacks can retain one full RAM image per outside call until
                # cyclic GC runs. Do not carry those snapshots into the next case.
                gc.collect()
                returned += not case["stop"]
            assert "long_run" not in row or max(lengths) > INSTRUCTION_LIMIT, (
                row["id"], "long_run is not called for: the longest case runs", max(lengths))
            unrun = named_unrun.get(row["id"], frozenset())
            require_registered_coverage(row["id"], instruction_starts(row, image), returned, reached,
                                        never, stopped, unrun)
            print("%s original-byte full-state parity: %d cases, %d instructions reached%s%s%s" % (
                row["id"], len(row["cases"]), len(reached),
                ", %d listed as never run" % len(never) if never else "",
                ", A-LIMITED unrun starts " + " ".join(f"{a:04X}" for a in sorted(unrun)) if unrun else "",
                synthetic_note(synthetic)))


if __name__ == "__main__":
    main()
