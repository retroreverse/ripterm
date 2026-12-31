/* Signal the scrollback limit. */

extern int far KeyClick();

/* Handle history bell. Calls KeyClick. */
void far HistoryBell(void)
{
    KeyClick();
}
