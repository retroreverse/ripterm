/* Charge scrollback storage against the session limit. */

extern long HistoryUsed;  /* History used shared across routines */

/* Charge scrollback storage against the session limit. Return HistoryUsed. */
long far HistorySize(long change)
{
    HistoryUsed += change;
    if (HistoryUsed < 0L) {
        HistoryUsed = 0L;
    }
    return HistoryUsed;
}
