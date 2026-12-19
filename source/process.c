/**
 * @file process.c
 * @brief Реализация обработки потока измерений
 */

#include "process.h"
#include "control.h"
#include "io.h"
#include <stdio.h>

/**
 * @brief Обрабатывает поток данных (файл или stdin).
 */
int process_stream(FILE *fp, double q0, int series_limit)
{
    double x;
    double q;
    int series = 0;
    int dir = 0;
    State state;
    int n = 0;

    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%lf", &x) == 1) {
        if (validate_x(x) == RC_RANGE) {
            fprintf(stderr,
                    "X = %.2f   Ошибка: X вне допустимого диапазона [%.1f; %.1f]\n",
                    x, X_MIN, X_MAX);
            continue;
        }

        q = convert_x_to_q(x);
        n++;

        state = check_series(q, q0, &series, &dir, series_limit);

        printf("X = %.2f   Q = %.2f   серия = %d   ", x, q, series);
        print_state(state);
        printf("\n");
    }

    if (ferror(fp)) {
        fprintf(stderr, "Ошибка при чтении потока данных\n");
    }

    return n;
}

/**
 * @brief Открывает файл, обрабатывает его и выводит итог.
 */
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

/**
 * @brief Выводит количество обработанных значений и предупреждение при n == 0.
 */
void print_summary(int n)
{
    printf("------------------------------------------------------------\n");
    printf("Обработано значений: %d\n", n);
    if (n == 0)
        fprintf(stderr, "Предупреждение: файл не содержит корректных записей\n");
}
