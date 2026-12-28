/* Checked-route test host. State and arguments are serialized independently
 * of CPU layout. No raw stack pointer, address or scratch register is a key. */
enum { CALL, COMPLETED, REFUSED, ENTRY_RESULT, SCENARIO, ROUTE_RESULT };
static uint8_t args[1024];
static unsigned used, semantic;
static void bytes_of(const void *p, unsigned n)
{
    CHECK(n <= sizeof args - used);
    memcpy(args + used, p, n);
    used += n;
}
static void byte_arg(unsigned a) { uint8_t v = (uint8_t)a; bytes_of(&v, 1); }
static void word_arg(unsigned a) { byte_arg(a); byte_arg(a >> 8); }
static void text_arg(const uint8_t *s) { bytes_of(s, 1u + *s); }
static void emit(unsigned id, unsigned phase)
{
    if (semantic) {
        unsigned header[] = {id, phase, events, used};
        CHECK(fwrite(header, sizeof header, 1, stdout) == 1);
        CHECK(fwrite(args, 1, used, stdout) == used);
        /* Fixed normalized host allocation at LOAD+14F2, length 4000h.
         * Exposed var contents are encoded separately above. */
        const unsigned low = SS * 16u, high = low + 0x4000;
        CHECK(fwrite(mem, 1, low, stdout) == low);
        CHECK(fwrite(mem + high, 1, sizeof mem - high, stdout) == sizeof mem - high);
    }
    used = 0;
}
static void area_result(unsigned id, const pr_dos16_cpu *c, pr_dos16_status status)
{
    byte_arg(status);
    if (status == PR_DOS16_OK && id == 0x0989) byte_arg(c->ax);
    emit(id, ENTRY_RESULT);
}

/* Independent decoder at the retained/caller edge. s is valid only for
 * this synchronous service; output views are sampled before caller reuse. */
static void decode(unsigned id, const uint8_t *s, const pr_dos16_cpu *c, unsigned phase)
{
    if (!semantic) return;
    if (phase == CALL) {
        switch (id) {
        case 0x002b002f: case 0x00ba27d9: case 0x03ca0025: case 0x00ba290b: break;
        case 0x00003171: case 0x08ae00dc: word_arg(word(s+4)); break;
        case 0x0af8182a: byte_arg(s[4]); break;
        case 0x0af80b0b: text_arg(ptr(s+4)); break; /* destination is out */
        case 0x0af80b98: case 0x0af80c10:
            text_arg(ptr(s+8)); text_arg(ptr(s+4)); break;
        case 0x0af80b25: text_arg(ptr(s+10)); word_arg(word(s+4)); break;
        case 0x03c5002a: {
            text_arg(ptr(s+22)); text_arg(ptr(s+18));
            for (int j = 16; j >= 8; j -= 2) byte_arg(s[j]);
            byte_arg(*ptr(s+4));
            const uint8_t *frame = mem + 16u * SS + c->bp;
            CHECK(word(s) == 0x09d5 || word(s) == 0x0ebf || word(s) == 0x0ffe);
            byte_arg(frame[word(s) == 0x09d5 ? -3 : -44]);
            byte_arg(frame[word(s) == 0x09d5 ? -2 : -1]);
            break;
        }
        case 0x0af816a8:
            word_arg(word(s+6)); byte_arg(s[4]); bytes_of(ptr(s+8), word(s+6)); break;
        case 0x008c0025: byte_arg(s[6]); byte_arg(s[4]); break;
        case 0x03d0002f: bytes_of(ptr(s+4), 66); break;
        case 0x04642595:
            CHECK(!word(ptr(s+4)) && !word(ptr(s+4)+2));
            bytes_of(ptr(s+4), 4); break;
        default: CHECK(0);
        }
    } else if (phase == COMPLETED) {
        switch (id) {
        case 0x0af8182a: byte_arg(c->ax); break;
        case 0x0af80b0b: case 0x0af80b98: text_arg(ptr(s+8)); break;
        case 0x0af80b25: text_arg(ptr(s+6)); break;
        case 0x0af80c10: byte_arg(!!(c->flags & 0x40)); break;
        case 0x03c5002a: {
            const uint8_t *frame = mem + 16u * SS + c->bp;
            byte_arg(c->ax); byte_arg(*ptr(s+4));
            byte_arg(frame[word(s) == 0x09d5 ? -3 : -44]);
            byte_arg(frame[word(s) == 0x09d5 ? -2 : -1]);
            break;
        }
        case 0x0af816a8: bytes_of(ptr(s+8), word(s+6)); break;
        case 0x03d0002f: bytes_of(ptr(s+4), 66); break;
        case 0x04642595: bytes_of(ptr(s+4), 4); break;
        default: break;
        }
    }
    emit(id, phase);
}

static void start_service(unsigned id) { CHECK(++events < 64); emit(id, CALL); }
static bool finish_service(unsigned id) { emit(id, COMPLETED); return true; }
static bool host_load(void *ctx, uint8_t *dst, const uint8_t *src)
{
    (void)ctx;
    text_arg(src); start_service(0x0af80b0b);
    memmove(dst, src, 1u + src[0]);
    text_arg(dst); return finish_service(0x0af80b0b);
}
static bool host_append(void *ctx, uint8_t *dst, const uint8_t *src)
{
    (void)ctx;
    text_arg(dst); text_arg(src); start_service(0x0af80b98);
    CHECK(dst[0] + src[0] <= 255);
    memmove(dst + 1 + dst[0], src+1, src[0]);
    dst[0] += src[0];
    text_arg(dst); return finish_service(0x0af80b98);
}
static bool host_assign(void *ctx, uint8_t *dst, const uint8_t *src, uint16_t limit)
{
    (void)ctx;
    text_arg(src); word_arg(limit); start_service(0x0af80b25);
    CHECK(limit == 40 && src[0] <= limit);
    memmove(dst, src, 1u + src[0]);
    text_arg(dst); return finish_service(0x0af80b25);
}
static bool host_compare(void *ctx, const uint8_t *a, const uint8_t *b, bool *equal)
{
    (void)ctx;
    text_arg(a); text_arg(b); start_service(0x0af80c10);
    *equal = a[0] == b[0] && !memcmp(a+1, b+1, a[0]);
    ++menus;
    byte_arg(*equal); return finish_service(0x0af80c10);
}
static bool host_input(void *ctx, const uint8_t *prompt, const uint8_t *choices,
                       uint8_t a, uint8_t b, uint8_t x, uint8_t y, uint8_t z,
                       uint8_t *ext, pr_map_input_locals parent, uint8_t *key)
{
    (void)ctx;
    text_arg(prompt); text_arg(choices);
    byte_arg(a); byte_arg(b); byte_arg(x); byte_arg(y); byte_arg(z);
    byte_arg(*ext); byte_arg(*parent.key); byte_arg(*parent.decision);
    start_service(0x03c5002a);
    CHECK(input < 2 && (input == 0 || menus == 1));
    if (refuse_move && input) {
        refuse_prompt(ext, parent.key, parent.decision);
        return false;
    }
    *ext = input == 0;
    *key = input++ ? keys[scenario] : 'H';
    byte_arg(*key); byte_arg(*ext); byte_arg(*parent.key); byte_arg(*parent.decision);
    return finish_service(0x03c5002a);
}
static bool host_display(void *ctx)
{
    (void)ctx;
    start_service(0x00ba290b); return finish_service(0x00ba290b);
}
static bool host_clear(void *ctx, uint8_t a, uint8_t b, uint8_t c, uint8_t e)
{
    (void)ctx; (void)a; (void)b; (void)c; (void)e;
    CHECK(0); return false; /* unsupported on both test routes */
}
static bool host_resident(void *ctx, uint16_t command)
{
    (void)ctx;
    word_arg(command); start_service(0x08ae00dc);
    return finish_service(0x08ae00dc); /* scripted no-device response */
}
static bool host_fill(void *ctx, uint8_t *dst, uint16_t count, uint8_t value)
{
    (void)ctx;
    CHECK(count == 3);
    word_arg(count); byte_arg(value); bytes_of(dst,count); start_service(0x0af816a8);
    memset(dst, value, count); ++filled;
    bytes_of(dst,count); return finish_service(0x0af816a8);
}
static bool host_clock(void *ctx, uint8_t first, uint8_t second)
{
    (void)ctx;
    byte_arg(first); byte_arg(second); start_service(0x008c0025);
    return finish_service(0x008c0025);
}
static bool host_finish(void *ctx, uint8_t *buf)
{
    (void)ctx;
    bytes_of(buf,66); start_service(0x03d0002f);
    bytes_of(buf,66); return finish_service(0x03d0002f);
}
static bool host_release(void *ctx, uint8_t *slot)
{
    (void)ctx;
    CHECK(!word(slot) && !word(slot+2));
    bytes_of(slot,4); start_service(0x04642595);
    bytes_of(slot,4); return finish_service(0x04642595);
}
static const pr_map_services services = {
    host_load, host_append, host_assign, host_compare, host_input, host_display, host_clear,
    host_resident, host_fill, host_clock, host_finish, host_release
};
