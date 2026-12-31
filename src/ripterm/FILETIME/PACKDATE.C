/* Convert a calendar date and time to seconds since 1970. */

/* Local call target for BCC. The object joiner resolves JulianDay in its own module. */
long far JulianDay() {}

/* Convert a calendar date and time to seconds since 1970. Calls JulianDay. */
long far PackDate(int year, int month, int day, int hour, int minute,
                  int second)
{
    long secs;  /* Result from JulianDay */

    secs = JulianDay(year, month, day);
    secs -= 2440588L;
    if (secs >= 0L) {
        secs *= 86400L;
        secs += 3600L * hour;
        secs += 60L * minute;
        secs += second;
    } else {
        secs = 0L;
    }
    return secs;
}
