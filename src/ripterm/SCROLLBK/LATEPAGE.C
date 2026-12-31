/* Later page. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */
extern int far ListNext();
extern long far ListForward();

/* Local call target for BCC. The object joiner resolves HistoryBottom in its own module. */
int far HistoryBottom() { }

/* Determine the later page. Uses ListNext and ListForward. */
int far LaterPage(void)
{
    if (!HistoryHead || ((long)HistoryRows) >= HistoryList || !HistoryPos ||
        !(*(long far *)HistoryPos)) {
        return 0;
    }
    if (!(ListNext(HistoryPos, HistoryRows))) {
        return 0;
    }
    if (!(ListNext(HistoryPos, HistoryRows << 1))) {
        HistoryBottom();
    } else {
        HistoryPos = (char far *)ListForward(HistoryPos, (long)HistoryRows);
    }
    return 1;
}
