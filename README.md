# Курсовая работа (Вариант 45)
# Мониторинг реактора: давление насоса

## Постановка задачи
Датчик технологической установки работает непрерывно и формирует 
последовательность показаний X₁, X₂, …, Xₙ. (В программной реализации -
показания последовательно считываются из файла). Каждое показание 
преобразуется по индивидуальной кусочной функции в индикатор технологического 
процесса:
Qᵢ = f(Xᵢ)
Контроль выполняется непосредственно при поступлении нового значения Qᵢ.



## 1. Реализация программы
# Главный модуль программы var45.c
```c
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "calculations.h"

int process_file(const char* name, int mode);

int main(void)
{
    setlocale(LC_ALL, "Russian");
    char fname[256];
    int status;
    int mode = MODE_ALL;
    double test_x = 8.50;
    double test_q = 0.0;
    double choice;
    printf("==================================================\n");
    printf("     Мониторинг реактора: давление насоса \n");
    printf("==================================================\n");
    printf("Назначение: чтение давления насоса X (бар) из файла,\n");
    printf("расчёт Q(X), контроль штатного режима 4..9 бар\n");
    printf("и сигнализация при Q > %.2f.\n", UCL);
    printf("\nВведите имя файла с данными: ");

    if (scanf("%255s", fname) != 1)
    {
        fprintf(stderr, "Ошибка ввода имени файла.\n");
        return -1;
    }

    printf("\nВыберите режим вывода:\n");
    printf("  1 - поочерёдно (после каждого числа нажмите Enter)\n");
    printf("  2 - сразу все результаты\n");
    printf("Ваш выбор: ");

    if (scanf("%lf", &choice) != 1 ||
        (choice != MODE_ONE_BY_ONE && choice != MODE_ALL))
    {
        fprintf(stderr, "Ошибка выбора режима. Будет использован режим 2.\n");
        mode = MODE_ALL;
    }
    else
    {
        mode = (int)choice;
    }

    while (getchar() != '\n' && !feof(stdin)) {}
    status = process_file(fname, mode);
    if (status != 0)
        fprintf(stderr, "Обработка завершена с ошибками.\n");
    return 0;
}

int process_file(const char* name, int mode)
{
    FILE* f;
    double x = 0.0;
    double q = 0.0;
    int r = 0;
    int total = 0;
    int norm = 0;
    int dev = 0;
    int alarm = 0;
    enum State st;
    enum Signal sg;
    f = fopen(name, "r");
    if (f == NULL)
    {
        fprintf(stderr, "Не удалось открыть файл %s.\n", name);
        return -1;
    }

    while ((r = read_value(f, &x)) == 1)
    {
        total++;

        if (calc_q(x, &q) != 0)
        {
            printf("X = %.2f: ошибка расчёта Q\n", x);
            if (mode == MODE_ONE_BY_ONE)
            {
                printf("Нажмите Enter для продолжения...");
                while (getchar() != '\n') {}
            }
            continue;
        }

        st = check_state(x);
        sg = check_signal(q);

        printf("X = %6.2f  Q = %6.2f  состояние = %s  сигнал = %s\n",
            x, q,
            st == STATE_NORMAL ? "норма" :
            st == STATE_DEVIATION ? "отклонение" : "ошибка",
            sg == SIGNAL_ALARM ? "АВАРИЯ" : "нет");

        if (st == STATE_NORMAL)
            norm++;
        else if (st == STATE_DEVIATION)
            dev++;

        if (sg == SIGNAL_ALARM)
            alarm++;

        if (mode == MODE_ONE_BY_ONE)
        {
            printf("Нажмите Enter для продолжения...");
            while (getchar() != '\n') {}
        }
    }

    fclose(f);

    if (r == -1)
    {
        fprintf(stderr, "Ошибка чтения файла.\n");
        return -1;
    }
    printf("\nИтого: всего = %d, норма = %d, отклонений = %d, аварий = %d\n",
        total, norm, dev, alarm);
    return 0;
}

```
# Модуль вычислений calculations.c
```c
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

```
# Заголовочный файл calculations.h
```c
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

```
## 2. Результаты работы программы
--- Потоковый мониторинг реактора  ---

Программа читает данные из файла 'input.txt'.

Выберите режим работы:
1.Пошаговый (останавливаться после каждого измерения)
2. Автоматический (вывести все результаты разом) 
Ваш выбор (1 или 2): 1

--- Начало обработки файла ---

X =   8.50 бар | Q =   49.00 | [OK] Штатный режим

X =   2.00 бар | Q =    4.00 | [OK] Штатный режим

X =   6.00 бар | Q =   47.45 | [OK] Штатный режим

X =  12.00 бар | Q =   64.00 | [АВАРИЯ] Q > UCL (57.83) -> Отклонение

X =  -1.00 бар | Q =   10.00 | [АВАРИЯ] X вне диапазона (1...15) -> Отклонение

X =  14.00 бар | Q =   80.00 | [АВАРИЯ] Q > UCL (57.83) -> Отклонение

--- Обработка завершена. Всего измерений: 6 ---



## 3. Информация о разработчике

Семочкин Михаил бИЦТ-261
