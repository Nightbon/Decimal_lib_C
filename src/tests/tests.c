#include <check.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../s21_helpers.h"

void s21_decimal_from_int(int value, s21_decimal *dst) {
  s21_from_int_to_decimal(value, dst);
}

int is_decimal_equal(s21_decimal a, s21_decimal b) {
  return a.bits[0] == b.bits[0] && a.bits[1] == b.bits[1] &&
         a.bits[2] == b.bits[2] && a.bits[3] == b.bits[3];
}

START_TEST(from_float_to_decimal_test) {
  s21_decimal result;
  s21_decimal expected;

  // NULL dst
  ck_assert_int_eq(s21_from_float_to_decimal(1.0f, NULL), 1);

  ck_assert_int_eq(s21_from_float_to_decimal(NAN, &result), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(INFINITY, &result), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(-INFINITY, &result), 1);
  ck_assert_int_eq(s21_from_float_to_decimal(8.0e28f, &result),
                   1);                                              // Too large
  ck_assert_int_eq(s21_from_float_to_decimal(1e-29f, &result), 1);  // Too small

  s21_from_int_to_decimal(0, &expected);
  ck_assert_int_eq(s21_from_float_to_decimal(0.0f, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  s21_from_int_to_decimal(123456, &expected);
  s21_set_scale(&expected, 3);  // 123.456
  ck_assert_int_eq(s21_from_float_to_decimal(123.456f, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  s21_from_int_to_decimal(-123456, &expected);
  s21_set_scale(&expected, 3);  // -123.456
  ck_assert_int_eq(s21_from_float_to_decimal(-123.456f, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  float s21_max_float = 7.922816e28f;
  ck_assert_int_eq(s21_from_float_to_decimal(s21_max_float, &result), 0);

  float neg_zero = -0.0f;
  s21_from_int_to_decimal(0, &expected);
  s21_set_sign(&expected, 1);
  ck_assert_int_eq(s21_from_float_to_decimal(neg_zero, &result), 0);
  ck_assert(
      is_decimal_equal(result, expected));  // Здесь битовое сравнение уместно

  s21_decimal expected_small;

  s21_from_int_to_decimal(123, &expected_small);
  s21_set_scale(&expected_small, 27);

  s21_decimal result_small;
  ck_assert_int_eq(s21_from_float_to_decimal(1.23e-25f, &result_small), 0);

  ck_assert(s21_is_equal(result_small, expected_small));
}
END_TEST

START_TEST(from_int_to_decimal_test) {
  s21_decimal result;
  s21_decimal expected;

  ck_assert_int_eq(s21_from_int_to_decimal(1, NULL), 1);

  expected.bits[0] = 12345;
  expected.bits[1] = 0;
  expected.bits[2] = 0;
  expected.bits[3] = 0;
  ck_assert_int_eq(s21_from_int_to_decimal(12345, &result), 0);
  ck_assert_int_eq(is_decimal_equal(result, expected), 1);

  expected.bits[0] = 12345;
  expected.bits[1] = 0;
  expected.bits[2] = 0;
  s21_set_sign(&expected, 1);
  ck_assert_int_eq(s21_from_int_to_decimal(-12345, &result), 0);
  ck_assert_int_eq(is_decimal_equal(result, expected), 1);

  expected.bits[0] = 0;
  s21_set_sign(&expected, 0);
  ck_assert_int_eq(s21_from_int_to_decimal(0, &result), 0);
  ck_assert_int_eq(is_decimal_equal(result, expected), 1);

  expected.bits[0] = INT_MAX;
  ck_assert_int_eq(s21_from_int_to_decimal(INT_MAX, &result), 0);
  ck_assert_int_eq(is_decimal_equal(result, expected), 1);

  expected.bits[0] = INT_MAX;
  expected.bits[0] += 1;
  s21_set_sign(&expected, 1);
  ck_assert_int_eq(s21_from_int_to_decimal(INT_MIN, &result), 0);
  ck_assert_int_eq(is_decimal_equal(result, expected), 1);
}
END_TEST

START_TEST(from_decimal_to_int_test) {
  s21_decimal d;
  int result;

  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, NULL), 1);

  d.bits[3] = (29 << 16);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 1);
  d.bits[3] = 0;

  s21_from_int_to_decimal(12345, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, 12345);

  s21_from_int_to_decimal(-12345, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, -12345);

  s21_from_float_to_decimal(-123.999f, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, -123);

  s21_from_int_to_decimal(INT_MAX, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, INT_MAX);

  s21_from_int_to_decimal(INT_MIN, &d);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 0);
  ck_assert_int_eq(result, INT_MIN);

  d.bits[0] = 0xFFFFFFFF;
  d.bits[1] = 0;
  d.bits[2] = 0;
  d.bits[3] = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 1);

  d.bits[0] = 0xFFFFFFFF;
  s21_set_sign(&d, 1);
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 1);

  d.bits[0] = 1;
  d.bits[1] = 1;
  d.bits[2] = 0;
  d.bits[3] = 0;
  ck_assert_int_eq(s21_from_decimal_to_int(d, &result), 1);
}
END_TEST

START_TEST(from_decimal_to_float_test) {
  s21_decimal d;
  float result;

  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(s21_from_decimal_to_float(d, NULL), 1);

  d.bits[3] = (29 << 16);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 1);
  d.bits[3] = (1 << 23);  // Set unused bit
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 1);
  d.bits[3] = 0;

  s21_from_int_to_decimal(12345, &d);
  s21_set_scale(&d, 2);  // 123.45
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_tol(result, 123.45f, 1e-6);

  s21_from_int_to_decimal(-12345, &d);
  s21_set_scale(&d, 2);  // -123.45
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq_tol(result, -123.45f, 1e-6);

  s21_from_int_to_decimal(0, &d);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq(result, 0.0f);

  s21_set_sign(&d, 1);
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
  ck_assert_float_eq(result, -0.0f);
  ck_assert(signbit(result));

  d.bits[0] = 0xFFFFFFFF;
  d.bits[1] = 0xFFFFFFFF;
  d.bits[2] = 0;
  d.bits[3] = 0;
  ck_assert_int_eq(s21_from_decimal_to_float(d, &result), 0);
}
END_TEST

START_TEST(comparison_operators_test) {
  s21_decimal a, b;

  s21_from_float_to_decimal(123.45f, &a);
  s21_from_float_to_decimal(123.450f, &b);
  ck_assert(s21_is_equal(a, b));

  s21_from_int_to_decimal(123, &a);
  s21_from_int_to_decimal(-123, &b);
  ck_assert(!s21_is_equal(a, b));

  s21_from_int_to_decimal(0, &a);
  s21_from_int_to_decimal(0, &b);
  s21_set_sign(&b, 1);            // -0
  ck_assert(s21_is_equal(a, b));  // 0 == -0

  a.bits[3] = (29 << 16);  // Invalid decimal
  ck_assert_int_eq(s21_is_equal(a, b),
                   1);  // Должно вернуть 1 как признак "истинности", но код
                        // может иметь другую логику

  s21_from_int_to_decimal(1, &a);
  s21_from_int_to_decimal(2, &b);
  ck_assert(s21_is_not_equal(a, b));

  ck_assert(s21_is_less(a, b));
  s21_negate(a, &a);             // a = -1
  s21_negate(b, &b);             // b = -2
  ck_assert(s21_is_less(b, a));  // -2 < -1
  s21_from_int_to_decimal(-5, &a);
  s21_from_int_to_decimal(5, &b);
  ck_assert(s21_is_less(a, b));

  s21_from_int_to_decimal(5, &a);
  s21_from_int_to_decimal(5, &b);
  ck_assert(s21_is_less_or_equal(a, b));
  s21_from_int_to_decimal(4, &a);
  ck_assert(s21_is_less_or_equal(a, b));

  s21_from_int_to_decimal(10, &a);
  s21_from_int_to_decimal(5, &b);
  ck_assert(s21_is_greater(a, b));
  s21_from_int_to_decimal(-5, &a);
  s21_from_int_to_decimal(-10, &b);
  ck_assert(s21_is_greater(a, b));

  s21_from_int_to_decimal(5, &a);
  s21_from_int_to_decimal(5, &b);
  ck_assert(s21_is_greater_or_equal(a, b));
  s21_from_int_to_decimal(6, &a);
  ck_assert(s21_is_greater_or_equal(a, b));
}
END_TEST

START_TEST(truncate_test) {
  s21_decimal d, result, expected;

  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(s21_truncate(d, NULL), 1);

  d.bits[3] = (29 << 16);
  ck_assert_int_eq(s21_truncate(d, &result), 1);
  d.bits[3] = 0;

  s21_from_float_to_decimal(123.456f, &d);
  s21_from_int_to_decimal(123, &expected);
  ck_assert_int_eq(s21_truncate(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_float_to_decimal(-123.456f, &d);
  s21_from_int_to_decimal(-123, &expected);
  ck_assert_int_eq(s21_truncate(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(500, &d);
  s21_from_int_to_decimal(500, &expected);
  ck_assert_int_eq(s21_truncate(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));
}
END_TEST

START_TEST(negate_test) {
  s21_decimal d, result, expected;

  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(s21_negate(d, NULL), 1);

  s21_from_int_to_decimal(10, &d);
  d.bits[3] = (29 << 16);
  s21_from_int_to_decimal(-10, &expected);
  expected.bits[3] |= (29 << 16);
  ck_assert_int_eq(s21_negate(d, &result), 1);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(123, &d);
  s21_from_int_to_decimal(-123, &expected);
  ck_assert_int_eq(s21_negate(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(-123, &d);
  s21_from_int_to_decimal(123, &expected);
  ck_assert_int_eq(s21_negate(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(0, &d);
  s21_from_int_to_decimal(0, &expected);
  s21_set_sign(&expected, 1);
  ck_assert_int_eq(s21_negate(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));
}
END_TEST

START_TEST(floor_test) {
  s21_decimal d, result, expected;

  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(s21_floor(d, NULL), 1);

  d.bits[3] = (29 << 16);
  ck_assert_int_eq(s21_floor(d, &result), 1);
  d.bits[3] = 0;

  s21_from_float_to_decimal(123.7f, &d);
  s21_from_int_to_decimal(123, &expected);
  ck_assert_int_eq(s21_floor(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_float_to_decimal(-123.7f, &d);
  s21_from_int_to_decimal(-124, &expected);
  ck_assert_int_eq(s21_floor(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(-5, &d);
  s21_from_int_to_decimal(-5, &expected);
  ck_assert_int_eq(s21_floor(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));
}
END_TEST

START_TEST(round_test) {
  s21_decimal d, result, expected;

  s21_from_int_to_decimal(1, &d);
  ck_assert_int_eq(s21_round(d, NULL), 1);

  d.bits[3] = (29 << 16);
  ck_assert_int_eq(s21_round(d, &result), 1);
  d.bits[3] = 0;

  s21_from_int_to_decimal(123, &d);
  ck_assert_int_eq(s21_round(d, &result), 0);
  ck_assert(is_decimal_equal(result, d));

  s21_from_float_to_decimal(123.4f, &d);
  s21_from_int_to_decimal(123, &expected);
  ck_assert_int_eq(s21_round(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_float_to_decimal(123.6f, &d);
  s21_from_int_to_decimal(124, &expected);
  ck_assert_int_eq(s21_round(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_float_to_decimal(122.5f, &d);
  s21_from_int_to_decimal(122, &expected);
  ck_assert_int_eq(s21_round(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_float_to_decimal(123.5f, &d);
  s21_from_int_to_decimal(124, &expected);
  ck_assert_int_eq(s21_round(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_float_to_decimal(-122.5f, &d);
  s21_from_int_to_decimal(-122, &expected);
  ck_assert_int_eq(s21_round(d, &result), 0);
  ck_assert(is_decimal_equal(result, expected));
}
END_TEST

START_TEST(add_test) {
  s21_decimal a, b, result, expected;

  s21_from_int_to_decimal(1, &a);
  s21_from_int_to_decimal(1, &b);
  ck_assert_int_eq(s21_add(a, b, NULL), 1);

  s21_from_int_to_decimal(100, &a);
  s21_from_int_to_decimal(50, &b);
  s21_from_int_to_decimal(150, &expected);
  ck_assert_int_eq(s21_add(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(-100, &a);
  s21_from_int_to_decimal(-50, &b);
  s21_from_int_to_decimal(-150, &expected);
  ck_assert_int_eq(s21_add(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(100, &a);
  s21_from_int_to_decimal(-50, &b);
  s21_from_int_to_decimal(50, &expected);
  ck_assert_int_eq(s21_add(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(-100, &a);
  s21_from_int_to_decimal(50, &b);
  s21_from_int_to_decimal(-50, &expected);
  ck_assert_int_eq(s21_add(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  a.bits[0] = a.bits[1] = a.bits[2] = UINT_MAX;
  a.bits[3] = 0;
  s21_from_int_to_decimal(1, &b);
  ck_assert_int_eq(s21_add(a, b, &result), 1);  // Positive overflow

  s21_negate(a, &a);
  s21_from_int_to_decimal(-1, &b);
  ck_assert_int_eq(s21_add(a, b, &result), 2);  // Negative overflow

  s21_from_int_to_decimal(10, &a);
  s21_from_int_to_decimal(-20, &b);
  s21_from_int_to_decimal(-10, &expected);
  ck_assert_int_eq(s21_add(a, b, &result), 0);
  ck_assert(s21_is_equal(result, expected));
}
END_TEST

START_TEST(sub_test) {
  s21_decimal a, b, result, expected;

  s21_from_int_to_decimal(100, &a);
  s21_from_int_to_decimal(30, &b);
  s21_from_int_to_decimal(70, &expected);
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(100, &a);
  s21_from_int_to_decimal(-30, &b);
  s21_from_int_to_decimal(130, &expected);
  ck_assert_int_eq(s21_sub(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));
}
END_TEST

START_TEST(mul_test) {
  s21_decimal a, b, result, expected;

  s21_from_int_to_decimal(1, &a);
  s21_from_int_to_decimal(1, &b);
  ck_assert_int_eq(s21_mul(a, b, NULL), 1);

  s21_from_float_to_decimal(12.5f, &a);
  s21_from_int_to_decimal(10, &b);
  s21_from_int_to_decimal(125, &expected);
  ck_assert_int_eq(s21_mul(a, b, &result), 0);
  // Используем правильную функцию для сравнения
  ck_assert(s21_is_equal(result, expected));

  s21_from_float_to_decimal(12.5f, &a);
  s21_from_int_to_decimal(-10, &b);
  s21_from_int_to_decimal(-125, &expected);
  ck_assert_int_eq(s21_mul(a, b, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  s21_from_int_to_decimal(12345, &a);
  s21_from_int_to_decimal(0, &b);
  s21_from_int_to_decimal(0, &expected);
  ck_assert_int_eq(s21_mul(a, b, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  a.bits[0] = a.bits[1] = a.bits[2] = UINT_MAX;
  a.bits[3] = 0;
  s21_from_int_to_decimal(2, &b);
  ck_assert_int_eq(s21_mul(a, b, &result), 1);

  s21_negate(a, &a);
  ck_assert_int_eq(s21_mul(a, b, &result), 2);

  s21_from_float_to_decimal(1e-15f, &a);
  s21_from_float_to_decimal(1e-15f, &b);
  s21_mul(a, b, &result);
  s21_from_int_to_decimal(0, &expected);
  ck_assert(s21_is_equal(result, expected));

  s21_decimal max_dec;
  max_dec.bits[0] = max_dec.bits[1] = max_dec.bits[2] = 0xFFFFFFFF;
  max_dec.bits[3] = 0;  // scale = 0

  s21_decimal ten_k;
  s21_from_int_to_decimal(10000, &ten_k);

  ck_assert_int_eq(s21_mul(max_dec, ten_k, &result),
                   1);  // Ожидаем ошибку "слишком большое число"

  s21_decimal large_val;
  s21_decimal multiplier;

  s21_from_float_to_decimal(7e28f, &large_val);

  s21_from_int_to_decimal(100, &multiplier);

  int error_code = s21_mul(large_val, multiplier, &result);
  ck_assert_int_eq(error_code, 1);

  s21_decimal two, point_three, value_1;

  max_dec.bits[0] = 0xFFFFFFFF;
  max_dec.bits[1] = 0xFFFFFFFF;
  max_dec.bits[2] = 0xFFFFFFFF;
  max_dec.bits[3] = 0;

  s21_from_int_to_decimal(2, &two);
  s21_div(max_dec, two, &value_1);  // value_1 = MAX_UINT96 / 2

  s21_from_int_to_decimal(3, &point_three);
  s21_set_scale(&point_three, 1);           // 0.3
  s21_add(value_1, point_three, &value_1);  // value_1 = (MAX_UINT96 / 2) + 0.3

  error_code = s21_mul(value_1, two, &result);

  ck_assert_int_eq(error_code, 1);
}
END_TEST

START_TEST(div_test) {
  s21_decimal a, b, result, expected;
  s21_from_int_to_decimal(1, &a);
  s21_from_int_to_decimal(1, &b);
  ck_assert_int_eq(s21_div(a, b, NULL), 1);

  s21_from_int_to_decimal(10, &a);
  s21_from_int_to_decimal(0, &b);
  ck_assert_int_eq(s21_div(a, b, &result), 3);

  s21_from_int_to_decimal(100, &a);
  s21_from_int_to_decimal(10, &b);
  s21_from_int_to_decimal(10, &expected);
  ck_assert_int_eq(s21_div(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  s21_from_int_to_decimal(-100, &a);
  s21_from_int_to_decimal(10, &b);
  s21_from_int_to_decimal(-10, &expected);
  ck_assert_int_eq(s21_div(a, b, &result), 0);
  ck_assert(is_decimal_equal(result, expected));

  a.bits[0] = a.bits[1] = a.bits[2] = UINT_MAX;
  a.bits[3] = 0;
  s21_from_float_to_decimal(0.5f, &b);
  ck_assert_int_eq(s21_div(a, b, &result), 1);

  s21_negate(a, &a);
  ck_assert_int_eq(s21_div(a, b, &result), 2);

  s21_from_int_to_decimal(1, &a);
  a.bits[3] = (28 << 16);
  s21_from_int_to_decimal(10, &b);
  ck_assert_int_eq(s21_div(a, b, &result), 2);

  s21_from_float_to_decimal(2.5f, &a);
  s21_from_int_to_decimal(1, &b);
  s21_from_float_to_decimal(2.5f, &expected);  // Ожидаемый результат - 2.5
  s21_div(a, b, &result);
  ck_assert(s21_is_equal(result, expected));

  s21_from_float_to_decimal(3.5f, &a);
  s21_from_int_to_decimal(1, &b);
  s21_from_float_to_decimal(3.5f, &expected);  // Ожидаемый результат - 3.5
  s21_div(a, b, &result);
  ck_assert(s21_is_equal(result, expected));

  s21_from_float_to_decimal(1.7f, &a);
  s21_from_int_to_decimal(1, &b);
  s21_from_float_to_decimal(1.7f, &expected);  // Ожидаемый результат - 1.7
  s21_div(a, b, &result);
  ck_assert(s21_is_equal(result, expected));

  s21_from_float_to_decimal(1.01f, &a);
  s21_from_int_to_decimal(2, &b);
  s21_from_float_to_decimal(0.505f,
                            &expected);  // Ожидаемый точный результат - 0.505
  s21_div(a, b, &result);
  ck_assert(s21_is_equal(result, expected));

  s21_from_float_to_decimal(1.01f, &a);
  s21_from_int_to_decimal(2, &b);
  s21_from_float_to_decimal(0.505f,
                            &expected);  // s21_div должна дать точный результат
  s21_div(a, b, &result);
  s21_round(result, &result);
  s21_from_int_to_decimal(1, &expected);  // Ожидаем 1 после округления
  ck_assert(s21_is_equal(result, expected));

  s21_from_float_to_decimal(1.01f, &a);
  s21_from_int_to_decimal(2, &b);

  s21_from_float_to_decimal(0.505f, &expected);

  ck_assert_int_eq(s21_div(a, b, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  s21_from_int_to_decimal(3, &a);
  s21_from_int_to_decimal(2, &b);
  s21_from_float_to_decimal(1.5f, &expected);

  ck_assert_int_eq(s21_div(a, b, &result), 0);
  ck_assert(s21_is_equal(result, expected));

  s21_decimal a2, b2, result2, expected2;
  s21_from_float_to_decimal(1.01f, &a2);
  s21_from_int_to_decimal(2, &b2);
  s21_from_float_to_decimal(0.505f, &expected2);

  ck_assert_int_eq(s21_div(a2, b2, &result2), 0);
  ck_assert(s21_is_equal(result2, expected2));
  a = s21_decimal_get_min();
  b = s21_decimal_get_min();
  ck_assert(s21_is_equal(a, b));
}
END_TEST

Suite *suite_converters(void) {
  Suite *s = suite_create("Converters");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, from_float_to_decimal_test);
  tcase_add_test(tc, from_int_to_decimal_test);
  tcase_add_test(tc, from_decimal_to_int_test);
  tcase_add_test(tc, from_decimal_to_float_test);
  suite_add_tcase(s, tc);
  return s;
}

Suite *suite_comparison(void) {
  Suite *s = suite_create("Comparison");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, comparison_operators_test);
  suite_add_tcase(s, tc);
  return s;
}

Suite *suite_other(void) {
  Suite *s = suite_create("Other Functions");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, truncate_test);
  tcase_add_test(tc, negate_test);
  tcase_add_test(tc, floor_test);
  tcase_add_test(tc, round_test);
  suite_add_tcase(s, tc);
  return s;
}

Suite *suite_arithmetic(void) {
  Suite *s = suite_create("Arithmetic");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, add_test);
  tcase_add_test(tc, sub_test);
  tcase_add_test(tc, mul_test);
  tcase_add_test(tc, div_test);
  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  int failed = 0;
  Suite *suites[] = {suite_converters(), suite_comparison(), suite_other(),
                     suite_arithmetic(), NULL};

  for (Suite **s = suites; *s != NULL; s++) {
    SRunner *sr = srunner_create(*s);
    srunner_run_all(sr, CK_NORMAL);
    failed += srunner_ntests_failed(sr);
    srunner_free(sr);
  }

  return (failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}