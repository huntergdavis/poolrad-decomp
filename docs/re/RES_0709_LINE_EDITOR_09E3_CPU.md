# RES_0709_09E3 bottom-row line editor

Row 766, RES_IMAGE_07A73, is one 387-byte original procedure (165 decoded
instruction starts). Loaded span 0709:[09E3,0B66), expanded image
[07A73,07BF6), raw START.EXE [07AAC,07C2F). Body SHA-256
822b4aeac02e3396c177fbdb18187c6040862ec3595d7ffde16b8eb221565baf.
The original exits through RETF 8 at +0B63, leaving the caller's far
output pointer on the stack.

[Original return evidence](COLD_START_CODEWORD_ROW14_RETURN_PATH.md) records
the Enter return to U19:+0302. [ECL caller evidence](U1C_INPUT_STRING_FULLSTATE_0994.md)
pins the far output pointer and its use by the downstream script string store.
Sheep Recall 356742 independently records the one near and three relocated
overlay far calls and the editor's own input, cursor and edit-buffer policy.

The recovered C body calls the existing row clear and printer, ReadKey with
its CRT/driver composition, and SYSTEM StrStore, StrLoad, CharStr, StrCat,
StrCopy and UpCase. It constructs the calling frames in shared RAM and
requires each dependency to return to the original continuation. The editor
and existing display helpers share the same bus and EGA device.

The registered command is
`python3 tools/overlay/res0709_line_editor_09e3_cpu_audit.py --unicorn`.
Six owner-media cases cover empty Enter and Escape, lowercase typing and
uppercase result, empty and nonempty backspace, ignored input, and explicit
length-limit rejection. Comparison through the outer return includes
CPU14 with raw FLAGS, the entire 1 MiB backing RAM, the remaining result
pointer, scripted keyboard events, ordered EGA OUTs and VRAM write operands,
and final modeled EGA state. The returning fixtures retain the coverage guard for all 165 parent
instruction starts and 18 ReadKey entries.

Two additional fixtures run through real ReadKey using the credited
[0BF5 prompt's modeled stop environments](RES_0709_MSGBOX_0BF5_CPU.md):
Ctrl-C with ParamStr STING stops at relocated SYSTEM:+00E9 (EXIT), and
pending CRT Break stops at relocated CRT:+014B (BREAK). Both compare
CPU14 with raw FLAGS, all backing RAM, scripted events, ordered EGA
effects and final modeled EGA state at the stop. The parent reports KEY at
+0A2B with the corresponding child status. Neither original path resumes
at +0A30, executes the final result assignment or reaches the outer RETF.
Both leave the entire 41-byte output window unchanged. The selected frame uses immutable
loaded code, ordinary nonwrapping stack and disjoint ordinary-RAM argument
windows outside the EGA aperture. The scripted BIOS exposes one blocking
key per iteration and empty typeahead. Native activation of these fixtures,
actual hardware IRQ timing, physical EGA behavior and aliasing remain
unverified. The nonreturn fixtures establish modeled stops only. Intermediate flag
producers are not individually witness-checked.

This work introduces no accounting or separate credit for dependencies.
Git records the configured maintainer placeholder for the native Writer
lane. Verified personal re-attribution is required before public release.
