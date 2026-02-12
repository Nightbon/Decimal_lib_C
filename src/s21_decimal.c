#include "s21_helpers.h"

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  if (!dst) {
    return 1;
  }

  if (handle_special_float_cases(src, dst)) {
    return (fabsf(src) < S21_DECIMAL_MIN_FLT && src != 0.0f) || isinf(src) ||
           isnan(src) || fabsf(src) > S21_DECIMAL_MAX_FLT;
  }

  char mantissa_str[64] = {0};
  int exponent = 0;
  parse_float_scientific(fabsf(src), mantissa_str, &exponent);

  s21_decimal result;
  convert_mantissa_to_decimal(mantissa_str, &result);

  apply_exponent(&result, exponent);

  if (signbit(src)) {
    s21_set_sign(&result, 1);
  }

  *dst = result;
  return 0;
}

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  if (!dst) return 1;
  for (int i = 0; i < 4; i++) dst->internal.u_bits[i] = 0;
  if (src < 0) {
    src = -src;
    s21_set_sign(dst, 1);
  }
  dst->internal.mantissa_low = src;
  return 0;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  if (!dst || s21_check_decimal(src)) return 1;

  s21_decimal temp = {0};
  s21_truncate(src, &temp);
  int code = 1;

  if (temp.internal.mantissa_high == 0 && temp.internal.mantissa_mid == 0) {
    uint32_t abs_value = temp.internal.mantissa_low;

    if (s21_get_sign(temp)) {
      if (abs_value == (uint32_t)INT_MAX + 1) {
        *dst = INT_MIN;
        code = 0;
      } else if (abs_value <= INT_MAX) {
        *dst = -(int)abs_value;
        code = 0;
      }
    } else {
      if (abs_value <= INT_MAX) {
        *dst = (int)abs_value;
        code = 0;
      }
    }
  }

  return code;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  if (!dst || s21_check_decimal(src)) return 1;

  if (is_zero_mantissa(src)) {
    *dst = s21_get_sign(src) ? -0.0f : 0.0f;
    return 0;
  }
  double tmp = 0.0;
  int sign = s21_get_sign(src);
  int power = src.internal.scale;

  for (int i = 0; i < 96; i++) {
    int word_index = i / 32;
    int bit_index = i % 32;
    if (src.internal.u_bits[word_index] & (1u << bit_index)) {
      tmp += pow(2.0, i);
    }
  }

  double powerten = pow(10.0, power);
  tmp /= powerten;

  if (sign) {
    tmp = -tmp;
  }
  *dst = (float)tmp;
  return 0;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  if (!result || s21_check_decimal(value)) return 1;

  *result = value;
  div_by_10_pow(&result->internal, result->internal.scale);
  result->internal.scale = 0;
  return 0;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  if (!result) return 1;
  *result = value;
  s21_set_sign(result, !s21_get_sign(value));
  int res = 0;
  if (s21_check_decimal(value)) {
    res = 1;
  }
  return res;
}

int s21_is_equal(s21_decimal a, s21_decimal b) {
  if (s21_check_decimal(a) || s21_check_decimal(b)) {
    return 1;
  }

  if (is_zero_mantissa(a) && is_zero_mantissa(b)) return 1;

  if (s21_not_equal_sign(a, b)) return 0;

  int min_scale = s21_min_scale(a, b);

  s21_decimal_internal a_norm = a.internal;
  s21_decimal_internal b_norm = b.internal;

  int a_has_remainder = normalize_to_scale(&a_norm, min_scale);
  int b_has_remainder = normalize_to_scale(&b_norm, min_scale);
  int code = 1;

  if (!a_has_remainder && !b_has_remainder) {
    code = compare_mantissa(a_norm, b_norm);
  }
  return (code == 0);
}

int s21_is_less(s21_decimal a, s21_decimal b) {
  if (s21_is_equal(a, b)) return 0;

  if (s21_get_sign(a) != s21_get_sign(b)) {
    return s21_get_sign(a);
  }
  int min_scale = (a.internal.scale < b.internal.scale) ? a.internal.scale
                                                        : b.internal.scale;

  s21_decimal_internal a_norm = a.internal;
  s21_decimal_internal b_norm = b.internal;

  int a_has_remainder = normalize_to_scale(&a_norm, min_scale);
  int b_has_remainder = normalize_to_scale(&b_norm, min_scale);

  int code = compare_mantissa(a_norm, b_norm);

  if (!code) {
    code = a_has_remainder < b_has_remainder ? -1 : 1;
  }

  if (s21_get_sign(a)) {
    code = -code;
  }
  return (code == -1);
}

int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  return s21_is_less(a, b) || s21_is_equal(a, b);
}

int s21_is_greater(s21_decimal a, s21_decimal b) {
  return !s21_is_less_or_equal(a, b);
}

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  return !s21_is_less(a, b);
}

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  return !s21_is_equal(a, b);
}

int s21_floor(s21_decimal value, s21_decimal *result) {
  if (!result || s21_check_decimal(value)) return 1;

  *result = value;
  if (s21_get_scale(value)) {
    s21_truncate(value, result);
  }
  int code = 0;

  if (s21_get_sign(value) && !s21_is_equal(value, *result)) {
    code = add_one(result);
  }
  return code;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  if (!result || s21_check_decimal(value)) return 1;

  if (s21_get_scale(value) == 0) {
    *result = value;
    return 0;
  }

  s21_decimal value_cp = value;
  int has_remainder_beyond = 0;
  int scale = s21_get_scale(value_cp);

  if (scale > 1) {
    has_remainder_beyond = (div_by_10_pow(&value_cp.internal, scale - 1) != 0);
    s21_set_scale(&value_cp, 1);
  }

  uint32_t remainder = div_by_10_pow(&value_cp.internal, 1);
  s21_set_scale(&value_cp, 0);

  int is_odd = value_cp.internal.mantissa_low & 1;

  int need_round_up =
      (remainder > 5) || (remainder == 5 && (has_remainder_beyond || is_odd));
  *result = value_cp;
  int code = 0;
  if (need_round_up) {
    code = add_one(result);
  }
  return code;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  if (s21_check_decimal(value_1) || s21_check_decimal(value_2) || !result) {
    return 1;
  }

  if (s21_is_equal(value_2, s21_decimal_get_zero())) {
    s21_set_inf(result);
    return 3;
  }

  *result = s21_decimal_get_zero();
  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  s21_big_decimal value_1l, value_2l;

  s21_decimal_leveling(value_1, value_2, &value_1l, &value_2l);
  s21_big_decimal remainder = s21_create_big(s21_decimal_get_zero());
  s21_big_decimal res = s21_div_bin(value_1l, value_2l, &remainder);
  if (res.decimals[0].bits[3] != 0 || !s21_is_zero(res.decimals[1])) {
    s21_set_inf(result);
    return (sign1 != sign2) ? 2 : 1;
  }
  int code = 0;

  s21_big_decimal tmp_res = s21_create_big(s21_decimal_get_zero());
  int power1 = s21_div_calc_fractional(&res, value_2l, &remainder);
  int power2 = s21_div_calc_fractional(&tmp_res, value_2l, &remainder);

  tmp_res.decimals[0].internal.scale = power2;

  if (s21_is_equal(tmp_res.decimals[0], s21_decimal_get_zerofive()) &&
      (!s21_is_zero(remainder.decimals[0]) ||
       !s21_is_zero(remainder.decimals[1]))) {
    s21_add(tmp_res.decimals[0], s21_decimal_get_min(), &tmp_res.decimals[0]);
  }

  res.decimals[0] = s21_round_banking(res.decimals[0], tmp_res.decimals[0]);
  res.decimals[0].internal.scale = power1;

  if (!s21_is_zero(res.decimals[1]) || s21_check_decimal(res.decimals[0])) {
    code = 1;
    s21_set_inf(result);
  } else {
    *result = res.decimals[0];
  }

  int final_scale = s21_get_scale(*result);
  if (final_scale < 0) final_scale = 0;
  if (final_scale > 28) final_scale = 28;
  s21_set_scale(result, final_scale);
  if (sign1 != sign2) s21_set_sign(result, 1);
  if (s21_get_sign(*result) && code == 1) code = 2;
  if (code == 0 && s21_is_not_equal(value_1, s21_decimal_get_zero()) &&
      s21_is_equal(*result, s21_decimal_get_zero())) {
    code = 2;
  }
  return code;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int code = 0;
  if (s21_check_decimal(value_1) || s21_check_decimal(value_2) || !result) {
    return 1;
  }

  *result = s21_decimal_get_zero();
  s21_decimal res = s21_decimal_get_zero();
  int sign1 = s21_get_sign(value_1);
  int sign2 = s21_get_sign(value_2);
  if (sign1) value_1 = s21_abs(value_1);
  if (sign2) value_2 = s21_abs(value_2);
  s21_decimal a = value_1;
  s21_decimal b = value_2;
  int power1 = a.internal.scale;
  int power2 = b.internal.scale;

  a.bits[3] = 0;
  b.bits[3] = 0;

  s21_big_decimal res_mul = s21_mul_bin(a, b);

  int shift = s21_get_shift_big(res_mul);

  int res_power = power1 + power2 - shift;
  if (res_power < 0) {
    code = 1;
    s21_set_inf(&res);
  } else {
    while (shift > 28) {
      res_mul =
          s21_div_bin(res_mul, s21_create_big(s21_decimal_get_ten()), NULL);
      --shift;
    }

    if (res_power > 28) {
      s21_big_decimal tmp = res_mul;
      int tmp_power = res_power;
      while (tmp_power > 28) {
        tmp = s21_div_bin(tmp, s21_create_big(s21_decimal_get_ten()), NULL);
        --tmp_power;
      }
      shift = res_power - tmp_power + shift;
      res_power = tmp_power;
    }
    s21_big_decimal remainder = s21_create_big(s21_decimal_get_zero());
    s21_big_decimal powerten = s21_create_big(s21_ten_pow(shift));

    res_mul = s21_div_bin(res_mul, powerten, &remainder);

    remainder.decimals[0].internal.scale = shift;

    res_mul.decimals[0] =
        s21_round_banking(res_mul.decimals[0], remainder.decimals[0]);

    res_mul.decimals[0].internal.scale = res_power;

    if (!s21_is_zero(res_mul.decimals[1]) ||
        s21_check_decimal(res_mul.decimals[0])) {
      code = 1;
      s21_set_inf(&res);
    } else {
      res = res_mul.decimals[0];
    }
  }
  if (sign1 ^ sign2) s21_negate(res, &res);
  if (code == 1) {
    if (s21_get_sign(res)) {
      code = 2;
    }
  }

  if (code == 0 && s21_is_not_equal(value_1, s21_decimal_get_zero()) &&
      s21_is_not_equal(value_2, s21_decimal_get_zero()) &&
      s21_is_equal(res, s21_decimal_get_zero())) {
    code = 2;
  }
  *result = res;

  return code;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  s21_decimal negated_value_2;
  s21_negate(value_2, &negated_value_2);
  return s21_add(value_1, negated_value_2, result);
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int code = 0;

  if (s21_check_decimal(value_1) || s21_check_decimal(value_2) ||
      result == NULL) {
    return 1;
  }

  *result = s21_decimal_get_zero();
  s21_decimal res = s21_decimal_get_zero();

  if (s21_get_sign(value_1) == s21_get_sign(value_2)) {
    code = s21_add_absolute(value_1, value_2, &res);
    s21_set_sign(&res, s21_get_sign(value_1));
  } else {
    if (s21_is_greater_or_equal(s21_abs(value_1), s21_abs(value_2))) {
      code = s21_sub_absolute(value_1, value_2, &res);
      s21_set_sign(&res, s21_get_sign(value_1));
    } else {
      code = s21_sub_absolute(value_2, value_1, &res);
      s21_set_sign(&res, s21_get_sign(value_2));
    }
  }

  if (s21_get_sign(res) && code == 1) {
    code = 2;
  }
  *result = res;
  return code;
}