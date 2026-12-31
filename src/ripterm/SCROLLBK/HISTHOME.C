/* History home. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */

/* Local call target for BCC. The object joiner resolves HistoryTop in its own module. */
int far HistoryTop() { }
/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }

/* Handle history home. Calls HistoryTop and DrawHistory. */
void far HistoryHome(void)
{
    if (((long)HistoryRows) < HistoryList && (*(long far *)(HistoryPos + 4))
        && HistoryTop()) {
        DrawHistory();
    }
}
