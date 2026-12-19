/**
 * @file process.h
 * @brief Обработка потока измерений и запуск обработки файла
 */

#ifndef PROCESS_H
#define PROCESS_H

#include <stdio.h>

/**
 * @brief Обрабатывает поток данных (файл или stdin).
 * @param fp Открытый поток.
 * @param q0 Целевое значение.
 * @param series_limit Порог длины серии.
 * @return Количество успешно обработанных значений.
 */
int process_stream(FILE *fp, double q0, int series_limit);

/**
 * @brief Открывает файл, обрабатывает его и выводит итог.
 * @param filename Имя файла (или "-" для stdin).
 * @param q0 Целевое значение.
 * @param series_limit Порог длины серии.
 */
void run_file(const char *filename, double q0, int series_limit);

/**
 * @brief Выводит количество обработанных значений и предупреждение, если n == 0.
 * @param n Количество обработанных значений.
 */
void print_summary(int n);

#endif /* PROCESS_H */
