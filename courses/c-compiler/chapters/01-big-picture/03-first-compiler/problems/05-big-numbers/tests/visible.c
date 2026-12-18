#include "minic_test.h"
#include "mcc.h"

#define HEAD "    .globl main\nmain:\n"

TEST(small_stays_movq) {
    StrBuf out = {0};
    emit_program(&out, 42);
    ASSERT_EQ_STR(sb_cstr(&out), HEAD "    movq $42, %rax\n    ret\n");
    sb_free(&out);
}

TEST(two_to_the_31_uses_movabsq) {
    StrBuf out = {0};
    emit_program(&out, 2147483648L);
    ASSERT_EQ_STR(sb_cstr(&out), HEAD "    movabsq $2147483648, %rax\n    ret\n");
    sb_free(&out);
}
