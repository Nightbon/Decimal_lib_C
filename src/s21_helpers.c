#include "s21_helpers.h"

#include "s21_decimal.h"

s21_decimal s21_ten_pow(int pow) {
  static const s21_decimal ten_pows[39] = {
      [0] = {{{0x1, 0x0, 0x0, 0x0}}},
      [1] = {{{0xA, 0x0, 0x0, 0x0}}},
      [2] = {{{0x64, 0x0, 0x0, 0x0}}},
      [3] = {{{0x3E8, 0x0, 0x0, 0x0}}},
      [4] = {{{0x2710, 0x0, 0x0, 0x0}}},
      [5] = {{{0x186A0, 0x0, 0x0, 0x0}}},
      [6] = {{{0xF4240, 0x0, 0x0, 0x0}}},
      [7] = {{{0x989680, 0x0, 0x0, 0x0}}},
      [8] = {{{0x5F5E100, 0x0, 0x0, 0x0}}},
      [9] = {{{0x3B9ACA00, 0x0, 0x0, 0x0}}},
      [10] = {{{0x540BE400, 0x2, 0x0, 0x0}}},
      [11] = {{{0x4876E800, 0x17, 0x0, 0x0}}},
      [12] = {{{0xD4A51000, 0xE8, 0x0, 0x0}}},
      [13] = {{{0x4E72A000, 0x918, 0x0, 0x0}}},
      [14] = {{{0x107A4000, 0x5AF3, 0x0, 0x0}}},
      [15] = {{{0xA4C68000, 0x38D7E, 0x0, 0x0}}},
      [16] = {{{0x6FC10000, 0x2386F2, 0x0, 0x0}}},
      [17] = {{{0x5D8A0000, 0x1634578, 0x0, 0x0}}},
      [18] = {{{0xA7640000, 0xDE0B6B3, 0x0, 0x0}}},
      [19] = {{{0x89E80000, 0x8AC72304, 0x0, 0x0}}},
      [20] = {{{0x63100000, 0x6BC75E2D, 0x5, 0x0}}},
      [21] = {{{0xDEA00000, 0x35C9ADC5, 0x36, 0x0}}},
      [22] = {{{0xB2400000, 0x19E0C9BA, 0x21E, 0x0}}},
      [23] = {{{0xF6800000, 0x2C7E14A, 0x152D, 0x0}}},
      [24] = {{{0xA1000000, 0x1BCECCED, 0xD3C2, 0x0}}},
      [25] = {{{0x4A000000, 0x16140148, 0x84595, 0x0}}},
      [26] = {{{0xE4000000, 0xDCC80CD2, 0x52B7D2, 0x0}}},
      [27] = {{{0xE8000000, 0x9FD0803C, 0x33B2E3C, 0x0}}},
      [28] = {{{0x10000000, 0x3E250261, 0x204FCE5E, 0x0}}},
      [29] = {{{0xA0000000, 0x6D7217CA, 0x431E0FAE, 0x1}}},
      [30] = {{{0x40000000, 0x4674EDEA, 0x9F2C9CD0, 0xC}}},
      [31] = {{{0x80000000, 0xC0914B26, 0x37BE2022, 0x7E}}},
      [32] = {{{0x0, 0x85ACEF81, 0x2D6D415B, 0x4EE}}},
      [33] = {{{0x0, 0x38C15B0A, 0xC6448D93, 0x314D}}},
      [34] = {{{0x0, 0x378D8E64, 0xBEAD87C0, 0x1ED09}}},
      [35] = {{{0x0, 0x2B878FE8, 0x72C74D82, 0x134261}}},
      [36] = {{{0x0, 0xB34B9F10, 0x7BC90715, 0xC097CE}}},
      [37] = {{{0x0, 0xF436A0, 0xD5DA46D9, 0x785EE10}}},
      [38] = {{{0x0, 0x98A2240, 0x5A86C47A, 0x4B3B4CA8}}}};
  return ten_pows[pow];
}

int s21_get_scale(s21_decimal src) { return (src.bits[3] >> 16) & 0xFF; }

int s21_get_sign(s21_decimal src) { return (src.bits[3] >> 31) & 1; }

int s21_check_decimal(s21_decimal src) {
  return (src.bits[3] & 0xFFFF) != 0 || ((src.bits[3] >> 24) & 0x7F) != 0 ||
         s21_get_scale(src) > 28;
}

int is_zero_mantissa(s21_decimal src) {
  return (!(src.bits[0] & 0xFFFFFFFF) && !(src.bits[1] & 0xFFFFFFFF) &&
          !(src.bits[2] & 0xFFFFFFFF));
}

int s21_not_equal_sign(s21_decimal a, s21_decimal b) {
  return s21_get_sign(a) ^ s21_get_sign(b);
}

int s21_min_scale(s21_decimal a, s21_decimal b) {
  int a_scale = s21_get_scale(a);
  int b_scale = s21_get_scale(b);
  return a_scale < b_scale ? a_scale : b_scale;
}

int s21_max_scale(s21_decimal a, s21_decimal b) {
  int a_scale = s21_get_scale(a);
  int b_scale = s21_get_scale(b);
  return a_scale > b_scale ? a_scale : b_scale;
}

void s21_set_sign(s21_decimal *dst, int sign) {
  if (sign) {
    dst->bits[3] |= 0x80000000;
  } else {
    dst->bits[3] &= ~0x80000000;
  }
}

void s21_set_scale(s21_decimal *dst, int scale) {
  dst->bits[3] &= ~0x00FF0000;
  dst->bits[3] |= ((uint32_t)scale << 16) & 0x00FF0000;
}

int s21_is_zero(s21_decimal decimal) {
  return decimal.bits[0] == 0 && decimal.bits[1] == 0 && decimal.bits[2] == 0 &&
         decimal.bits[3] == 0;
}

s21_decimal s21_abs(s21_decimal value_1) {
  s21_decimal result = value_1;
  s21_set_sign(&result, 0);
  return result;
}

s21_decimal s21_decimal_get_zero(void) {
  s21_decimal result = {0};
  return result;
}

s21_decimal s21_decimal_get_min(void) {
  s21_decimal result = {{{0x1, 0x0, 0x0, 0x1C0000}}};
  return result;
}

s21_decimal s21_decimal_get_zerofive(void) {
  s21_decimal result = {{{0x5, 0x0, 0x0, 0x10000}}};
  return result;
}

s21_decimal s21_decimal_get_one(void) {
  s21_decimal result = {{{0x00000001, 0x00000000, 0x00000000, 0x0}}};
  return result;
}

s21_decimal s21_decimal_get_ten(void) {
  s21_decimal result = {{{0x0000000A, 0x00000000, 0x00000000, 0x0}}};
  return result;
}

void s21_set_inf(s21_decimal *dst) {
  for (int i = 0; i < 3; i++) {
    dst->bits[i] = 0xFFFFFFFF;
  }
  dst->bits[3] = 0;
}

s21_decimal s21_binary_xor(s21_decimal decimal1, s21_decimal decimal2) {
  s21_decimal result = {0};
  result.bits[0] = decimal1.bits[0] ^ decimal2.bits[0];
  result.bits[1] = decimal1.bits[1] ^ decimal2.bits[1];
  result.bits[2] = decimal1.bits[2] ^ decimal2.bits[2];
  result.bits[3] = decimal1.bits[3] ^ decimal2.bits[3];
  return result;
}

s21_decimal s21_binary_not(s21_decimal decimal) {
  s21_decimal result = {0};
  result.bits[0] = ~decimal.bits[0];
  result.bits[1] = ~decimal.bits[1];
  result.bits[2] = ~decimal.bits[2];
  result.bits[3] = ~decimal.bits[3];
  return result;
}

s21_decimal s21_binary_and(s21_decimal decimal1, s21_decimal decimal2) {
  s21_decimal result = {0};
  result.bits[0] = decimal1.bits[0] & decimal2.bits[0];
  result.bits[1] = decimal1.bits[1] & decimal2.bits[1];
  result.bits[2] = decimal1.bits[2] & decimal2.bits[2];
  result.bits[3] = decimal1.bits[3] & decimal2.bits[3];
  return result;
}

s21_decimal s21_shift_left_one(s21_decimal decimal) {
  s21_decimal result = {0};
  int b0 = decimal.bits[0] & (1U << 31);
  int b1 = decimal.bits[1] & (1U << 31);
  int b2 = decimal.bits[2] & (1U << 31);
  result.bits[0] = decimal.bits[0] << 1;
  result.bits[1] = decimal.bits[1] << 1;
  result.bits[2] = decimal.bits[2] << 1;
  result.bits[3] = decimal.bits[3] << 1;
  if (b0) result.bits[1] |= (1U << 0);
  if (b1) result.bits[2] |= (1U << 0);
  if (b2) result.bits[3] |= (1U << 0);
  return result;
}

s21_decimal s21_shift_right_one(s21_decimal decimal) {
  s21_decimal result = {0};
  int b3 = decimal.bits[3] & (1U << 0);
  int b2 = decimal.bits[2] & (1U << 0);
  int b1 = decimal.bits[1] & (1U << 0);

  result.bits[3] = decimal.internal.u_bits[3] >> 1;
  result.bits[2] = decimal.internal.u_bits[2] >> 1;
  result.bits[1] = decimal.internal.u_bits[1] >> 1;
  result.bits[0] = decimal.internal.u_bits[0] >> 1;
  if (b3) result.bits[2] |= (1U << 31);
  if (b2) result.bits[1] |= (1U << 31);
  if (b1) result.bits[0] |= (1U << 31);
  return result;
}

int s21_decimal_is_set_bit(s21_decimal decimal, int index) {
  return decimal.bits[index / 32] & (1U << index % 32);
}

int s21_binary_compare(s21_decimal a, s21_decimal b) {
  int result = 0;
  for (int i = 127 - 1; i >= 0 && !result; i--) {
    int b1 = (a.bits[i / 32] & (1U << i % 32));
    int b2 = (b.bits[i / 32] & (1U << i % 32));
    result = b1 && !b2 ? 1 : !b1 && b2 ? -1 : 0;
  }
  return result;
}

int s21_decimal_get_not_zero_bit(s21_decimal decimal) {
  int result = -1;
  for (int i = 127 - 1; i >= 0; i--) {
    if (s21_decimal_is_set_bit(decimal, i)) {
      result = i;
      break;
    }
  }
  return result;
}

s21_decimal s21_decimal_set_bit(s21_decimal decimal, int index) {
  decimal.bits[index / 32] = decimal.bits[index / 32] | (1U << index % 32);
  return decimal;
}

int div_by_10_pow(s21_decimal_internal *num, int scale) {
  int had_nonzero_remainder = 0;
  for (int i = 0; i < scale; i++) {
    uint32_t remainder = 0;
    for (int j = 2; j >= 0; j--) {
      uint64_t value = ((uint64_t)remainder << 32) | num->u_bits[j];
      num->u_bits[j] = (uint32_t)(value / 10);
      remainder = (uint32_t)(value % 10);
    }
    if (remainder != 0) {
      had_nonzero_remainder = (int)remainder;
    }
  }
  return had_nonzero_remainder;
}

int compare_mantissa(s21_decimal_internal a, s21_decimal_internal b) {
  int result = 0;
  for (int i = 2; i >= 0 && !result; i--) {
    if (a.u_bits[i] < b.u_bits[i]) {
      result = -1;
    } else if (a.u_bits[i] > b.u_bits[i]) {
      result = 1;
    }
  }
  return result;
}

int normalize_to_scale(s21_decimal_internal *num, int target_scale) {
  int scale_diff = num->scale - target_scale;
  int had_nonzero_remainder = (div_by_10_pow(num, scale_diff) > 0);
  num->scale = target_scale;
  return had_nonzero_remainder;
}

int add_one(s21_decimal *num) {
  uint32_t carry = 1;
  for (int i = 0; i < 3 && carry; i++) {
    uint64_t sum = (uint64_t)num->internal.u_bits[i] + carry;
    num->internal.u_bits[i] = (uint32_t)sum;
    carry = sum >> 32;
  }
  return carry;
}

s21_big_decimal s21_create_big(s21_decimal value_1) {
  s21_big_decimal result = {{value_1, {{{0}}}}};
  ;
  return result;
}

s21_big_decimal s21_shift_left_big(s21_big_decimal decimal, int shift) {
  s21_big_decimal result = decimal;
  while (shift > 0) {
    int b0 = s21_decimal_is_set_bit(result.decimals[0], 127 - 1);
    result.decimals[0] = s21_shift_left_one(result.decimals[0]);
    result.decimals[1] = s21_shift_left_one(result.decimals[1]);
    if (b0) {
      result.decimals[1] = s21_decimal_set_bit(result.decimals[1], 0);
    }
    --shift;
  }
  return result;
}

s21_big_decimal s21_add_bin(s21_big_decimal decimal1,
                            s21_big_decimal decimal2) {
  s21_big_decimal result = decimal1;
  s21_big_decimal tmp = decimal2;
  while (!s21_is_zero(tmp.decimals[0]) || !s21_is_zero(tmp.decimals[1])) {
    s21_big_decimal overflow_bits;
    overflow_bits.decimals[0] =
        s21_binary_and(result.decimals[0], tmp.decimals[0]);
    overflow_bits.decimals[1] =
        s21_binary_and(result.decimals[1], tmp.decimals[1]);
    overflow_bits = s21_shift_left_big(overflow_bits, 1);
    result.decimals[0] = s21_binary_xor(result.decimals[0], tmp.decimals[0]);
    result.decimals[1] = s21_binary_xor(result.decimals[1], tmp.decimals[1]);
    tmp = overflow_bits;
  }
  return result;
}

s21_big_decimal s21_mul_bin(s21_decimal decimal1, s21_decimal decimal2) {
  s21_big_decimal int256_result = s21_create_big(s21_decimal_get_zero());
  s21_big_decimal int256_tmp1 = s21_create_big(decimal1);
  int max_bit = s21_decimal_get_not_zero_bit(decimal2);
  for (int i = 0; i <= max_bit; i++) {
    if (s21_decimal_is_set_bit(decimal2, i) != 0) {
      int256_result = s21_add_bin(int256_result, int256_tmp1);
    }
    int256_tmp1 = s21_shift_left_big(int256_tmp1, 1);
  }
  return int256_result;
}

void s21_decimal_leveling(s21_decimal value_1, s21_decimal value_2,
                          s21_big_decimal *value_1l,
                          s21_big_decimal *value_2l) {
  int power1 = value_1.internal.scale;
  int power2 = value_2.internal.scale;
  s21_decimal tmp1 = value_1;
  s21_decimal tmp2 = value_2;
  tmp1.bits[3] = 0;
  tmp2.bits[3] = 0;
  if (power1 > power2) {
    *value_1l = s21_create_big(tmp1);
    *value_2l = s21_mul_bin(tmp2, s21_ten_pow(power1 - power2));
  } else if (power1 < power2) {
    *value_1l = s21_mul_bin(tmp1, s21_ten_pow(power2 - power1));
    *value_2l = s21_create_big(tmp2);
  } else {
    *value_1l = s21_create_big(tmp1);
    *value_2l = s21_create_big(tmp2);
  }
}

s21_big_decimal s21_sub_bin(s21_big_decimal decimal1,
                            s21_big_decimal decimal2) {
  s21_big_decimal result;
  decimal2.decimals[0] = s21_binary_not(decimal2.decimals[0]);
  decimal2.decimals[1] = s21_binary_not(decimal2.decimals[1]);
  s21_big_decimal one = s21_create_big(s21_decimal_get_one());
  decimal2 = s21_add_bin(decimal2, one);
  result = s21_add_bin(decimal1, decimal2);
  return result;
}

s21_big_decimal s21_mul_bin_big(s21_big_decimal decimal1,
                                s21_decimal decimal2) {
  s21_big_decimal int256_result = s21_create_big(s21_decimal_get_zero());
  s21_big_decimal int256_tmp1 = decimal1;
  int max_bit = s21_decimal_get_not_zero_bit(decimal2);
  for (int i = 0; i <= max_bit; i++) {
    if (s21_decimal_is_set_bit(decimal2, i) != 0) {
      int256_result = s21_add_bin(int256_result, int256_tmp1);
    }
    int256_tmp1 = s21_shift_left_big(int256_tmp1, 1);
  }
  return int256_result;
}

static int s21_get_highest_bit_big(s21_big_decimal val) {
  int highest_bit = s21_decimal_get_not_zero_bit(val.decimals[1]);
  if (highest_bit != -1) {
    return 127 + highest_bit;
  }
  return s21_decimal_get_not_zero_bit(val.decimals[0]);
}

static void s21_perform_division_loop(s21_big_decimal dividend,
                                      s21_big_decimal shifted_divisor,
                                      int shift, s21_big_decimal *quotient,
                                      s21_big_decimal *partial_remainder) {
  int need_subtraction = 1;

  while (shift >= 0) {
    if (need_subtraction) {
      *partial_remainder = s21_sub_bin(dividend, shifted_divisor);
    } else {
      *partial_remainder = s21_add_bin(dividend, shifted_divisor);
    }

    *quotient = s21_shift_left_big(*quotient, 1);

    if (!s21_decimal_is_set_bit(partial_remainder->decimals[1], 127 - 1)) {
      quotient->decimals[0] = s21_decimal_set_bit(quotient->decimals[0], 0);
    }

    dividend = s21_shift_left_big(*partial_remainder, 1);
    need_subtraction =
        !s21_decimal_is_set_bit(partial_remainder->decimals[1], 127 - 1);
    shift--;
  }
}

static void s21_adjust_final_remainder(s21_big_decimal *partial_remainder,
                                       s21_big_decimal shifted_divisor,
                                       int shift) {
  if (s21_decimal_is_set_bit(partial_remainder->decimals[1], 127 - 1)) {
    *partial_remainder = s21_add_bin(*partial_remainder, shifted_divisor);
  }

  while (shift > 0) {
    int lsb_high = s21_decimal_is_set_bit(partial_remainder->decimals[1], 0);
    partial_remainder->decimals[0] =
        s21_shift_right_one(partial_remainder->decimals[0]);
    partial_remainder->decimals[1] =
        s21_shift_right_one(partial_remainder->decimals[1]);

    if (lsb_high) {
      partial_remainder->decimals[0] =
          s21_decimal_set_bit(partial_remainder->decimals[0], 127 - 1);
    }
    shift--;
  }
}

s21_big_decimal s21_div_bin(s21_big_decimal decimal1, s21_big_decimal decimal2,
                            s21_big_decimal *remainder) {
  s21_big_decimal quotient = s21_create_big(s21_decimal_get_zero());
  s21_big_decimal partial_remainder = s21_create_big(s21_decimal_get_zero());

  if (!s21_is_zero(decimal1.decimals[0]) ||
      !s21_is_zero(decimal1.decimals[1])) {
    int compare =
        s21_binary_compare(decimal1.decimals[1], decimal2.decimals[1]);
    if (compare == 0) {
      compare = s21_binary_compare(decimal1.decimals[0], decimal2.decimals[0]);
    }

    if (compare == -1) {
      partial_remainder = decimal1;
    } else {
      int left1 = s21_get_highest_bit_big(decimal1);
      int left2 = s21_get_highest_bit_big(decimal2);
      int shift = left1 - left2;

      s21_big_decimal shifted_divisor = s21_shift_left_big(decimal2, shift);

      s21_perform_division_loop(decimal1, shifted_divisor, shift, &quotient,
                                &partial_remainder);

      s21_adjust_final_remainder(&partial_remainder, shifted_divisor, shift);
    }
  }

  if (remainder != NULL) {
    *remainder = partial_remainder;
  }

  return quotient;
}

s21_decimal s21_round_banking(s21_decimal integral, s21_decimal fractional) {
  s21_decimal zerofive = s21_decimal_get_zerofive();
  s21_decimal result = integral;
  int need_increment = 0;

  if (s21_is_greater(fractional, zerofive)) {
    need_increment = 1;
  } else if (s21_is_equal(fractional, zerofive)) {
    need_increment = (integral.internal.mantissa_low & 1) == 1;
  }

  if (need_increment) {
    s21_decimal tmp = s21_decimal_get_one();
    while (!s21_is_zero(tmp)) {
      s21_decimal overflow_bits = s21_binary_and(result, tmp);
      overflow_bits = s21_shift_left_one(overflow_bits);
      result = s21_binary_xor(result, tmp);
      tmp = overflow_bits;
    }
  }
  return result;
}

int s21_div_calc_fractional(s21_big_decimal *res, s21_big_decimal value_2l,
                            s21_big_decimal *remainder) {
  int power = 0;
  s21_big_decimal number = *res;
  s21_big_decimal tmp;
  s21_big_decimal tmp_remainder = *remainder;

  while ((!s21_is_zero((*remainder).decimals[0]) ||
          !s21_is_zero((*remainder).decimals[1])) &&
         power < 28) {
    s21_big_decimal number_stored = number;
    s21_big_decimal remainder_stored = tmp_remainder;

    number = s21_mul_bin_big(number, s21_decimal_get_ten());
    tmp_remainder = s21_mul_bin_big(tmp_remainder, s21_decimal_get_ten());
    tmp = s21_div_bin(tmp_remainder, value_2l, &tmp_remainder);
    number = s21_add_bin(number, tmp);

    if (number.decimals[0].internal.unused1 ||
        number.decimals[0].internal.unused2 ||
        number.decimals[0].internal.scale > 28) {
      number = number_stored;
      tmp_remainder = remainder_stored;
      break;
    }
    ++power;
  }
  *res = number;
  *remainder = tmp_remainder;
  return power;
}

int s21_get_shift_big(s21_big_decimal value) {
  int cnt = 0;
  if (!(s21_is_zero(value.decimals[0]) && s21_is_zero(value.decimals[1]))) {
    s21_big_decimal max = {
        {{{{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}}}, {{{0}}}}};
    s21_big_decimal quotient = s21_div_bin(value, max, NULL);
    while (1) {
      int compare = s21_binary_compare(quotient.decimals[0], s21_ten_pow(cnt));
      if (compare == -1 || compare == 0) {
        break;
      }
      ++cnt;
    }
    s21_big_decimal tmp =
        s21_div_bin(value, s21_create_big(s21_ten_pow(cnt)), NULL);
    if (!s21_is_zero(tmp.decimals[1]) || tmp.decimals[0].bits[3] != 0) {
      ++cnt;
    }
  }
  return cnt;
}

int s21_add_absolute(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  int code = 0;
  s21_big_decimal value_1l, value_2l;
  int max_power = s21_max_scale(value_1, value_2);

  s21_decimal_leveling(value_1, value_2, &value_1l, &value_2l);

  s21_big_decimal res = s21_add_bin(value_1l, value_2l);

  code = s21_process_big_decimal_result(res, max_power, result);

  return code;
}

int s21_sub_absolute(s21_decimal value_1, s21_decimal value_2,
                     s21_decimal *result) {
  s21_big_decimal value_1l, value_2l;
  int max_power = s21_max_scale(value_1, value_2);

  s21_decimal_leveling(value_1, value_2, &value_1l, &value_2l);

  s21_big_decimal res = s21_sub_bin(value_1l, value_2l);

  return s21_process_big_decimal_result(res, max_power, result);
}

int s21_process_big_decimal_result(s21_big_decimal res, int max_power,
                                   s21_decimal *result) {
  int shift = s21_get_shift_big(res);
  int res_power = max_power - shift;
  if (res_power < 0) {
    s21_set_inf(result);
    return 1;
  }

  int code = 0;
  while (shift > 28) {
    res = s21_div_bin(res, s21_create_big(s21_decimal_get_ten()), NULL);
    shift--;
  }
  s21_big_decimal remainder = s21_create_big(s21_decimal_get_zero());
  s21_big_decimal powerten = s21_create_big(s21_ten_pow(shift));
  res = s21_div_bin(res, powerten, &remainder);
  remainder.decimals[0].internal.scale = shift;
  res.decimals[0] = s21_round_banking(res.decimals[0], remainder.decimals[0]);
  res.decimals[0].internal.scale = res_power;

  if (!s21_is_zero(res.decimals[1]) || res.decimals[0].internal.unused1 ||
      res.decimals[0].internal.unused2 || res.decimals[0].internal.scale > 28) {
    s21_set_inf(result);
    code = 1;
  } else {
    *result = res.decimals[0];
  }
  return code;
}

void apply_exponent(s21_decimal *dst, int exponent) {
  int scale_adjust = exponent - 6;

  if (scale_adjust > 0) {
    s21_mul(*dst, s21_ten_pow(scale_adjust), dst);
  } else if (scale_adjust < 0) {
    int power = -scale_adjust;

    if (power > 28) {
      s21_div(*dst, s21_ten_pow(28), dst);
      power -= 28;
    }
    s21_div(*dst, s21_ten_pow(power), dst);
  }
}

void convert_mantissa_to_decimal(const char *mantissa_str, s21_decimal *dst) {
  static const s21_decimal DIGITS[10] = {
      {{{0x0, 0x0, 0x0, 0x0}}}, {{{0x1, 0x0, 0x0, 0x0}}},
      {{{0x2, 0x0, 0x0, 0x0}}}, {{{0x3, 0x0, 0x0, 0x0}}},
      {{{0x4, 0x0, 0x0, 0x0}}}, {{{0x5, 0x0, 0x0, 0x0}}},
      {{{0x6, 0x0, 0x0, 0x0}}}, {{{0x7, 0x0, 0x0, 0x0}}},
      {{{0x8, 0x0, 0x0, 0x0}}}, {{{0x9, 0x0, 0x0, 0x0}}}};

  *dst = s21_decimal_get_zero();
  int digit_position = 6;

  for (const char *ptr = mantissa_str; *ptr; ptr++) {
    if (*ptr == '.') continue;
    if (*ptr >= '0' && *ptr <= '9') {
      s21_decimal temp;
      int digit = *ptr - '0';

      s21_mul(DIGITS[digit], s21_ten_pow(digit_position), &temp);
      s21_add(*dst, temp, dst);
      digit_position--;
    }
  }
}

void parse_float_scientific(float src, char *mantissa_str, int *exponent) {
  sprintf(mantissa_str, "%.6E", src);

  char *exponent_ptr = strchr(mantissa_str, 'E');
  if (exponent_ptr) {
    *exponent = atoi(exponent_ptr + 1);
    *exponent_ptr = '\0';
  }

  if (*exponent <= -23) {
    int precision = *exponent + 28;
    if (precision < 0) precision = 0;

    sprintf(mantissa_str, "%.*E", precision, src);
    exponent_ptr = strchr(mantissa_str, 'E');
    if (exponent_ptr) {
      *exponent = atoi(exponent_ptr + 1);
      *exponent_ptr = '\0';
    }
  }
}

int handle_special_float_cases(float src, s21_decimal *dst) {
  int handled = 1;

  if (src == 0.0f) {
    *dst = s21_decimal_get_zero();
    if (signbit(src)) {
      s21_set_sign(dst, 1);
    }
  } else if (isinf(src) || isnan(src) || fabsf(src) > S21_DECIMAL_MAX_FLT) {
    s21_set_inf(dst);
    if (signbit(src)) {
      s21_set_sign(dst, 1);
    }
  } else if (fabsf(src) < S21_DECIMAL_MIN_FLT) {
    *dst = s21_decimal_get_zero();
  } else {
    handled = 0;
  }

  return handled;
}
