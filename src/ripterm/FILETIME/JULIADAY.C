/* Julian day. */

/* Determine the julian day. Called by PackDate. */
long far JulianDay(int year, int month, int day)
{
    return ((((((long)(day - 32076)) + ((1461L * ((((long)year) +
        ((long)((month - 14) / 12))) + 4800L)) / 4L)) + ((long)((((month - 2)
        - (((month - 14) / 12) * 12)) * 367) / 12))) - ((3L * (((((long)year)
        + ((long)((month - 14) / 12))) + 4900L) / 100L)) / 4L)) + 1L);
}
