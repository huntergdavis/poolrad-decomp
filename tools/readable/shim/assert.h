/* Stand-in for <assert.h> used only by same_code.py (put first on the include path).
 * The real macro passes __LINE__, __FILE__ and the expression text to __assert_fail, so
 * moving a line would change the object code although the program is the same. Here the
 * failure call carries only __func__; the tested expression is still compiled, so its
 * meaning is still compared. With NDEBUG the macro is empty, as in the real header. */
#ifndef POOLRAD_SAME_CODE_ASSERT_H
#define POOLRAD_SAME_CODE_ASSERT_H
#ifdef __cplusplus
extern "C" {
#endif
extern void pr_same_code_assert_fail(const char *function) __attribute__((noreturn));
#ifdef __cplusplus
}
#endif
#ifdef NDEBUG
#define assert(expression) ((void)0)
#else
#define assert(expression) ((expression) ? (void)0 : pr_same_code_assert_fail(__func__))
#endif
#ifndef __cplusplus
#define static_assert _Static_assert
#endif
#endif
