/**
 * @file io.h
 * @brief Функции ввода/вывода и работы с источниками данных
 */

#ifndef IO_H
#define IO_H

#include <stdio.h>

/**
 * @brief Открывает источник данных (файл или stdin).
 * @param filename Имя файла. Если NULL или "-", используется stdin.
 * @return Указатель на FILE* при успехе, NULL при ошибке открытия файла.
 *         Для stdin возвращается stdin (закрывать не нужно).
 */
FILE *open_source(const char *filename);

/**
 * @brief Очищает буфер ввода до конца строки или EOF.
 */
void clear_input_buffer(void);

#endif /* IO_H */
