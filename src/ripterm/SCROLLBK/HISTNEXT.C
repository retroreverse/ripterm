/* History next. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */

/* Local call target for BCC. The object joiner resolves LaterLine in its own module. */
int far LaterLine() { }
/* Local call target for BCC. The object joiner resolves HistoryDown in its own module. */
int far HistoryDown() { }

/* Handle history next. Calls LaterLine and HistoryDown. */
void far HistoryNext(void)
{
    if (((long)HistoryRows) < HistoryList && LaterLine()) {
        HistoryDown();
    }
}
