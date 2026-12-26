#include <math.h>
#include "statistics.h"

Statistics calculate_statistics(const double values[], int count)
{
    Statistics result;
    double sum = 0.0, square_sum = 0.0, difference;
    int i;

    result.minimum = values[0];
    result.maximum = values[0];
    for (i = 0; i < count; i++)
    {
        sum += values[i];
        if (values[i] < result.minimum)
            result.minimum = values[i];
        if (values[i] > result.maximum)
            result.maximum = values[i];
    }
    result.range = result.maximum - result.minimum;
    result.mean = sum / count;
    for (i = 0; i < count; i++)
    {
        difference = values[i] - result.mean;
        square_sum += difference * difference;
    }
    result.deviation = sqrt(square_sum / count);
    result.variation_defined = result.mean != 0.0;
    result.variation = 0.0;
    if (result.variation_defined)
        result.variation = 100.0 * result.deviation / fabs(result.mean);

    return result;
}

void write_statistics(FILE *stream, Statistics s)
{
    fprintf(stream, "\nСТАТИСТИКА Q[1..19]\n");
    fprintf(stream, "Минимум: %.4f\nМаксимум: %.4f\n", s.minimum, s.maximum);
    fprintf(stream, "Размах: %.4f\nСреднее: %.4f\n", s.range, s.mean);
    fprintf(stream, "СКО: %.4f\n", s.deviation);
    if (s.variation_defined)
        fprintf(stream, "Коэффициент вариации: %.4f %%\n", s.variation);
    else
        fprintf(stream, "Коэффициент вариации не определён (среднее = 0).\n");
}
