#include "calculations.h"
#include <math.h>

double calculate_q(double x) {
    double q = 0.0;

    if (x < X_BORDER_1) {
        q = 3 * (x - X_BORDER_1) + 10;
    }
    else if (x >= X_BORDER_1 && x <= X_BORDER_2) {
        q = 2 * sqrt(x - 4.5) + 45;
    }
    else {
        q = (x - X_BORDER_2) * (x - X_BORDER_2) + 55;
    }

    return q;
}

int check_state(double x, double q) {
    int status = 0;

    if (x < X_MIN || x > X_MAX) {
        status = 1;
    }
    else if (q > UCL_LIMIT) {
        status = 1;
    }

    return status;
}

void sort_array(double arr[], int n) {
    int i, j;
    double temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void calculate_statistics(const double q_array[], int count, double *mean, double *median) {
    int i;
    double sum = 0.0;
    double sorted_q[MAX_MEASUREMENTS];

    for (i = 0; i < count; i++) {
        sum += q_array[i];
        sorted_q[i] = q_array[i];
    }
    *mean = sum / count;

    sort_array(sorted_q, count);

    if (count % 2 == 0) {
        *median = (sorted_q[count / 2 - 1] + sorted_q[count / 2]) / 2.0;
    }
    else {
        *median = sorted_q[count / 2];
    }
}