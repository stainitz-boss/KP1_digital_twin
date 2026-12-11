/**
 * @file control.c
 * @brief Реализация преобразования X→Q и контроля серии
 */

#include "control.h"
#include <stdio.h>

Rc validate_x(double x)
{
    if (x < X_MIN || x > X_MAX)
        return RC_RANGE;
    return RC_OK;
}

Rc convert_x_to_q(double x, double *q)
{
    if (x < 10.0) {
        *q = 2.0 * x + 1.0;
    } else if (x < 20.0) {
        *q = 1.2 * x + 9.0;
    } else {
        *q = 0.8 * x + 17.0;
    }
    return RC_OK;
}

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

void print_state(State state)
{
    if (state == STATE_NORM) {
        printf("Состояние: НОРМА");
    } else if (state == STATE_ALARM) {
        printf("Состояние: ТРЕВОГА");
    } else {
        printf("Состояние: НЕИЗВЕСТНО");
    }
}
