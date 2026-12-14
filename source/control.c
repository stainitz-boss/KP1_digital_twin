/**
 * @file control.c
 * @brief Реализация преобразования X→Q и контроля серии
 */

#include "control.h"
#include <stdio.h>

/**
 * @brief Проверяет, находится ли значение X в допустимом диапазоне [X_MIN; X_MAX].
 */
Rc validate_x(double x)
{
    if (x < X_MIN || x > X_MAX)
        return RC_RANGE;
    return RC_OK;
}

/**
 * @brief Преобразует показание датчика X в индикатор Q.
 *
 * Кусочная функция варианта A20:
 *   Q = 2x + 1     при x < 10
 *   Q = 1.2x + 9   при 10 ≤ x < 20
 *   Q = 0.8x + 17  при x ≥ 20
 */
double convert_x_to_q(double x)
{
    if (x < 10.0)
        return 2.0 * x + 1.0;
    if (x < 20.0)
        return 1.2 * x + 9.0;
    return 0.8 * x + 17.0;
}

/**
 * @brief Контроль типа B — поиск серии отклонений в одну сторону.
 */
State check_series(double q, double q0, int *series, int *dir, int series_limit)
{
    int curr_dir;

    if (q > q0)
        curr_dir = 1;
    else if (q < q0)
        curr_dir = -1;
    else
        curr_dir = 0;

    if (curr_dir == 0) {
        *series = 0;
        *dir = 0;
    } else if (curr_dir == *dir) {
        (*series)++;
    } else {
        *dir = curr_dir;
        *series = 1;
    }

    if (*series >= series_limit)
        return STATE_ALARM;

    return STATE_NORM;
}

/**
 * @brief Вывод текстового состояния процесса.
 */
void print_state(State state)
{
    switch (state) {
    case STATE_NORM:
        printf("Состояние: НОРМА");
        break;
    case STATE_ALARM:
        printf("Состояние: ТРЕВОГА");
        break;
    case STATE_ERROR:
        printf("Состояние: ОШИБКА ВВОДА");
        break;
    default:
        printf("Состояние: НЕИЗВЕСТНО");
        break;
    }
}
