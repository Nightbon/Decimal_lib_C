#ifndef HELPERS_H
#define HELPERS_H

#include "s21_decimal.h"


typedef struct s21_big_decimal {
  s21_decimal decimals[2];
} s21_big_decimal;


// --- Getters ---
int s21_get_scale(s21_decimal src); 
int s21_get_sign(s21_decimal src);

// --- Setters ---
void s21_set_sign(s21_decimal *dst, int sign);
void s21_set_scale(s21_decimal *dst, int scale);

// --- Валидаторы ---
int s21_check_decimal(s21_decimal src);
int is_zero_mantissa(s21_decimal src);
int s21_is_zero(s21_decimal decimal);


// --- Бинарная логика -----
s21_decimal s21_binary_xor(s21_decimal decimal1, s21_decimal decimal2);
s21_decimal s21_binary_not(s21_decimal decimal);
s21_decimal s21_binary_and(s21_decimal decimal1, s21_decimal decimal2);

// ---- Сдвиги  ------
s21_decimal s21_shift_left_one(s21_decimal decimal);
s21_decimal s21_shift_right_one(s21_decimal decimal);

// --- Доступ к битам ---
int s21_decimal_is_set_bit(s21_decimal decimal, int index);
s21_decimal s21_decimal_set_bit(s21_decimal decimal, int index);
int s21_decimal_get_not_zero_bit(s21_decimal decimal);

// --- Константы и поиск ---
s21_decimal s21_ten_pow(int pow);
s21_decimal s21_decimal_get_zero(void);
s21_decimal s21_decimal_get_min(void); // Наименьшее ненулевое значение
s21_decimal s21_decimal_get_zerofive(void); // 0.5
s21_decimal s21_decimal_get_one(void);
s21_decimal s21_decimal_get_ten(void);
void s21_set_inf(s21_decimal *dst);
s21_decimal s21_abs(s21_decimal value_1);

// --- Сравнение ---
int s21_binary_compare(s21_decimal a, s21_decimal b);
int compare_mantissa(s21_decimal_internal a, s21_decimal_internal b);
int s21_not_equal_sign(s21_decimal a, s21_decimal b);
int s21_min_scale(s21_decimal a, s21_decimal b);
int s21_max_scale(s21_decimal a, s21_decimal b);

// --- Арифметика ---
int div_by_10_pow(s21_decimal_internal *num, int scale);
int normalize_to_scale(s21_decimal_internal *num, int target_scale);
int add_one(s21_decimal *num);
s21_decimal s21_round_banking(s21_decimal integral, s21_decimal fractional);

// --- Функции для s21_add/sub ---
int s21_add_absolute(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub_absolute(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

// --- Создание и базовые манипуляции ---
s21_big_decimal s21_create_big(s21_decimal value_1);
s21_big_decimal s21_shift_left_big(s21_big_decimal decimal, int shift);
int s21_get_shift_big(s21_big_decimal value); // Определяет необходимый сдвиг для нормализации


// --- Бинарная арифметика для s21_big_decimal ---
s21_big_decimal s21_add_bin(s21_big_decimal decimal1, s21_big_decimal decimal2);
s21_big_decimal s21_sub_bin(s21_big_decimal decimal1, s21_big_decimal decimal2);
s21_big_decimal s21_mul_bin(s21_decimal decimal1, s21_decimal decimal2);
s21_big_decimal s21_mul_bin_big(s21_big_decimal decimal1, s21_decimal decimal2);
s21_big_decimal s21_div_bin(s21_big_decimal decimal1, s21_big_decimal decimal2,
                            s21_big_decimal *remainder);
                            

// --- Нормализация и приведение к общей степени ---
void s21_decimal_leveling(s21_decimal value_1, s21_decimal value_2,
                          s21_big_decimal *value_1l,
                          s21_big_decimal *value_2l);
                          
// --- Обработка дробной части при делении ---
int s21_div_calc_fractional(s21_big_decimal *res, s21_big_decimal value_2l,
                            s21_big_decimal *remainder);
                            
// --- Обработка и конвертация результата из big_decimal в decimal ---
int s21_process_big_decimal_result(s21_big_decimal res, int max_power,
                                   s21_decimal *result);


// --- Для s21_from_floqt_to_decima; ----
#define S21_DECIMAL_MAX_FLT 7.922816E28f
#define S21_DECIMAL_MIN_FLT 1e-28f

void apply_exponent(s21_decimal *dst, int exponent);
void convert_mantissa_to_decimal(const char *mantissa_str, s21_decimal *dst);
void parse_float_scientific(float src, char *mantissa_str, int *exponent);
int handle_special_float_cases(float src, s21_decimal *dst);



#endif // HELPERS_H