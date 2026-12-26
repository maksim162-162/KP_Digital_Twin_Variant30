#ifndef FILE_IO_H
#define FILE_IO_H

#include <stdio.h>
#include "monitor.h"

#define PATH_SIZE 256
#define LINE_SIZE 256

// Чтение строки: 1 — успех, 0 — конец потока, -1 — ошибка.
int read_line(FILE *stream, char line[], int size);
// Чтение одного конечного вещественного числа из строки.
int read_number(FILE *stream, double *value);
// Вывод одной записи мониторинга в указанный поток.
void write_record(FILE *stream, int number, double x, double q,
                  double difference, int has_previous, Control control);
// Последовательная обработка файла; возвращает 1 при успехе.
int process_file(const char *filename, Settings settings);

#endif
