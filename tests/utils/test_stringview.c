
#include "stringview.h"
#include "../../../tests/testframwork/test_framework.h"

/* Helper macro */
#define INIT_BUF(name, size) uint8_t name[size] = {0}
#define ASSERT_SV_EQ(sv, str) do{ \
    ASSERT_STR_EQ((char*)(sv)->data, str); \
    ASSERT_EQ((sv)->length, strlen(str)); \
}while(0)


/* ================================================================
 * TEST 1 — init / init_from_cstr
 * ================================================================ */
TEST(test_stringview_init)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    ASSERT_TRUE(stringview_init(&sv, buf, sizeof(buf)));
    ASSERT_SV_EQ(&sv, "");

    ASSERT_TRUE(stringview_init_from_cstr(&sv, buf, sizeof(buf), "HELLO"));
    ASSERT_SV_EQ(&sv, "HELLO");
}


/* ================================================================
 * TEST 2 — new_copy / delete
 * ================================================================ */
TEST(test_stringview_new_copy)
{
    stringview_t sv;

    uint8_t src[] = "WORLD";
    ASSERT_TRUE(stringview_new_copy(&sv, src, 5));

    ASSERT_SV_EQ(&sv, "WORLD");

    stringview_delete(&sv);
    ASSERT_NULL(sv.data);
}


/* ================================================================
 * TEST 3 — clone
 * ================================================================ */
TEST(test_stringview_clone)
{
    stringview_t src, dst;
    INIT_BUF(buf_src, 16);
    INIT_BUF(buf_dst, 16);

    stringview_init_from_cstr(&src, buf_src, sizeof(buf_src), "ABCDEF");

    ASSERT_TRUE(stringview_clone(&src, &dst, buf_dst, sizeof(buf_dst)));

    ASSERT_SV_EQ(&dst, "ABCDEF");
}


/* ================================================================
 * TEST 4 — clear / free
 * ================================================================ */
TEST(test_stringview_clear_free)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "XYZ");
    stringview_clear(&sv);

    ASSERT_SV_EQ(&sv, "");

    stringview_free(&sv);
    ASSERT_NULL(sv.data);
}


/* ================================================================
 * TEST 5 — substring
 * ================================================================ */
TEST(test_stringview_substring)
{
    stringview_t src, dst;
    INIT_BUF(buf_src, 32);
    INIT_BUF(buf_dst, 32);

    stringview_init_from_cstr(&src, buf_src, sizeof(buf_src), "HELLO WORLD");
    stringview_init(&dst, buf_dst, sizeof(buf_dst));

    ASSERT_TRUE(stringview_substring(&src, 6, 5, &dst));
    ASSERT_SV_EQ(&dst, "WORLD");
}


/* ================================================================
 * TEST 6 — delete_range / delete_at
 * ================================================================ */
TEST(test_stringview_delete_range_and_at)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "ABCDEFG");

    ASSERT_TRUE(stringview_delete_range(&sv, 2, 3)); // remove CDE
    ASSERT_SV_EQ(&sv, "ABFG");

    ASSERT_TRUE(stringview_delete_at(&sv, 1)); // remove B
    ASSERT_SV_EQ(&sv, "AFG");
}


/* ================================================================
 * TEST 7 — insert / insert_char
 * ================================================================ */
TEST(test_stringview_insert)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "AAAA");

    ASSERT_TRUE(stringview_insert(&sv, 2, (uint8_t*)"BBB", 3));
    ASSERT_SV_EQ(&sv, "AABBBAA");

    ASSERT_TRUE(stringview_insert_char(&sv, 0, 'X'));
    ASSERT_SV_EQ(&sv, "XAABBBAA");
}


/* ================================================================
 * TEST 8 — replace_range
 * ================================================================ */
TEST(test_stringview_replace_range)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "HELLO WORLD");

    ASSERT_TRUE(stringview_replace_range(&sv, 6, 5, (uint8_t*)"THERE", 5));

    ASSERT_SV_EQ(&sv, "HELLO THERE");
}


/* ================================================================
 * TEST 9 — trim_left / trim_right / trim
 * ================================================================ */
TEST(test_stringview_trim)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "___HELLO___");

    ASSERT_TRUE(stringview_trim_left(&sv, '_'));
    ASSERT_SV_EQ(&sv, "HELLO___");

    ASSERT_TRUE(stringview_trim_right(&sv, '_'));
    ASSERT_SV_EQ(&sv, "HELLO");

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "___HELLO___");
    ASSERT_TRUE(stringview_trim(&sv, '_'));
    ASSERT_SV_EQ(&sv, "HELLO");
}


/* ================================================================
 * TEST 10 — left / right
 * ================================================================ */
TEST(test_stringview_left_right)
{
    stringview_t src, dst;
    INIT_BUF(buf_src, 32);
    INIT_BUF(buf_dst, 32);

    stringview_init_from_cstr(&src, buf_src, sizeof(buf_src), "ABCDEFGH");
    stringview_init(&dst, buf_dst, sizeof(buf_dst));

    ASSERT_TRUE(stringview_left(&src, 3, &dst));
    ASSERT_SV_EQ(&dst, "ABC");

    ASSERT_TRUE(stringview_right(&src, 3, &dst));
    ASSERT_SV_EQ(&dst, "FGH");
}


/* ================================================================
 * TEST 11 — pad_left / pad_right
 * ================================================================ */
TEST(test_stringview_pad)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "HELLO");

    ASSERT_TRUE(stringview_pad_left(&sv, 8, '_'));
    ASSERT_SV_EQ(&sv, "___HELLO");

    ASSERT_TRUE(stringview_pad_right(&sv, 12, '*'));
    ASSERT_SV_EQ(&sv, "___HELLO****");
}


/* ================================================================
 * TEST 12 — repeat_char
 * ================================================================ */
TEST(test_stringview_repeat_char)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init(&sv, buf, sizeof(buf));

    ASSERT_TRUE(stringview_repeat_char(&sv, 'X', 5));
    ASSERT_SV_EQ(&sv, "XXXXX");
}


/* ================================================================
 * TEST 13 — remove_spaces / remove_non_printable
 * ================================================================ */
TEST(test_stringview_remove_chars)
{
    stringview_t sv;
    INIT_BUF(buf, 32);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "A B C  D");
    ASSERT_TRUE(stringview_remove_spaces(&sv));
    ASSERT_SV_EQ(&sv, "ABCD");

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "AB\nC\tD");
    ASSERT_TRUE(stringview_remove_non_printable(&sv));
    ASSERT_SV_EQ(&sv, "ABCD");
}


/* ================================================================
 * TEST 14 — index_of / last_index_of / contains / starts_with / ends_with
 * ================================================================ */
TEST(test_stringview_find_ops)
{
    stringview_t sv, pat, tmp;
    INIT_BUF(buf, 64);
    INIT_BUF(buf_pat,16);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "ABCDEFABC");

    stringview_init_from_cstr(&pat, buf_pat, sizeof(buf_pat), "ABC");

    ASSERT_EQ(stringview_index_of(&sv, &pat), 0);
    ASSERT_EQ(stringview_last_index_of(&sv, &pat), 6);

    ASSERT_TRUE(stringview_contains(&sv, &pat));
    ASSERT_TRUE(stringview_starts_with(&sv, &pat));
    ASSERT_TRUE(stringview_ends_with(&sv, &pat));
}


/* ================================================================
 * TEST 15 — replace_first / replace_all
 * ================================================================ */
TEST(test_stringview_replace_ops)
{
    stringview_t sv, pat, rep;
    INIT_BUF(buf, 64);
    INIT_BUF(buf_pat, 16);
    INIT_BUF(buf_rep, 16);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "ABC ABC ABC");
    stringview_init_from_cstr(&pat, buf_pat, sizeof(buf_pat), "ABC");
    stringview_init_from_cstr(&rep, buf_rep, sizeof(buf_rep), "X");

    ASSERT_TRUE(stringview_replace_first(&sv, &pat, &rep));
    ASSERT_SV_EQ(&sv, "X ABC ABC");

    ASSERT_EQ(stringview_replace_all(&sv, &pat, &rep), 2);
    ASSERT_SV_EQ(&sv, "X X X");
}


/* ================================================================
 * TEST 16 — split_char / split_str / join_char
 * ================================================================ */
TEST(test_stringview_split_join)
{
    stringview_t sv;
    INIT_BUF(buf, 64);

    stringview_init_from_cstr(&sv, buf, sizeof(buf), "A,B,C");

    stringview_t parts[4] = {0};
    size_t count = stringview_split_char(&sv, ',', parts, 4, false);
    ASSERT_EQ(count, 3);

    ASSERT_STR_EQ((char*)parts[0].data, "A");
    ASSERT_STR_EQ((char*)parts[1].data, "B");
    ASSERT_STR_EQ((char*)parts[2].data, "C");

    /* Join */
    INIT_BUF(join_buf,64);
    stringview_t joined;
    stringview_init(&joined, join_buf, sizeof(joined));

    ASSERT_TRUE(stringview_join_char(&joined, parts, count, ','));
    ASSERT_SV_EQ(&joined, "A,B,C");

    /* cleanup allocated parts */
    for(size_t i=0;i<count;i++)
        stringview_delete(&parts[i]);
}

