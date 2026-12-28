"""Test-only one-change controls; never used to author the candidates."""

ROWS = {'subject':'OVL_0086_2EE5','dirty':'OVL_0038_0400','late':'OVL_0086_2EE5'}


def source_with_mutation(text, mutation):
    if mutation=='subject':
        old='(pilot_request){.subject=target, .amount=encoded, .a=*out_value, .b=1}'
        new=('(pilot_request){.subject={{target.off[0],target.off[1]},'
             '{target.seg[0],(uint8_t)(target.seg[1]^1u)}}, .amount=encoded, .a=*out_value, .b=1}')
    elif mutation=='dirty':
        old='        member->CHARACTER_COMBAT_SIDE = (uint8_t)((arg->EFFECT_CHARM_SIDE_STATE >> 6) & 1u);'
        new=old+'\n        member->pad_10f ^= 1u;'
    elif mutation=='late':
        old=('    const pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);\n'
             '    if (!ds || !service(ctx, COMPUTE_2EE5, (pilot_request){.subject=target, .id=ds->CURRENT_SPELL_ID, .a=0x26}, &encoded))\n'
             '        return false;\n'
             '    const uint8_t *out_value = ctx->bind(ctx->user, EFFECT_OUT_R);\n'
             '    return out_value && service(ctx, ATTACH_2EE5, (pilot_request){.subject=target, .amount=encoded, .a=*out_value, .b=1}, NULL);')
        new=('    const uint8_t *out_value = ctx->bind(ctx->user, EFFECT_OUT_R);\n'
             '    if (!out_value)\n'
             '        return false;\n'
             '    const uint8_t early = *out_value;\n'
             '    const pr_effect_ds_6816 *ds = ctx->bind(ctx->user, SAVING_WINDOW);\n'
             '    if (!ds || !service(ctx, COMPUTE_2EE5, (pilot_request){.subject=target, .id=ds->CURRENT_SPELL_ID, .a=0x26}, &encoded))\n'
             '        return false;\n'
             '    return service(ctx, ATTACH_2EE5, (pilot_request){.subject=target, .amount=encoded, .a=early, .b=1}, NULL);')
    else:
        raise ValueError('unknown mutation')
    if text.count(old)!=1:
        raise ValueError(f'{mutation}: typed control anchor changed')
    return text.replace(old,new,1)
