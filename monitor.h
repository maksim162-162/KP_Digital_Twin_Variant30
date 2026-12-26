#ifndef MONITOR_H
#define MONITOR_H

#define MEASUREMENTS 60
#define STAT_COUNT 19
#define X_MIN 5.0
#define X_MAX 180.0
#define X_NORMAL_MIN 40.0
#define X_NORMAL_MAX 100.0
#define Q0_DEFAULT 52.95
#define DELTA_DEFAULT 9.0

typedef struct
{
    double q0;
    double delta;
} Settings;

typedef enum
{
    NORMAL,
    WARNING,
    ALARM
} State;

typedef struct
{
    State state;
    int x_deviation;
    int q_deviation;
    int change;
} Control;

// Проверка допустимого диапазона X.
int valid_x(double x);
// Преобразование корректного показания X в Q.
double calculate_q(double x);
// Проверка режима реактора, отклонения от Q0 и изменения Q.
Control check_control(double x, double q, double previous,
                      int has_previous, Settings settings);
// Текстовое название состояния.
const char *state_name(State state);

#endif
