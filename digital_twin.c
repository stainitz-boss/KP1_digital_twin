#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define CONTROL_FILE "control.txt"
#define SERIES_LIMIT 4

#define X_MIN 0.0
#define X_MAX 100.0

#define RC_OK     0
#define RC_RANGE  1

#define STATE_NORM   0
#define STATE_ALARM  1

int  input_x(double x);
int  convert_x_to_q(double x, double *q);
int  process_single_x(double x, double *q_out);
int  check_series(double q, double q0, int *series, int *dir);
void print_state(int state);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    FILE *fp;
    double x;
    double q;
    double q0;
    int series = 0;
    int dir = 0;
    int state;
    int rc;
    int n = 0;

    printf("============================================================\n");
    printf("  Цифровой двойник электродвигателя (Вариант A20)\n");
    printf("  Датчик: сила тока, А\n");
    printf("============================================================\n\n");

    printf("Контроль типа B: серия из %d подряд отклонений от Q0 в одну сторону.\n\n", SERIES_LIMIT);

    printf("Введите целевое значение Q0: ");
    if (scanf("%lf", &q0) != 1) {
        printf("Ошибка ввода Q0. Программа завершена.\n");
        return 1;
    }
    printf("Q0 = %.2f\n\n", q0);

    fp = fopen(CONTROL_FILE, "r");
    if (fp == NULL) {
        printf("Ошибка: не удалось открыть файл %s\n", CONTROL_FILE);
        printf("Состояние программы: завершена (ошибка открытия файла)\n");
        return 1;
    }

    printf("Чтение значений X из файла %s\n", CONTROL_FILE);
    printf("------------------------------------------------------------\n\n");

    while (fscanf(fp, "%lf", &x) == 1) {
        rc = process_single_x(x, &q);

        if (rc == RC_RANGE) {
            printf("X = %.2f   Ошибка: X вне допустимого диапазона [%.1f; %.1f]   Состояние: ОШИБКА ВВОДА\n\n",
                   x, X_MIN, X_MAX);
            continue;
        }

        n++;

        state = check_series(q, q0, &series, &dir);

        printf("X = %.2f   Q = %.2f   серия = %d   ", x, q, series);
        print_state(state);
        printf("\n");
    }

    if (ferror(fp)) {
        printf("Ошибка при чтении файла %s\n", CONTROL_FILE);
        fclose(fp);
        printf("Состояние программы: завершена (ошибка чтения)\n");
        return 1;
    }

    fclose(fp);

    printf("------------------------------------------------------------\n");
    printf("Обработано значений: %d\n", n);
    printf("Состояние программы: завершена (успех выполнения)\n");
    return 0;
}


int input_x(double x)
{
    if (x < X_MIN || x > X_MAX)
        return RC_RANGE;
    return RC_OK;
}

int convert_x_to_q(double x, double *q)
{
    if (x < 10.0) {
        *q = 2.0 * x + 1.0;
    }
    else if (x < 20.0) {
        *q = 1.2 * x + 9.0;
    }
    else {
        *q = 0.8 * x + 17.0;
    }

    return RC_OK;
}

int process_single_x(double x, double *q_out)
{
    int rc = input_x(x);
    if (rc != RC_OK)
        return rc;

    return convert_x_to_q(x, q_out);
}

int check_series(double q, double q0, int *series, int *dir)
{
    int curr_dir;

    if (q > q0) {
        curr_dir = 1;
    }
    else if (q < q0) {
        curr_dir = -1;
    }
    else {
        curr_dir = 0;
    }

    if (curr_dir == 0) {
        *series = 0;
        *dir = 0;
    }
    else if (curr_dir == *dir) {
        *series = *series + 1;
    }
    else {
        *dir = curr_dir;
        *series = 1;
    }

    if (*series >= SERIES_LIMIT)
        return STATE_ALARM;
    else
        return STATE_NORM;
}

void print_state(int state)
{
    if (state == STATE_NORM) {
        printf("Состояние: НОРМА");
    }
    else if (state == STATE_ALARM) {
        printf("Состояние: ТРЕВОГА");
    }
    else {
        printf("Состояние: НЕИЗВЕСТНО");
    }
}
