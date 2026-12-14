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

#include "control.h"
#include "io.h"

#define DEFAULT_FILE "control.txt"
#define DEFAULT_SERIES_LIMIT 4

/* Прототип вспомогательной функции */
static int process_stream(FILE *fp, double q0, int series_limit);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    double q0 = 30.0;
    int series_limit = DEFAULT_SERIES_LIMIT;
    int choice;
    char filename[256];
    FILE *fp;
    int n;
    int c;

    printf("============================================================\n");
    printf("  Цифровой двойник электродвигателя (Вариант A20)\n");
    printf("  Датчик: сила тока, А\n");
    printf("  Контроль типа B: серия отклонений от Q0 в одну сторону\n");
    printf("============================================================\n\n");

    printf("Введите начальное целевое значение Q0: ");
    if (scanf("%lf", &q0) != 1) {
        fprintf(stderr, "Ошибка ввода Q0. Используется значение по умолчанию 30.0\n");
        q0 = 30.0;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    printf("Текущее Q0 = %.2f\n", q0);
    printf("Текущий порог серии = %d\n", series_limit);

    do {
        printf("\n----------- ГЛАВНОЕ МЕНЮ -----------\n");
        printf("1) Обработать файл control.txt\n");
        printf("2) Обработать другой файл (ввести имя)\n");
        printf("3) Читать из стандартного ввода (stdin)\n");
        printf("4) Настроить порог серии\n");
        printf("5) Настроить Q0\n");
        printf("0) Выход\n");
        printf("------------------------------------\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "Ошибка ввода пункта меню\n");
            while ((c = getchar()) != '\n' && c != EOF) {}
            choice = -1;
            continue;
        }
        while ((c = getchar()) != '\n' && c != EOF) {}

        switch (choice) {
        case 1:
            printf("\nОбработка файла %s ...\n", DEFAULT_FILE);
            fp = open_source(DEFAULT_FILE);
            if (fp == NULL)
                break;
            n = process_stream(fp, q0, series_limit);
            if (fp != stdin)
                fclose(fp);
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
            fp = open_source(filename);
            if (fp == NULL)
                break;
            n = process_stream(fp, q0, series_limit);
            if (fp != stdin)
                fclose(fp);
            printf("------------------------------------------------------------\n");
            printf("Обработано значений: %d\n", n);
            if (n == 0)
                fprintf(stderr, "Предупреждение: файл не содержит корректных записей\n");
            break;

        case 3:
            printf("\nЧтение из стандартного ввода (stdin).\n");
            printf("Вводите числа по одному (или через пробел).\n");
            printf("Для завершения ввода нажмите Ctrl+D (Linux/Mac) или Ctrl+Z (Windows) и Enter.\n\n");

            fp = open_source("-");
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

/**
 * @brief Обрабатывает поток данных (файл или stdin).
 * @param fp Открытый поток.
 * @param q0 Целевое значение.
 * @param series_limit Порог длины серии.
 * @return Количество успешно обработанных значений.
 */
static int process_stream(FILE *fp, double q0, int series_limit)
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
