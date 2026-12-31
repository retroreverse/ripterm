/* History end. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */

/* Local call target for BCC. The object joiner resolves HistoryBottom in its own module. */
int far HistoryBottom() { }
/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }

/* End history. Calls HistoryBottom and DrawHistory. */
void far HistoryEnd(void)
{
    if (((long)HistoryRows) < HistoryList && HistoryBottom()) {
        DrawHistory();
    }
}
