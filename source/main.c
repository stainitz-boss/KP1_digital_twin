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
#include "process.h"

#define DEFAULT_FILE "control.txt"
#define DEFAULT_SERIES_LIMIT 4

int main(void)
{
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    double q0 = 30.0;
    int series_limit = DEFAULT_SERIES_LIMIT;
    int choice;
    char filename[256];
    int n;

    printf("============================================================\n");
    printf("  Цифровой двойник электродвигателя (Вариант A20)\n");
    printf("  Датчик: сила тока, А\n");
    printf("  Контроль типа B: серия отклонений от Q0 в одну сторону\n");
    printf("============================================================\n\n");

    printf("Введите начальное целевое значение Q0: ");
    if (scanf("%lf", &q0) != 1) {
        fprintf(stderr, "Ошибка ввода Q0. Используется значение по умолчанию 30.0\n");
        q0 = 30.0;
        clear_input_buffer();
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
            clear_input_buffer();
            choice = -1;
            continue;
        }
        clear_input_buffer();

        switch (choice) {
        case 1:
            run_file(DEFAULT_FILE, q0, series_limit);
            break;

        case 2:
            printf("Введите имя файла: ");
            if (scanf("%255s", filename) != 1) {
                fprintf(stderr, "Ошибка ввода имени файла\n");
                clear_input_buffer();
                break;
            }
            clear_input_buffer();
            run_file(filename, q0, series_limit);
            break;

        case 3:
            printf("\nЧтение из стандартного ввода (stdin).\n");
            printf("Вводите числа по одному (или через пробел).\n");
            printf("Для завершения ввода нажмите Ctrl+D (Linux/Mac) или Ctrl+Z (Windows) и Enter.\n\n");
            n = process_stream(stdin, q0, series_limit);
            print_summary(n);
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
            clear_input_buffer();
            break;

        case 5:
            printf("Текущее Q0 = %.2f\n", q0);
            printf("Введите новое значение Q0: ");
            if (scanf("%lf", &q0) != 1) {
                fprintf(stderr, "Ошибка ввода Q0. Значение не изменено.\n");
            } else {
                printf("Новое Q0 = %.2f\n", q0);
            }
            clear_input_buffer();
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
