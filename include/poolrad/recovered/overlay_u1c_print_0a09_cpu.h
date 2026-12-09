#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_PRINT_0A09_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_PRINT_0A09_CPU_H

#include "poolrad/recovered/resident_00ba_word_string_1073_cpu.h"
#include "poolrad/recovered/resident_0709_msgbox_0bf5_cpu.h"
#include "poolrad/recovered/resident_0709_printer_0768_cpu.h"

/* Raw-CPU composition of GAME.OVR U1C [0A09,0A9F) (150 bytes, 65
 * instructions, plain RETF): the shared ECL PRINT (11h) / PRINTCLEAR (12h)
 * handler. docs/re/U1C_PRINT_0A09_CPU.md. The existing bounded hook model in
 * overlay_u1c_print_0a09.h is unchanged; this API is separate.
 *
 * Enter at IP 0A09 after the far call, with the return IP/CS at SS:SP and no
 * arguments. Every far call runs a real model on the same CPU and RAM:
 *   +0A13 U25 entry 2 (+0000 operand loader, via the loaded 002B:002A stub)
 *   +0A32 U25 entry 1 (+0136 slot value, via the loaded 002B:0025 stub)
 *   +0A38 resident 00BA:1073 (word to string into the 256-byte local)
 *   +0A46 SYSTEM StrStore 0B25 (local -> DS:70C8, capacity FFh)
 *   +0A69/+0A91 resident 0709:0768 window printer; its window-full
 *         STOP_BF5 is completed by the real 0709:0BF5 prompt and the printer
 *         resumes at 0999h, as in 0768's registered continuous mode.
 * Each far call's operands, each stub's EA target and the SYSTEM segment
 * are read live from RAM. Each callee must return to the next instruction.
 *
 * CS, DS and SS must be ordinary in 00BA:1073's sense (segment < 9000h or
 * >= B000h, so no segment window reaches the aperture); otherwise ARGUMENT.
 * Domain (caller obligations, not refusals): exactly 1 MiB A20-off RAM on
 * a bus with EGA attached; immutable relocated code; the callee contracts' operand, script, table, font and page
 * state; and frame/data/code disjointness. The slot-value chain may walk the
 * party list: as in its own credit, only finite lists are admitted.
 * Entry SP 0416h..FFFCh reserves every reached nested frame without offset
 * wrap (0768 entry at SP-116h, loader entry at SP-108h). Outside it, or with
 * bad pointers or IP, the result is ARGUMENT with nothing changed.
 *
 * Limits are refusal boundaries (LIMIT), never a substitute for a return:
 * the loader's operand and string budgets, the printer and nested budgets
 * (fresh on each printer entry and resume) and max_prompts window-full
 * prompts per print. ReadKey's environment comes from prompt_env.
 * State is retained at CODE, TRANSFER, CALLEE_STOP and LIMIT; the optional
 * diagnostic starts at -1/-1 and names the latest reached call site and that
 * callee's raw status. */
typedef pr_res_1073_cpu pr_u1c_0a09_cpu;

typedef enum {
    PR_U1C_0A09_RETURNED = 0,
    PR_U1C_0A09_ARGUMENT,
    PR_U1C_0A09_CODE,
    PR_U1C_0A09_TRANSFER,
    PR_U1C_0A09_CALLEE_STOP,
    PR_U1C_0A09_LIMIT
} pr_u1c_0a09_status;

typedef struct {
    size_t max_operands, max_string_iterations;
    pr_r0709_printer_budget printer;
    const pr_r0709_0bf5_env *prompt_env;
    size_t max_prompts;
} pr_u1c_0a09_limits;

typedef struct { int site, callee_status; } pr_u1c_0a09_diagnostic;

pr_u1c_0a09_status pr_u1c_print_0a09_bus_cpu(
    pr_bus *bus, size_t size, pr_u1c_0a09_cpu *cpu,
    const pr_u1c_0a09_limits *limits, pr_u1c_0a09_diagnostic *diagnostic);

#endif
