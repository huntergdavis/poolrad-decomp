# Pilot and family members: readable versions that compile to the same machine code

**Generated** by `tools/readable/check_pilot.py --write`; do not edit by hand. Each `src/readable/X.c` and `src/readable/families/X.c` is compared with `src/recovered/X.c` by `tools/readable/same_code.py`.

- Compiler: `gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0` (x86_64-linux-gnu)
- Flags: `gcc -std=c11 -g0 -fno-ident -fno-pic -fno-pie -fno-lto -w -fno-asynchronous-unwind-tables -fno-stack-protector -fcf-protection=none -fno-stack-clash-protection -U_FORTIFY_SOURCE -c -O2 -isystem -ffile-prefix-map=DIR=.`
- SAME means: `.text`, `.rodata`, `.data`, `.bss` size, relocations and exported symbols are equal; debug info, names of local symbols and file names are ignored.

| File | -O2 (the proof) | -O0 (information) | `.text` bytes | `.text` SHA-256 | old SHA-256 | new SHA-256 |
|---|---|---|---:|---|---|---|
| `overlay_u1e_handler_0249_dos16.c` | SAME | DIFFERENT | 3958 | `cbb8e6e340b68f33` | `931a279dd5f68136` | `7d4d7324c8a6c49f` |
| `overlay_u5e_handler_0123_dos16.c` | SAME | DIFFERENT | 2538 | `1cec8d81da16201e` | `8bd478f68cf5c19a` | `f5f25dc580eaf63a` |
| `overlay_u86_handler_2217_dos16.c` | SAME | DIFFERENT | 2136 | `d82b3649385e6398` | `c827d252d5ca8551` | `52dcf94583b4f3a0` |
| `overlay_u86_handler_2e4d_dos16.c` | SAME | DIFFERENT | 3964 | `62867186b88cb3c8` | `3456d96e7ae29bbd` | `b00887dc79953ea7` |
| `overlay_u9e_handler_1081_dos16.c` | SAME | DIFFERENT | 3265 | `48e5a5eafdc12661` | `65e9a62a58b8465b` | `29952f5db876ef24` |
| `families/overlay_u38_handler_165d_dos16.c` | SAME | DIFFERENT | 852 | `b94c8efa56541a70` | `88c0bf62c570efb2` | `79185a841e0fcc9e` |
| `families/overlay_u38_handler_1671_dos16.c` | SAME | DIFFERENT | 852 | `08680a56dad7c459` | `adaa6536255db684` | `c152429b37f506c3` |
| `families/overlay_u38_handler_1699_dos16.c` | SAME | DIFFERENT | 1356 | `12c7fe0525c753de` | `292ed6a78b6ba6c8` | `a611209a4e61a955` |
| `families/overlay_u38_handler_16e6_dos16.c` | SAME | DIFFERENT | 1396 | `930016dc56f15acb` | `3107525c6320e66a` | `9cb05553e4cde583` |
| `families/overlay_u38_handler_170b_dos16.c` | SAME | DIFFERENT | 852 | `8f61618cabe81f45` | `27448ffdc8a1b131` | `7e521415e0bca1da` |
