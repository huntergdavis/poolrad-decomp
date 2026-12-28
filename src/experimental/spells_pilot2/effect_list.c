#include "spells_internal.h"

bool p2_append_keyed_effect(P2Context *c, uint8_t key, uint16_t word,
                           uint8_t byte_3, uint8_t byte_4)
{
    P2Reply allocation;
    if (!p2_service(c, P2_ALLOCATE_EFFECT_NODE, (P2Request){.amount = 9}, &allocation) ||
        !p2_bind(c, P2_APPEND_NODE, allocation.subject))
        return false;

    /* Service callbacks may relocate the caller's list binding. */
    P2Ref list = p2_binding(c, P2_APPEND_HEADER);
    P2Ref head = p2_ref(c, P2_EFFECT_LIST_HEAD, list);
    if (p2_nil(head)) {
        if (!p2_put_ref(c, P2_EFFECT_LIST_HEAD, list, allocation.subject))
            return false;
    } else {
        p2_bind(c, P2_APPEND_CURSOR, head);
        for (;;) {
            if (!p2_walk(c))
                return false;
            P2Ref cursor = p2_binding(c, P2_APPEND_CURSOR);
            P2Ref next = p2_ref(c, P2_EFFECT_NEXT, cursor);
            if (p2_nil(next)) {
                P2Ref node = p2_binding(c, P2_APPEND_NODE);
                if (!p2_put_ref(c, P2_EFFECT_NEXT, cursor, node))
                    return false;
                break;
            }
            if (!p2_bind(c, P2_APPEND_CURSOR, next))
                return false;
        }
    }

    P2Ref node = p2_binding(c, P2_APPEND_NODE);
    if (!p2_put_ref(c, P2_EFFECT_NEXT, node, p2_none()))
        return false;
    node = p2_binding(c, P2_APPEND_NODE);
    if (!p2_put_byte(c, P2_EFFECT_KEY, node, 0, key))
        return false;
    node = p2_binding(c, P2_APPEND_NODE);
    if (!p2_write(c, P2_EFFECT_WORD, node, 0, (P2Cell){.word = word}))
        return false;
    node = p2_binding(c, P2_APPEND_NODE);
    if (!p2_put_byte(c, P2_EFFECT_BYTE_4, node, 0, byte_4))
        return false;
    node = p2_binding(c, P2_APPEND_NODE);
    return p2_put_byte(c, P2_EFFECT_BYTE_3, node, 0, byte_3);
}
