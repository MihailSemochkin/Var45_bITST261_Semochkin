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
