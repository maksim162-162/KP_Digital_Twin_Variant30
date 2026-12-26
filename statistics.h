#ifndef STATISTICS_H
#define STATISTICS_H

#include <stdio.h>

typedef struct
{
    double minimum;
    double maximum;
    double range;
    double mean;
    double deviation;
    double variation;
    int variation_defined;
} Statistics;

// Вычисление характеристик непустого массива.
Statistics calculate_statistics(const double values[], int count);
// Вывод рассчитанных характеристик в указанный поток.
void write_statistics(FILE *stream, Statistics statistics);

#endif
