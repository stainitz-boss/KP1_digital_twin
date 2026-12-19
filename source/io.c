/**
 * @file io.c
 * @brief Реализация функций ввода/вывода
 */

#include "io.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Открывает источник данных.
 *
 * Если filename == NULL или filename == "-", возвращает stdin.
 * Иначе пытается открыть файл. При ошибке возвращает NULL
 * и пишет сообщение в stderr.
 */
FILE *open_source(const char *filename)
{
    if (filename == NULL || strcmp(filename, "-") == 0)
        return stdin;

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл \"%s\"\n", filename);
        return NULL;
    }
    return fp;
}

/**
 * @brief Очищает буфер ввода до конца строки или EOF.
 */
void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
