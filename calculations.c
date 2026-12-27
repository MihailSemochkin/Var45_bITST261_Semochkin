#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include "calculations.h"

#define _CRT_SECURE_NO_DEPRECATE

//Вычисление Q//
int calc_q(double x, double* q)
{
    if (q == NULL || !isfinite(x) || x < X_MIN || x > X_MAX)
        return -1;

    if (x < X_NORM_MIN)
        *q = 3.0 * (x - 4.0) + 10.0;
    else if (x <= X_NORM_MAX)
    {
        double t = x - 4.5;
        if (t < 0.0)
            return -1;
        *q = 2.0 * sqrt(t) + 45.0;
    }
    else if (x <= X_NORM_MAX)
        *q = 2.0 * sqrt(x - 4.5) + 45.0;
    else
        *q = (x - 9.0) * (x - 9.0) + 55.0;

    return 0;
}

//Определение состояния//
enum State check_state(double x)
{
    if (!isfinite(x) || x < X_MIN || x > X_MAX)
        return STATE_ERROR;

    if (x >= X_NORM_MIN && x <= X_NORM_MAX)
        return STATE_NORMAL;

    return STATE_DEVIATION;
}

//Проверка превышения контрольной границы UCL//
enum Signal check_signal(double q)
{
    if (!isfinite(q))
        return SIGNAL_ERROR;

    if (q > UCL)
        return SIGNAL_ALARM;

    return SIGNAL_NONE;
}

//Чтение числа из файла//
int read_value(FILE* f, double* x)
{
    char line[256];
    char* end;
    double v;

    if (f == NULL || x == NULL)
        return -1;

    while (fgets(line, sizeof(line), f) != NULL)
    {
        v = strtod(line, &end);
        if (end == line)
            continue;
        *x = v;
        return 1;
    }

    return ferror(f) ? -1 : 0;
}
