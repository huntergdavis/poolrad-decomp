/* GAME.OVR unit 3B9h +0708 composed through real callees; see overlay_u3b9_entry7_0708_composed.h. */
#include "poolrad/recovered/overlay_u3b9_entry7_0708_composed.h"
#include "poolrad/recovered/resident_0464_flush_1b52_cpu.h"
#include <string.h>

typedef struct {
    pr_bus *bus;
    const pr_u3b9_0708_env *env;
    pr_u3b9_0708_composed_diagnostic *d;
    int exited;
} run_t;

_Static_assert(sizeof(pr_u3b9_0708_cpu) == sizeof(pr_r0464_video_cpu) && sizeof(pr_u3b9_0708_cpu) == sizeof(pr_system_text_cpu) &&
               sizeof(pr_u3b9_0708_cpu) == sizeof(pr_r0899_cpu) && sizeof(pr_u3b9_0708_cpu) == sizeof(pr_r0464_sprite_cpu) &&
               sizeof(pr_u3b9_0708_cpu) == sizeof(pr_cpu), "CPU14 layout");

static run_t *enter(void *context, uint16_t site)
{
    run_t *r = context;
    r->d->site = site; r->d->status = -1; r->d->calls += 1u;
    return r;
}

static int hook_00ff(void *context, uint8_t *ram, size_t size, pr_u3b9_0708_cpu *c)
{
    run_t *r = enter(context, 0x072Du); pr_r0464_video_cpu in; int s, intr = -1;
    memcpy(&in, c, sizeof in); s = (int)pr_r0464_restore_mode_00ff_cpu(ram, size, &in, &r->env->video, &intr); memcpy(c, &in, sizeof in);
    r->d->status = s; r->d->service = intr;
    return s != PR_R0464_VIDEO_OK;
}

static int hook_0919(void *context, uint8_t *ram, size_t size, pr_u3b9_0708_cpu *c)
{
    run_t *r = enter(context, 0x073Fu); pr_system_text_cpu in; int s, svc = -1;
    memcpy(&in, c, sizeof in); s = (int)pr_system_write_str_0919(ram, size, &in, &r->env->text, &svc); memcpy(c, &in, sizeof in);
    r->d->status = s; r->d->service = svc;
    return s != PR_SYSTEM_TEXT_RETURNED;
}

static int hook_084a(void *context, uint8_t *ram, size_t size, pr_u3b9_0708_cpu *c)
{
    run_t *r = enter(context, 0x0744u); pr_system_text_cpu in; int s, svc = -1;
    memcpy(&in, c, sizeof in); s = (int)pr_system_writeln_084a(ram, size, &in, &r->env->text, &svc); memcpy(c, &in, sizeof in);
    r->d->status = s; r->d->service = svc;
    return s != PR_SYSTEM_TEXT_RETURNED;
}

/* QUIT never returns: Halt is reported to the model as a failed hook and mapped to EXIT by the composed entry. */
static int hook_quit(void *context, uint8_t *ram, size_t size, pr_u3b9_0708_cpu *c)
{
    run_t *r = enter(context, 0x0749u); pr_r0899_cpu in; int s;
    memcpy(&in, c, sizeof in); s = (int)pr_r0899_quit_0000_cpu(ram, size, &in, &r->env->quit, &r->d->quit); memcpy(c, &in, sizeof in);
    r->d->status = s; r->exited = s == PR_R0899_QUIT_EXIT;
    return 1;
}

static int hook_0d71(void *context, uint8_t *ram, size_t size, pr_u3b9_0708_cpu *c)
{
    run_t *r = enter(context, 0x07ACu); pr_r0464_sprite_cpu in; int s;
    memcpy(&in, c, sizeof in); s = (int)pr_r0464_sprite_0d71_cpu(ram, size, &in, r->env->sprite_loopbacks, &r->d->sprite); memcpy(c, &in, sizeof in);
    r->d->status = s;
    return s != PR_R0464_SPRITE_CPU_OK;
}

/* 1B52 runs on this body's bus (EGA attached or not); its SYSTEM segment is the live 0464 segment's load base + 0AF8h. */
static int hook_1b52(void *context, uint8_t *ram, size_t size, pr_u3b9_0708_cpu *c)
{
    run_t *r = enter(context, 0x07B5u); pr_cpu in; int s;
    (void)ram; (void)size;
    pr_vm_register_res0464_flush_1b52();   /* idempotent: registers 1B52 and the Borland RTL it calls */
    memcpy(&in, c, sizeof in);
    s = (int)pr_vm_run_res_0464_1b52(&in, r->bus, (uint16_t)(c->cs - 0x0464u), r->env->flush_steps);
    memcpy(c, &in, sizeof in);
    r->d->status = s;
    return s != PR_VM_OK;
}

static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

int pr_u3b9_0708_composed(pr_bus *bus, size_t ram_size, pr_u3b9_0708_cpu *cpu, const pr_u3b9_0708_env *env,
                          pr_u3b9_0708_composed_diagnostic *diagnostic)
{
    pr_u3b9_0708_composed_diagnostic fallback;
    run_t run;
    pr_u3b9_0708_cpu_hooks hooks;
    int status;
    if (bus == NULL || bus->ram == NULL || cpu == NULL || env == NULL || ram_size != PR_U3B9_0708_CPU_RAM_SIZE ||
        cpu->ip != 0x0708u || cpu->sp < PR_U3B9_0708_COMPOSED_SP_MIN || cpu->sp > 0xFFF8u ||
        !plain_segment(cpu->cs) || !plain_segment(cpu->ds) || !plain_segment(cpu->ss))
        return PR_U3B9_0708_CPU_ARGUMENT;
    run.bus = bus; run.env = env; run.d = diagnostic != NULL ? diagnostic : &fallback; run.exited = 0;
    memset(run.d, 0, sizeof *run.d); run.d->status = -1; run.d->service = -1; run.d->sprite.move_status = -1;
    hooks.context = &run; hooks.hook_policy = PR_U3B9_0708_HOOK_CONTRACT;
    hooks.resident_0464_00ff = hook_00ff; hooks.system_0919 = hook_0919; hooks.system_084a = hook_084a;
    hooks.resident_0899_0000 = hook_quit; hooks.resident_0464_0d71 = hook_0d71; hooks.resident_0464_1b52 = hook_1b52;
    status = (int)pr_u3b9_0708_cpu_run(bus->ram, ram_size, cpu, PR_U3B9_0708_RETF_WRAPPED_SS, PR_U3B9_0708_CODE_PINNED, &hooks);
    if (status == PR_U3B9_0708_CPU_CALLEE_FAILED && run.exited) return PR_U3B9_0708_COMPOSED_EXIT;
    return status;
}
