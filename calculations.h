#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define X_MIN 1.0
#define X_MAX 15.0
#define UCL_LIMIT 57.83
#define X_BORDER_1 4.0
#define X_BORDER_2 9.0
#define MAX_MEASUREMENTS 50

double calculate_q(double x);
int check_state(double x, double q);
void calculate_statistics(const double q_array[], int count, double *mean, double *median);
void sort_array(double arr[], int n);

#endif
