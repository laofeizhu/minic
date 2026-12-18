#include "minic_test.h"
#include "mcc.h"

TEST(value_0) {
    StrBuf out = {0};
    emit_program(&out, 0);
    ASSERT_EQ_STR(sb_cstr(&out), "    .globl main\nmain:\n    movq $0, %rax\n    ret\n");
    sb_free(&out);
}

TEST(value_int32_max) {
    StrBuf out = {0};
    emit_program(&out, 2147483647);
    ASSERT_EQ_STR(sb_cstr(&out), "    .globl main\nmain:\n    movq $2147483647, %rax\n    ret\n");
    sb_free(&out);
}

TEST(appends_after_existing_text) {
    StrBuf out = {0};
    sb_append(&out, "# header\n");
    emit_program(&out, 1);
    ASSERT_EQ_STR(sb_cstr(&out), "# header\n    .globl main\nmain:\n    movq $1, %rax\n    ret\n");
    sb_free(&out);
}
