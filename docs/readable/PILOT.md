# Pilot: readable versions that compile to the same machine code

**Generated** by `tools/readable/check_pilot.py --write`; do not edit by hand. Each `src/readable/X.c` is compared with `src/recovered/X.c` by `tools/readable/same_code.py`.

- Compiler: `gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0` (x86_64-linux-gnu)
- Flags: `gcc -std=c11 -g0 -fno-ident -fno-pic -fno-pie -fno-lto -w -fno-asynchronous-unwind-tables -fno-stack-protector -fcf-protection=none -fno-stack-clash-protection -U_FORTIFY_SOURCE -c -O2 -isystem -ffile-prefix-map=DIR=.`
- SAME means: `.text`, `.rodata`, `.data`, `.bss` size, relocations and exported symbols are equal; debug info, names of local symbols and file names are ignored.

| File | -O2 (the proof) | -O0 (information) | `.text` bytes | `.text` SHA-256 | old SHA-256 | new SHA-256 |
|---|---|---|---:|---|---|---|
| `overlay_u1e_handler_0249_dos16.c` | SAME | DIFFERENT | 3958 | `cbb8e6e340b68f33` | `931a279dd5f68136` | `8b88f096df041e75` |
| `overlay_u5e_handler_0123_dos16.c` | SAME | DIFFERENT | 2538 | `1cec8d81da16201e` | `8bd478f68cf5c19a` | `664ca76b2bcf1059` |
| `overlay_u86_handler_2217_dos16.c` | SAME | DIFFERENT | 2136 | `d82b3649385e6398` | `c827d252d5ca8551` | `a0896f952a49429a` |
| `overlay_u86_handler_2e4d_dos16.c` | SAME | DIFFERENT | 3964 | `62867186b88cb3c8` | `3456d96e7ae29bbd` | `0a266c0f57276e80` |
| `overlay_u9e_handler_1081_dos16.c` | SAME | DIFFERENT | 3265 | `48e5a5eafdc12661` | `65e9a62a58b8465b` | `5f24d368090229dc` |
