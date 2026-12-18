#include "minic_test.h"
#include "mcc.h"

#define HEAD "    .globl main\nmain:\n"

TEST(boundary_int32_max_stays_movq) {
    StrBuf out = {0};
    emit_program(&out, 2147483647L);
    ASSERT_EQ_STR(sb_cstr(&out), HEAD "    movq $2147483647, %rax\n    ret\n");
    sb_free(&out);
}

TEST(two_to_the_32) {
    StrBuf out = {0};
    emit_program(&out, 4294967296L);
    ASSERT_EQ_STR(sb_cstr(&out), HEAD "    movabsq $4294967296, %rax\n    ret\n");
    sb_free(&out);
}

TEST(int64_max) {
    StrBuf out = {0};
    emit_program(&out, 9223372036854775807L);
    ASSERT_EQ_STR(sb_cstr(&out), HEAD "    movabsq $9223372036854775807, %rax\n    ret\n");
    sb_free(&out);
}
