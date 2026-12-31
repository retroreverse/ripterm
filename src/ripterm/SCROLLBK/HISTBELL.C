/* Signal the scrollback limit. */

extern int far KeyClick();

void far HistoryBell(void)
{
    KeyClick();
}
