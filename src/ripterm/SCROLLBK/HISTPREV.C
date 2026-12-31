/* History prev. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */

/* Local call target for BCC. The object joiner resolves EarlierLine in its own module. */
int far EarlierLine() { }
/* Local call target for BCC. The object joiner resolves HistoryUp in its own module. */
int far HistoryUp() { }

/* Handle history previous. Calls EarlierLine and HistoryUp. */
void far HistoryPrev(void)
{
    if (((long)HistoryRows) < HistoryList && (*(long far *)(HistoryPos + 4))
        && EarlierLine()) {
        HistoryUp();
    }
}
