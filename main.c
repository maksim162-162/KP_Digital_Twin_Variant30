#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "file_io.h"

// Входной файл выбирается из текущего каталога.
int valid_filename(const char *filename)
{
    char lower[PATH_SIZE];
    int i;

    if (filename[0] == '\0' || strpbrk(filename, "/\\:") != NULL)
        return 0;
    for (i = 0; filename[i] != '\0'; i++)
        lower[i] = (char)tolower((unsigned char)filename[i]);
    lower[i] = '\0';
    return strcmp(lower, "report.txt") != 0 &&
           filename[i - 1] != ' ' && filename[i - 1] != '.';
}

int main(void)
{
    Settings settings = { Q0_DEFAULT, DELTA_DEFAULT };
    char filename[PATH_SIZE] = "measurements.txt";
    char line[PATH_SIZE];
    double choice, q0, delta;
    int status;

#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    printf("МОНИТОРИНГ РЕАКТОРА. Вариант 30\n");
    for (;;)
    {
        printf("\nФайл: %s | Q0=%.2f | dQmax=%.2f\n",
               filename, settings.q0, settings.delta);
        printf("1. Обработать файл\n"
               "2. Настроить Q0 и допустимое изменение\n"
               "3. Выбрать входной файл\n"
               "4. Выход\n"
               "Ваш выбор: ");
        status = read_number(stdin, &choice);
        if (status == 0)
            break;
        if (status != 1)
        {
            fprintf(stderr, "Ошибка: введите номер пункта.\n");
            continue;
        }

        if (choice == 1)
            process_file(filename, settings);
        else if (choice == 2)
        {
            printf("Новое Q0 (0..1000): ");
            status = read_number(stdin, &q0);
            if (status == 0)
                break;
            if (status != 1 || q0 < 0 || q0 > 1000)
            {
                fprintf(stderr, "Ошибка: неверное Q0.\n");
                continue;
            }

            printf("Новый допуск (0..1000): ");
            status = read_number(stdin, &delta);
            if (status == 0)
                break;
            if (status != 1 || delta < 0 || delta > 1000)
            {
                fprintf(stderr, "Ошибка: неверный допуск.\n");
                continue;
            }
            settings.q0 = q0;
            settings.delta = delta;
            printf("Настройки сохранены.\n");
        }
        else if (choice == 3)
        {
            printf("Имя файла: ");
            status = read_line(stdin, line, PATH_SIZE);
            if (status == 0)
                break;
            if (status != 1 || !valid_filename(line))
                fprintf(stderr, "Ошибка: недопустимое имя файла.\n");
            else
                strcpy(filename, line);
        }
        else if (choice == 4)
            break;
        else
            fprintf(stderr, "Ошибка: выберите пункт 1..4.\n");
    }
    printf("Работа программы завершена.\n");
    return 0;
}
