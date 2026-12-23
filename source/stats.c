/**
 * @file stats.c
 * @brief Расчёт статистик по выборке Q
 */

#include "stats.h"
#include <stdio.h>
#include <math.h>

double calc_mean(const double *q, int n)
{
    double sum = 0.0;
    int i;

    if (n <= 0)
        return 0.0;

    for (i = 0; i < n; i++)
        sum += q[i];

    return sum / n;
}

double calc_mad(const double *q, int n, double mean)
{
    double sum = 0.0;
    int i;

    if (n <= 0)
        return 0.0;

    for (i = 0; i < n; i++) {
        double d = q[i] - mean;
        if (d < 0)
            d = -d;
        sum += d;
    }

    return sum / n;
}

double calc_variance(const double *q, int n, double mean)
{
    double sum = 0.0;
    int i;

    if (n <= 0)
        return 0.0;

    for (i = 0; i < n; i++) {
        double d = q[i] - mean;
        sum += d * d;
    }

    return sum / n;
}

int count_in_range(const double *q, int n, double low, double high)
{
    int cnt = 0;
    int i;

    for (i = 0; i < n; i++) {
        if (q[i] >= low && q[i] <= high)
            cnt++;
    }

    return cnt;
}

void print_stats(const double *q, int n)
{
    double mean, mad, var, std;
    double low, high;
    int in_range;

    if (n <= 0) {
        printf("--- Статистика по Q ---\n");
        printf("Недостаточно данных для расчёта статистики.\n");
        return;
    }

    mean = calc_mean(q, n);
    mad  = calc_mad(q, n, mean);
    var  = calc_variance(q, n, mean);
    std  = sqrt(var);
    low  = mean - std;
    high = mean + std;
    in_range = count_in_range(q, n, low, high);

    printf("--- Статистика по Q ---\n");
    printf("Среднее:                      %.4f\n", mean);
    printf("Среднее абсолютное отклонение: %.4f\n", mad);
    printf("Дисперсия:                    %.4f\n", var);
    printf("СКО (std):                    %.4f\n", std);
    printf("Диапазон [mean-std, mean+std]: [%.4f, %.4f]\n", low, high);
    printf("Число значений в диапазоне:   %d из %d\n", in_range, n);
}
