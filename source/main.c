/**
 * @file main.c
 * @brief Главный модуль: меню, настройки и цикл обработки измерений
 *
 * Курсовой проект: Цифровой двойник электродвигателя (Вариант A20)
 * Автор: Гусев Данил БИЦТ-261
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>

#include "control.h"
#include "io.h"

#define DEFAULT_FILE "control.txt"
#define DEFAULT_SERIES_LIMIT 4

static int process_stream(FILE *fp, double q0, int series_limit);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    double q0 = 30.0;
    int series_limit = DEFAULT_SERIES_LIMIT;
    int choice;
    char filename[256];
    FILE *fp = NULL;
    int need_close = 0;
    int n;

    print_banner();

    printf("Введите начальное целевое значение Q0: ");
    if (scanf("%lf", &q0) != 1) {
        fprintf(stderr, "Ошибка ввода Q0. Используется значение по умолчанию 30.0\n");
        q0 = 30.0;
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    printf("Текущее Q0 = %.2f\n", q0);
    printf("Текущий порог серии = %d\n", series_limit);

    do {
        print_menu();

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Ошибка ввода пункта меню\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            choice = -1;
            continue;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}

        switch (choice) {
        case 1:
            printf("\nОбработка файла %s ...\n", DEFAULT_FILE);
            if (open_source(DEFAULT_FILE, &fp, &need_close) != 0) break;
            n = process_stream(fp, q0, series_limit);
            if (need_close) fclose(fp);
            printf("------------------------------------------------------------\n");
            printf("Обработано значений: %d\n", n);
            if (n == 0)
                fprintf(stderr, "Предупреждение: файл не содержит корректных записей\n");
            break;

        case 2:
            printf("Введите имя файла: ");
            if (scanf("%255s", filename) != 1) {
                fprintf(stderr, "Ошибка ввода имени файла\n");
                break;
            }
            while ((c = getchar()) != '\n' && c != EOF) {}

            printf("\nОбработка файла %s ...\n", filename);
            if (open_source(filename, &fp, &need_close) != 0) break;
            n = process_stream(fp, q0, series_limit);
            if (need_close) fclose(fp);
            printf("------------------------------------------------------------\n");
            printf("Обработано значений: %d\n", n);
            if (n == 0)
                fprintf(stderr, "Предупреждение: файл не содержит корректных записей\n");
            break;

        case 3:
            printf("\nЧтение из стандартного ввода (stdin).\n");
            printf("Вводите числа по одному (или через пробел).\n");
            printf("Для завершения ввода нажмите Ctrl+D (Linux/Mac) или Ctrl+Z (Windows) и Enter.\n\n");

            if (open_source("-", &fp, &need_close) != 0) break;
            n = process_stream(fp, q0, series_limit);
            printf("------------------------------------------------------------\n");
            printf("Обработано значений: %d\n", n);
            if (n == 0)
                fprintf(stderr, "Предупреждение: не получено корректных записей\n");
            break;

        case 4:
            printf("Текущий порог серии = %d\n", series_limit);
            printf("Введите новый порог серии (целое число > 0): ");
            if (scanf("%d", &series_limit) != 1 || series_limit <= 0) {
                fprintf(stderr, "Ошибка: порог должен быть положительным целым числом. Значение не изменено.\n");
                series_limit = DEFAULT_SERIES_LIMIT;
            } else {
                printf("Новый порог серии = %d\n", series_limit);
            }
            while ((c = getchar()) != '\n' && c != EOF) {}
            break;

        case 5:
            printf("Текущее Q0 = %.2f\n", q0);
            printf("Введите новое значение Q0: ");
            if (scanf("%lf", &q0) != 1) {
                fprintf(stderr, "Ошибка ввода Q0. Значение не изменено.\n");
            } else {
                printf("Новое Q0 = %.2f\n", q0);
            }
            while ((c = getchar()) != '\n' && c != EOF) {}
            break;

        case 0:
            printf("Выход из программы.\n");
            break;

        default:
            fprintf(stderr, "Неизвестный пункт меню. Повторите ввод.\n");
            break;
        }

    } while (choice != 0);

    printf("Программа завершена.\n");
    return 0;
}

static int process_stream(FILE *fp, double q0, int series_limit)
{
    double x;
    double q;
    int series = 0;
    int dir = 0;
    State state;
    Rc rc;
    int n = 0;

    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%lf", &x) == 1) {
        rc = validate_x(x);
        if (rc == RC_RANGE) {
            fprintf(stderr,
                    "X = %.2f   Ошибка: X вне допустимого диапазона [%.1f; %.1f]\n",
                    x, X_MIN, X_MAX);
            continue;
        }

        convert_x_to_q(x, &q);
        n++;

        state = check_series(q, q0, &series, &dir, series_limit);

        printf("X = %.2f   Q = %.2f   серия = %d   ", x, q, series);
        print_state(state);

        if (state == STATE_ALARM && series == series_limit) {
            printf("  [порог серии достигнут]");
        }
        if (q == q0) {
            printf("  [сброс серии: Q = Q0]");
        }
        printf("\n");
    }

    if (ferror(fp)) {
        fprintf(stderr, "Ошибка при чтении потока данных\n");
    }

    return n;
}
