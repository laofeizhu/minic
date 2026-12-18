#include "minic_test.h"
#include "strbuf.h"

TEST(example_1_number) {
    StrBuf sb = {0};
    sb_appendf(&sb, "  movq $%d, %%rax\n", 42);
    ASSERT_EQ_STR(sb_cstr(&sb), "  movq $42, %rax\n");
    sb_free(&sb);
}

TEST(example_2_two_calls) {
    StrBuf sb = {0};
    sb_appendf(&sb, "%s:", "main");
    sb_appendf(&sb, "%s", "\n");
    ASSERT_EQ_STR(sb_cstr(&sb), "main:\n");
    sb_free(&sb);
}
