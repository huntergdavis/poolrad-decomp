/* Build the original test translation units with just their entry names
 * redirected here. Feed the same inputs to both implementations. */
#include "portable_abi.h"

#include <assert.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

static unsigned long cases;

pr_u3bd_nibble_status compare_047b(const pr_u3bd_nibble_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *result, pr_u3bd_nibble_report *r)
{
    ++cases;
    uint8_t old = 0xa5;
    pr_u3bd_nibble_report expected;
    pr_u3bd_nibble_status want = pr_u3bd_entry2(s, x, y, selector, result ? &old : NULL,
                                                   r ? &expected : NULL);
    pr_u3bd_nibble_status got = trial_047b(s, x, y, selector, result, r);
    assert(got == want);
    assert(!r || memcmp(r, &expected, sizeof *r) == 0);
    assert(old == (got == PR_U3BD_NIBBLE_ARGUMENT ? 0xa5 : *result));
    return got;
}

pr_u3bd_field_status compare_0350(const pr_u3bd_field_state *s, uint8_t x, uint8_t y,
                                 uint8_t selector, uint8_t *result, pr_u3bd_field_report *r)
{
    ++cases;
    uint8_t old = 0xa5;
    pr_u3bd_field_report expected;
    pr_u3bd_field_status want = pr_u3bd_entry3(s, x, y, selector, result ? &old : NULL,
                                                   r ? &expected : NULL);
    pr_u3bd_field_status got = trial_0350(s, x, y, selector, result, r);
    assert(got == want);
    assert(!r || memcmp(r, &expected, sizeof *r) == 0);
    assert(old == (got == PR_U3BD_FIELD_ARGUMENT ? 0xa5 : *result));
    return got;
}

int portable_047b(void);
int portable_0350(void);

int main(void)
{
    clock_t start = clock();
    if (portable_047b()) return 1;
    printf("047B portable %lu calls, %.6f CPU s\n", cases, (double)(clock() - start) / CLOCKS_PER_SEC);
    cases = 0;
    start = clock();
    if (portable_0350()) return 1;
    printf("0350 portable %lu calls, %.6f CPU s\n", cases, (double)(clock() - start) / CLOCKS_PER_SEC);
    return 0;
}
