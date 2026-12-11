#ifndef CONTROL_H
#define CONTROL_H

//Коды возврата
typedef enum {
    RC_OK = 0,      //Успех
    RC_RANGE        //Значение вне допустимого диапазона
} Rc;

//Состояния процесса
typedef enum {
    STATE_NORM = 0, //Норма
    STATE_ALARM     //Тревога
} State;

#define X_MIN 0.0
#define X_MAX 100.0

Rc validate_x(double x);
Rc convert_x_to_q(double x, double *q);
State check_series(double q, double q0, int *series, int *dir, int series_limit);
void print_state(State state);

#endif //CONTROL_H
