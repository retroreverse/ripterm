/* Convert a Julian day number to a calendar date. */

/* Convert a Julian day number to a calendar date. Called by CloseStamped. */
void far SplitDate(long julian, int *year, int *month, int *day)
{
    long days, century, m, d, y;  /* Days, Century */
    long cycle = 146097L;  /* Cycle */
    long divisor = 1461001L;  /* Divisor */

    days = julian + 68569L;
    century = (days << 2) / cycle;
    days = days - (cycle * century + 3) / 4;
    y = 4000L * (days + 1) / divisor;
    days = days - 1461L * y / 4 + 31;
    m = 80L * days / 2447;
    d = days - 2447L * m / 80;
    days = m / 11;
    m = m + 2 - 12L * days;
    y = 100L * (century - 49) + y + days;
    *year = (int)y;
    *month = (int)m;
    *day = (int)d;
}
