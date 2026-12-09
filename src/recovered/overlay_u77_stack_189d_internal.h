#ifndef POOLRAD_RECOVERED_OVERLAY_U77_STACK_189D_INTERNAL_H
#define POOLRAD_RECOVERED_OVERLAY_U77_STACK_189D_INTERNAL_H

#include "poolrad/recovered/overlay_u77_stack_189d.h"

/* The original public callback does not consume the arguments. The raw
 * adapter enters the real far callee, which consumes them with RETF 8. */
pr_u77_189d_status pr_u77_stack_189d_impl(
    uint8_t *ram, size_t ram_size, pr_u77_189d_cpu *cpu,
    pr_u77_189d_remove remove_node, void *context, size_t max_nodes,
    int real_far_return);

#endif
