#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "file_io.h"
#include "statistics.h"

int read_line(FILE *stream, char line[], int size)
{
    int ch;
    char *end;

    if (fgets(line, size, stream) == NULL)
        return ferror(stream) ? -1 : 0;

    end = strchr(line, '\n');
    if (end != NULL)
        *end = '\0';
    else if (!feof(stream))
    {
        while ((ch = fgetc(stream)) != '\n' && ch != EOF)
            ;
        return -1;
    }
    return 1;
}

int read_number(FILE *stream, double *value)
{
    char line[LINE_SIZE];
    char extra;
    int status = read_line(stream, line, LINE_SIZE);

    if (status != 1)
        return status;
    if (sscanf(line, " %lf %c", value, &extra) != 1 ||
        !isfinite(*value))
        return -1;
    return 1;
}

void write_record(FILE *stream, int number, double x, double q,
                  double difference, int has_previous, Control control)
{
    fprintf(stream, "%02d  X=%7.2f  Q=%8.4f  ", number, x, q);
    if (has_previous)
        fprintf(stream, "dQ=%7.4f  ", difference);
    else
        fprintf(stream, "dQ=      -  ");

    fprintf(stream, "%s", state_name(control.state));
    if (control.x_deviation)
        fprintf(stream, "; X вне штатного режима");
    if (control.q_deviation)
        fprintf(stream, "; Q вне допуска от Q0");
    if (control.change)
        fprintf(stream, "; резкое изменение Q");
    fprintf(stream, "\n");
}

int process_file(const char *filename, Settings settings)
{
    FILE *input = fopen(filename, "r");
    FILE *output;
    double x, q, previous = 0.0, difference;
    double values[MEASUREMENTS];
    Statistics statistics;
    int i, status, normal = 0, warning = 0, alarm = 0;
    Control control;

    if (input == NULL)
    {
        fprintf(stderr, "Ошибка: не удалось открыть %s.\n", filename);
        return 0;
    }
    output = fopen("report.txt", "w");
    if (output == NULL)
    {
        fprintf(stderr, "Ошибка: не удалось создать report.txt.\n");
        fclose(input);
        return 0;
    }

    printf("\nИНИЦИАЛИЗАЦИЯ: %s\nРАБОТА\n", filename);
    fprintf(output, "ИНИЦИАЛИЗАЦИЯ: %s\nQ0=%.2f; допуск=%.2f\nРАБОТА\n",
            filename, settings.q0, settings.delta);

    for (i = 0; i < MEASUREMENTS; i++)
    {
        status = read_number(input, &x);
        if (status != 1 || !valid_x(x))
        {
            fprintf(stderr, "Ошибка в измерении %d (нужно число 5..180).\n", i + 1);
            fprintf(output, "ОСТАНОВ: ошибка измерения %d.\n", i + 1);
            fclose(input);
            fclose(output);
            return 0;
        }

        q = calculate_q(x);
        values[i] = q;
        difference = fabs(q - previous);
        control = check_control(x, q, previous, i > 0, settings);
        write_record(stdout, i + 1, x, q, difference, i > 0, control);
        write_record(output, i + 1, x, q, difference, i > 0, control);

        if (control.state == NORMAL)
            normal++;
        else if (control.state == WARNING)
            warning++;
        else
            alarm++;

        previous = q;
    }

    // В файле должно находиться ровно 60 показаний.
    if (read_number(input, &x) != 0)
    {
        fprintf(stderr, "Ошибка: после 60 измерений есть лишние данные.\n");
        fprintf(output, "ОСТАНОВ: лишние данные.\n");
        fclose(input);
        fclose(output);
        return 0;
    }
    fclose(input);
    printf("Итог: норма=%d, предупреждение=%d, тревога=%d\n",
           normal, warning, alarm);
    fprintf(output, "Итог: норма=%d, предупреждение=%d, тревога=%d\n",
            normal, warning, alarm);
    statistics = calculate_statistics(values, STAT_COUNT);
    write_statistics(stdout, statistics);
    write_statistics(output, statistics);
    printf("КОНЕЦ. Результаты: report.txt\n");
    fprintf(output, "КОНЕЦ\n");
    status = ferror(output);
    if (fclose(output) != 0 || status)
    {
        fprintf(stderr, "Ошибка записи report.txt.\n");
        return 0;
    }
    return 1;
}
