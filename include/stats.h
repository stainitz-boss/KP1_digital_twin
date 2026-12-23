/**
 * @file stats.h
 * @brief Статистические характеристики по выборке Q (вариант A20)
 */

#ifndef STATS_H
#define STATS_H

#define MAX_SAMPLES 10000

/**
 * @brief Считает среднее арифметическое.
 */
double calc_mean(const double *q, int n);

/**
 * @brief Считает среднее абсолютное отклонение.
 */
double calc_mad(const double *q, int n, double mean);

/**
 * @brief Считает дисперсию (деление на n).
 */
double calc_variance(const double *q, int n, double mean);

/**
 * @brief Считает число значений в диапазоне [low, high].
 */
int count_in_range(const double *q, int n, double low, double high);

/**
 * @brief Выводит все статистики по массиву Q.
 */
void print_stats(const double *q, int n);

#endif /* STATS_H */
