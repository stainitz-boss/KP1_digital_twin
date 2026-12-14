/**
 * @file control.h
 * @brief Функции преобразования X→Q и контроля серии отклонений (Тип B)
 */

#ifndef CONTROL_H
#define CONTROL_H

/** Коды возврата валидации */
typedef enum {
    RC_OK = 0,      /**< Успех */
    RC_RANGE        /**< Значение вне допустимого диапазона */
} Rc;

/** Состояния процесса */
typedef enum {
    STATE_NORM = 0, /**< Норма */
    STATE_ALARM,    /**< Тревога */
    STATE_ERROR     /**< Ошибка ввода (X вне диапазона) */
} State;

#define X_MIN 0.0
#define X_MAX 100.0

/**
 * @brief Проверяет, находится ли значение X в допустимом диапазоне.
 * @param x Показание датчика.
 * @return RC_OK если значение корректно, RC_RANGE иначе.
 */
Rc validate_x(double x);

/**
 * @brief Преобразует показание датчика X в индикатор Q по кусочной функции.
 * @param x Показание датчика (А).
 * @return Вычисленное значение Q.
 */
double convert_x_to_q(double x);

/**
 * @brief Выполняет контроль типа B: ищет серию отклонений от Q0 в одну сторону.
 * @param q Текущее значение индикатора.
 * @param q0 Целевое значение.
 * @param[in,out] series Счётчик текущей серии.
 * @param[in,out] dir Направление отклонения (1 / -1 / 0).
 * @param series_limit Порог длины серии для перехода в ТРЕВОГУ.
 * @return STATE_NORM или STATE_ALARM.
 */
State check_series(double q, double q0, int *series, int *dir, int series_limit);

/**
 * @brief Выводит текстовое описание состояния в stdout.
 * @param state Текущее состояние процесса.
 */
void print_state(State state);

#endif /* CONTROL_H */
