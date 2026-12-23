/**
 * @file process.c
 * @brief Обработка потока измерений + накопление Q для статистики
 */

#include "process.h"
#include "control.h"
#include "io.h"
#include "stats.h"
#include <stdio.h>

int process_stream(FILE *fp, double q0, int series_limit)
{
    double x;
    double q;
    int series = 0;
    int dir = 0;
    State state;
    int n = 0;

    /* Накопление выборки Q */
    double q_values[MAX_SAMPLES];

    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%lf", &x) == 1) {
        if (validate_x(x) == RC_RANGE) {
            fprintf(stderr,
                    "X = %.2f   Ошибка: X вне допустимого диапазона [%.1f; %.1f]\n",
                    x, X_MIN, X_MAX);
            continue;
        }

        q = convert_x_to_q(x);

        /* Сохраняем Q в массив (если есть место) */
        if (n < MAX_SAMPLES)
            q_values[n] = q;

        n++;

        state = check_series(q, q0, &series, &dir, series_limit);

        printf("X = %.2f   Q = %.2f   серия = %d   ", x, q, series);
        print_state(state);
        printf("\n");
    }

    if (ferror(fp)) {
        fprintf(stderr, "Ошибка при чтении потока данных\n");
    }

    /* Статистика по накопленной выборке Q */
    if (n > MAX_SAMPLES) {
        fprintf(stderr, "Предупреждение: обработано %d значений, в массив попало только %d\n",
                n, MAX_SAMPLES);
        print_stats(q_values, MAX_SAMPLES);
    } else {
        print_stats(q_values, n);
    }

    return n;
}

void run_file(const char *filename, double q0, int series_limit)
{
    FILE *fp;
    int n;

    printf("\nОбработка файла %s ...\n", filename);
    fp = open_source(filename);
    if (fp == NULL)
        return;

    n = process_stream(fp, q0, series_limit);

    if (fp != stdin)
        fclose(fp);

    print_summary(n);
}

void print_summary(int n)
{
    printf("------------------------------------------------------------\n");
    printf("Обработано значений: %d\n", n);
    if (n == 0)
        fprintf(stderr, "Предупреждение: файл не содержит корректных записей\n");
}
