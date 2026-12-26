#include <assert.h>
#include <math.h>
#include "../monitor.h"
#include "../statistics.h"

int main(void)
{
    Settings s = { 52.95, 9.0 };
    Control c;
    double values[] = { 2, 4, 6 };
    double zero[] = { -1, 1 };
    Statistics t;

    assert(valid_x(5) && valid_x(180));
    assert(!valid_x(4.99) && !valid_x(180.01));
    assert(!valid_x(NAN));
    assert(fabs(calculate_q(30) - 10.5) < 1e-10);
    assert(fabs(calculate_q(40) - 42) < 1e-10);
    assert(fabs(calculate_q(94) - 56.69693845669907) < 1e-10);
    assert(fabs(calculate_q(100) - (42 + 2 * sqrt(60))) < 1e-10);
    assert(fabs(calculate_q(110) - 90) < 1e-10);
    c = check_control(70, calculate_q(70), 0, 0, s);
    assert(c.state == NORMAL && !c.change);
    c = check_control(104, 72, 63, 1, s);
    assert(c.state == WARNING && !c.change);
    c = check_control(105, 75, 63, 1, s);
    assert(c.state == ALARM && c.change);
    c = check_control(40, 42, 42, 1, s);
    assert(c.state == WARNING && !c.x_deviation && c.q_deviation);
    t = calculate_statistics(values, 3);
    assert(t.range == 4 && t.mean == 4);
    assert(fabs(t.deviation - sqrt(8.0 / 3)) < 1e-10);
    assert(fabs(t.variation - 40.8248290464) < 1e-9);
    t = calculate_statistics(zero, 2);
    assert(!t.variation_defined);
    t = calculate_statistics(values, 1);
    assert(t.range == 0 && t.deviation == 0 && t.variation == 0);
    return 0;
}
