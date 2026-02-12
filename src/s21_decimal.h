#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

typedef union {
  uint32_t u_bits[4];
  struct {
    uint32_t mantissa_low;  // bits[0]
    uint32_t mantissa_mid;  // bits[1]
    uint32_t mantissa_high; // bits[2]
    union {
      uint32_t flags; // Весь bits[3]
      struct {
        uint32_t unused1 : 16;
        uint32_t scale : 8;
        uint32_t unused2 : 7;
        uint32_t sign : 1;
      };
    };
  };
} s21_decimal_internal;

typedef union {
  struct {
    int bits[4];
  };
  s21_decimal_internal internal;
} s21_decimal;

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);
int s21_is_equal(s21_decimal a, s21_decimal b);
int s21_is_less(s21_decimal a, s21_decimal b);
int s21_is_less_or_equal(s21_decimal a, s21_decimal b);
int s21_is_greater(s21_decimal a, s21_decimal b);
int s21_is_greater_or_equal(s21_decimal a, s21_decimal b);
int s21_is_not_equal(s21_decimal a, s21_decimal b);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);
int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_add(s21_decimal a, s21_decimal b, s21_decimal *result);
int s21_sub(s21_decimal a, s21_decimal b, s21_decimal *result);
int s21_mul(s21_decimal a, s21_decimal b, s21_decimal *result);
int s21_div(s21_decimal a, s21_decimal b, s21_decimal *result);
//void print_s21_decimal(s21_decimal num);

#endif // S21_DECIMAL_H