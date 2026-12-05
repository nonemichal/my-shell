#include "minunit.h"
#include "string_view.h"
#include <stddef.h>

static bool tokens_match(string_view_array a, const char *const expected[],
                         size_t n) {
  if (a.len != n)
    return false;
  for (size_t i = 0; i < n; i++) {
    if (!sv_equal(a.sv_ptr[i], sv_from_string(expected[i])))
      return false;
  }
  return true;
}

MU_TEST(test_sv_from_string) {
  char *test_string = "test_string";
  size_t string_len = 11;
  string_view test_sv = sv_from_string(test_string);

  mu_assert_int_eq(string_len, test_sv.len);

  int cmp_result = memcmp(test_string, test_sv.data, string_len);
  mu_check(cmp_result == 0);
}

MU_TEST(test_sv_at) {
  char *test_string = "test_string";
  string_view test_sv = sv_from_string(test_string);
  string_view empty_sv = {};
  size_t index1 = 6;
  size_t index2 = 7;
  char char1 = 't';
  char char2 = 'r';

  mu_check(char1 == sv_at(test_sv, index1));
  mu_check(char2 == sv_at(test_sv, index2));
  mu_check('\0' == sv_at(test_sv, 69));
  mu_check('\0' == sv_at(empty_sv, 0));
}

MU_TEST(test_sv_equal) {
  char *test_string = "test_string";
  string_view test_sv = sv_from_string(test_string);
  string_view test_sv2 = sv_from_string("test_string");
  string_view test_sv3 = sv_from_string("test_string2");
  string_view test_sv4 = sv_from_string("test_strina");
  string_view test_sv5 = sv_from_string("");
  string_view test_sv6 = sv_from_string("");

  mu_check(sv_equal(test_sv, test_sv2));
  mu_check(!sv_equal(test_sv, test_sv3));
  mu_check(!sv_equal(test_sv, test_sv4));
  mu_check(sv_equal(test_sv5, test_sv6));
}

MU_TEST(test_sv_equal_str) {
  char *test_string = "test_string";
  string_view test_sv = sv_from_string(test_string);
  char *test_sv2 = "test_string";
  char *test_sv3 = "test_string2";
  char *test_sv4 = "test_strina";
  string_view test_sv5 = sv_from_string("");
  char *test_sv6 = "";

  mu_check(sv_equal_str(test_sv, test_sv2));
  mu_check(!sv_equal_str(test_sv, test_sv3));
  mu_check(!sv_equal_str(test_sv, test_sv4));
  mu_check(sv_equal_str(test_sv5, test_sv6));
}

MU_TEST(test_sv_array_at) {
  string_view sv_test_ptr[4] = {{.data = "test", .len = 4},
                                {.data = "string", .len = 6},
                                {.data = "split", .len = 5},
                                {.data = "by", .len = 2}};
  string_view_array sv_test_array = {.sv_ptr = sv_test_ptr, .len = 4};
  size_t index1 = 0;
  size_t index2 = 1;
  string_view sv1 = {.data = "test", .len = 4};
  string_view sv2 = {.data = "string", .len = 6};
  string_view_array wrong_sv_array = {.sv_ptr = nullptr, .len = 4};
  string_view empty_sv = {};

  mu_check(sv_equal(sv1, sv_array_at(sv_test_array, index1)));
  mu_check(sv_equal(sv2, sv_array_at(sv_test_array, index2)));
  mu_check(sv_equal(empty_sv, sv_array_at(sv_test_array, 69)));
  mu_check(sv_equal(empty_sv, sv_array_at(wrong_sv_array, 0)));
}

MU_TEST(test_sv_trim) {
  char *test_string = "test_string";
  string_view test_sv = sv_from_string(test_string);
  string_view empty_sv = {};
  string_view test_sv2 = sv_from_string("  test_string");
  string_view test_sv3 = sv_from_string("test_string  ");
  string_view test_sv4 = sv_from_string("  test_string  ");
  string_view test_sv5 = sv_from_string("    ");

  string_view test_sv2_trimmed = sv_trim(test_sv2);
  string_view test_sv3_trimmed = sv_trim(test_sv3);
  string_view test_sv4_trimmed = sv_trim(test_sv4);
  string_view test_sv5_trimmed = sv_trim(test_sv5);
  string_view empty_sv_trimmed = sv_trim(empty_sv);

  mu_check(sv_equal(test_sv, test_sv2_trimmed));
  mu_check(sv_equal(test_sv, test_sv3_trimmed));
  mu_check(sv_equal(test_sv, test_sv4_trimmed));
  mu_check(sv_equal(empty_sv, test_sv5_trimmed));
  mu_check(sv_equal(empty_sv_trimmed, empty_sv));
}

MU_TEST(test_sv_split_by) {
  string_view s = sv_from_string("  test string split by   ");
  string_view_array a = sv_split_by(s, ' ');
  const char *const expected[] = {"test", "string", "split", "by"};

  mu_assert_int_eq(4, (int)a.len);
  mu_check(tokens_match(a, expected, 4));
  free(a.sv_ptr);
}

MU_TEST(test_sv_split_by_no_delim) {
  string_view_array a = sv_split_by(sv_from_string("abc"), ' ');
  const char *const expected[] = {"abc"};

  mu_assert_int_eq(1, (int)a.len);
  mu_check(tokens_match(a, expected, 1));
  free(a.sv_ptr);
}

MU_TEST(test_sv_split_by_single_char) {
  string_view_array a = sv_split_by(sv_from_string("a"), ' ');

  mu_assert_int_eq(1, (int)a.len);
  mu_assert_int_eq(1, (int)a.sv_ptr[0].len);
  free(a.sv_ptr);
}

MU_TEST(test_sv_split_by_empty_inputs) {
  string_view_array a = sv_split_by(sv_from_string(""), ' ');
  mu_assert_int_eq(0, (int)a.len);
  free(a.sv_ptr);

  string_view empty_sv = {};
  string_view_array b = sv_split_by(empty_sv, ' ');
  mu_assert_int_eq(0, (int)b.len);
  free(b.sv_ptr);

  string_view_array c = sv_split_by(sv_from_string("     "), ' ');
  mu_assert_int_eq(0, (int)c.len);
  free(c.sv_ptr);
}

MU_TEST(test_sv_split_by_multiple_delims) {
  string_view_array a = sv_split_by(sv_from_string("a   b    c"), ' ');
  const char *const expected[] = {"a", "b", "c"};

  mu_assert_int_eq(3, (int)a.len);
  mu_check(tokens_match(a, expected, 3));
  free(a.sv_ptr);
}

MU_TEST(test_sv_split_by_edge_delims) {
  string_view_array a = sv_split_by(sv_from_string(",,a,b,,"), ',');
  const char *const expected[] = {"a", "b"};

  mu_assert_int_eq(2, (int)a.len);
  mu_check(tokens_match(a, expected, 2));
  free(a.sv_ptr);
}

MU_TEST_SUITE(string_view_test_suite) {
  MU_RUN_TEST(test_sv_from_string);
  MU_RUN_TEST(test_sv_at);
  MU_RUN_TEST(test_sv_equal);
  MU_RUN_TEST(test_sv_equal_str);
  MU_RUN_TEST(test_sv_array_at);
  MU_RUN_TEST(test_sv_trim);
  MU_RUN_TEST(test_sv_split_by);
  MU_RUN_TEST(test_sv_split_by_no_delim);
  MU_RUN_TEST(test_sv_split_by_single_char);
  MU_RUN_TEST(test_sv_split_by_empty_inputs);
  MU_RUN_TEST(test_sv_split_by_multiple_delims);
  MU_RUN_TEST(test_sv_split_by_edge_delims);
}

int main() {
  MU_RUN_SUITE(string_view_test_suite);
  MU_REPORT();
  return MU_EXIT_CODE;
}
