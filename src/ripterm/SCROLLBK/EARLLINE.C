/* Earlier line. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */

/* Determine the earlier line. Called by HistoryPrev. */
int far EarlierLine(void)
{
    if (!HistoryHead || ((long)HistoryRows) >= HistoryList || !HistoryPos ||
        !(*(long far *)(HistoryPos + 4))) {
        return 0;
    }
    HistoryPos = (*(char far * far *)(HistoryPos + 4));
    return 1;
}
