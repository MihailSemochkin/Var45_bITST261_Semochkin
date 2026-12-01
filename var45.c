#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include "calculations.h"

#define INPUT_FILE "input.txt"

int main(void) {
    double x = 0.0;
    double q = 0.0;
    int state = 0;
    int count = 0;
    int mode = 0;
    int read_status = 0;
    FILE* file = NULL;

    double q_values[MAX_MEASUREMENTS];
    double mean = 0.0;
    double median = 0.0;

    setlocale(LC_ALL, "RUS");

    printf("--- Потоковый мониторинг реактора  ---\n");
    printf("Программа читает данные из файла '%s'.\n\n", INPUT_FILE);

    printf("Выберите режим работы:\n");
    printf("1. Автоматический (вывести все результаты разом)\n");
    printf("2. Пошаговый (останавливаться после каждого измерения)\n");
    printf("Ваш выбор (1 или 2): ");

    if (scanf("%d", &mode) != 1) {
        mode = 1;
    }
    while (getchar() != '\n');

    file = fopen(INPUT_FILE, "r");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл '%s'.\n", INPUT_FILE);
        return 1;
    }

    printf("\n--- Начало обработки файла ---\n");

    while (count < MAX_MEASUREMENTS) {
        read_status = fscanf(file, "%lf", &x);

        if (read_status == EOF) {
            break;
        }

        if (read_status != 1) {
            printf("[ОШИБКА] Некорректная запись в файле. Пропуск.\n");
            char ch;
            while ((ch = fgetc(file)) != '\n' && ch != EOF);
            continue;
        }

        q = calculate_q(x);
        state = check_state(x, q);

        q_values[count] = q;
        count++;

        printf("X = %6.2lf бар | Q = %7.2lf | ", x, q);

        if (state == 1) {
            if (x < X_MIN || x > X_MAX) {
                printf("[АВАРИЯ] X вне диапазона (1...15) -> Отклонение\n");
            }
            else {
                printf("[АВАРИЯ] Q > UCL (57.83) -> Отклонение\n");
            }
        }
        else {
            printf("[OK] Штатный режим\n");
        }

        if (mode == 2) {
            printf("Нажмите Enter для перехода к следующему измерению...");
            while (getchar() != '\n');
            getchar();
        }
    }

    fclose(file);

    if (count == 0) {
        printf("Файл пуст или не содержит корректных данных.\n");
    }
    else {
        printf("\n--- Обработка завершена. Всего измерений: %d ---\n", count);

        calculate_statistics(q_values, count, &mean, &median);
        printf("\n--- Статистический анализ ---\n");
        printf("Среднее значение Q: %.2lf\n", mean);
        printf("Медиана Q:           %.2lf\n", median);

    return 0;
}