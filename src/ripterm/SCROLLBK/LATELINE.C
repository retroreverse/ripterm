/* Later line. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */
extern int far ListNext();

/* Determine the later line. Calls ListNext. */
int far LaterLine(void)
{
    if (!HistoryHead || ((long)HistoryRows) >= HistoryList || !HistoryPos ||
        !(*(long far *)HistoryPos) || !(ListNext(HistoryPos, HistoryRows -
        1))) {
        return 0;
    }
    HistoryPos = (*(char far * far *)HistoryPos);
    return 1;
}
