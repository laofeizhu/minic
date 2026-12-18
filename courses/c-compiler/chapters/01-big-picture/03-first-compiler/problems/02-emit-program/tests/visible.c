#include "minic_test.h"
#include "mcc.h"

TEST(example_value_7) {
    StrBuf out = {0};
    emit_program(&out, 7);
    ASSERT_EQ_STR(sb_cstr(&out), "    .globl main\nmain:\n    movq $7, %rax\n    ret\n");
    sb_free(&out);
}
