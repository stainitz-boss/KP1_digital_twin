/**
 * @file io.h
 * @brief Функции ввода/вывода и работы с источниками данных
 */

#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "control.h"

/**
 * @brief Открывает источник данных (файл или stdin).
 * @param filename Имя файла. Если NULL или "-", используется stdin.
 * @param[out] out_fp Указатель на FILE*, куда записывается открытый поток.
 * @param[out] need_close 1, если поток нужно закрывать (файл), 0 для stdin.
 * @return 0 при успехе, 1 при ошибке открытия файла.
 */
int open_source(const char *filename, FILE **out_fp, int *need_close);

/**
 * @brief Выводит приветствие и назначение программы.
 */
void print_banner(void);

/**
 * @brief Выводит главное меню.
 */
void print_menu(void);

#endif /* IO_H */
