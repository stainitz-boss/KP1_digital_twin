/**
 * @file io.c
 * @brief Реализация функций ввода/вывода
 */

#include "io.h"
#include <stdio.h>
#include <string.h>

int open_source(const char *filename, FILE **out_fp, int *need_close)
{
    if (filename == NULL || strcmp(filename, "-") == 0) {
        *out_fp = stdin;
        *need_close = 0;
        return 0;
    }

    *out_fp = fopen(filename, "r");
    if (*out_fp == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл \"%s\"\n", filename);
        return 1;
    }

    *need_close = 1;
    return 0;
}

void print_banner(void)
{
    printf("============================================================\n");
    printf("  Цифровой двойник электродвигателя (Вариант A20)\n");
    printf("  Датчик: сила тока, А\n");
    printf("  Контроль типа B: серия отклонений от Q0 в одну сторону\n");
    printf("============================================================\n\n");
}

void print_menu(void)
{
    printf("\n----------- ГЛАВНОЕ МЕНЮ -----------\n");
    printf("1) Обработать файл control.txt\n");
    printf("2) Обработать другой файл (ввести имя)\n");
    printf("3) Читать из стандартного ввода (stdin)\n");
    printf("4) Настроить порог серии\n");
    printf("5) Настроить Q0\n");
    printf("0) Выход\n");
    printf("------------------------------------\n");
    printf("Ваш выбор: ");
}
