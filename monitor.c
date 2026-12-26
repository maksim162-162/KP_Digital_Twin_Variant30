#include <math.h>
#include "monitor.h"

int valid_x(double x)
{
    return isfinite(x) && x >= X_MIN && x <= X_MAX;
}

double calculate_q(double x)
{
    if (x < X_NORMAL_MIN)
        return (x - 40) * (x - 40) / 40 + 8;
    if (x <= X_NORMAL_MAX)
        return 2 * sqrt(x - 70 + 30) + 42;
    return 3 * (x - 100) + 60;
}

Control check_control(double x, double q, double previous,
                      int has_previous, Settings settings)
{
    Control result;

    result.x_deviation = x < X_NORMAL_MIN || x > X_NORMAL_MAX;
    result.q_deviation = fabs(q - settings.q0) > settings.delta;
    result.change = has_previous &&
                    fabs(q - previous) > settings.delta;

    if (result.change)
        result.state = ALARM;
    else if (result.x_deviation || result.q_deviation)
        result.state = WARNING;
    else
        result.state = NORMAL;

    return result;
}

const char *state_name(State state)
{
    switch (state)
    {
        case NORMAL:  return "НОРМА";
        case WARNING: return "ПРЕДУПРЕЖДЕНИЕ";
        case ALARM:   return "ТРЕВОГА";
        default:      return "НЕИЗВЕСТНО";
    }
}
