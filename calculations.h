#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#include <stdio.h>

#define X_MIN      1.0
#define X_MAX      15.0
#define X_NORM_MIN 4.0
#define X_NORM_MAX 9.0
#define UCL        57.83

#define MODE_ONE_BY_ONE 1
#define MODE_ALL        2

enum State
{
    STATE_ERROR = -1,
    STATE_DEVIATION = 0,
    STATE_NORMAL = 1
};

enum Signal
{
    SIGNAL_ERROR = -1,
    SIGNAL_NONE = 0,
    SIGNAL_ALARM = 1
};

int calc_q(double x, double* q);
enum State check_state(double x);
enum Signal check_signal(double q);
int read_value(FILE* f, double* x);

#endif
