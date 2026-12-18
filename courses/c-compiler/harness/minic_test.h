/* minic_test.h — tiny test harness for minic C courses.
 *
 *   #include "minic_test.h"
 *   TEST(adds_small_numbers) { ASSERT_EQ_INT(add(2, 3), 5); }
 *
 * Each TEST runs in its own forked process, so a crash or infinite loop in one
 * test does not hide the results of the others. Results are printed by the
 * harness as one JSON object per line; anything your code prints is captured
 * and shown next to the test that printed it.
 */
#ifndef MINIC_TEST_H
#define MINIC_TEST_H

#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef void (*minic_test_fn)(void);

void minic_register(const char *name, minic_test_fn fn, const char *file, int line);
void minic_fail(const char *file, int line, const char *expr, const char *expected, const char *got);
void minic_assert_str(const char *file, int line, const char *expr, const char *got, const char *expected);
void minic_assert_int_array(const char *file, int line, const char *expr,
                            const int *got, const int *expected, size_t n);

#define TEST(name)                                                              \
    static void minic_test_##name(void);                                        \
    __attribute__((constructor)) static void minic_reg_##name(void) {           \
        minic_register(#name, minic_test_##name, __FILE__, __LINE__);           \
    }                                                                           \
    static void minic_test_##name(void)

#define ASSERT_TRUE(cond)                                                       \
    do { if (!(cond)) minic_fail(__FILE__, __LINE__, #cond, "true", "false"); } while (0)

#define ASSERT_FALSE(cond)                                                      \
    do { if ((cond)) minic_fail(__FILE__, __LINE__, "!(" #cond ")", "false", "true"); } while (0)

#define ASSERT_EQ_INT(actual, expected)                                         \
    do {                                                                        \
        long long minic_a_ = (long long)(actual);                               \
        long long minic_e_ = (long long)(expected);                             \
        if (minic_a_ != minic_e_) {                                             \
            char minic_eb_[32], minic_gb_[32];                                  \
            snprintf(minic_eb_, sizeof minic_eb_, "%lld", minic_e_);            \
            snprintf(minic_gb_, sizeof minic_gb_, "%lld", minic_a_);            \
            minic_fail(__FILE__, __LINE__, #actual, minic_eb_, minic_gb_);      \
        }                                                                       \
    } while (0)

#define ASSERT_EQ_STR(actual, expected)                                         \
    minic_assert_str(__FILE__, __LINE__, #actual, (actual), (expected))

#define ASSERT_EQ_INT_ARRAY(actual, expected, n)                                \
    minic_assert_int_array(__FILE__, __LINE__, #actual, (actual), (expected), (n))

#define ASSERT_NULL(p)                                                          \
    do { if ((p) != NULL) minic_fail(__FILE__, __LINE__, #p, "NULL", "non-NULL pointer"); } while (0)

#define ASSERT_NOT_NULL(p)                                                      \
    do { if ((p) == NULL) minic_fail(__FILE__, __LINE__, #p, "non-NULL pointer", "NULL"); } while (0)

#endif
