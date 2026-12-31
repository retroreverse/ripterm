/* Later page. */

extern long HistoryList;
extern long HistoryHead;
extern int HistoryRows;
extern char far *HistoryPos;
extern int far ListNext();
extern long far ListForward();

int far HistoryBottom() { }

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
