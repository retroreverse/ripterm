/* Later line. */

extern long HistoryList;
extern long HistoryHead;
extern int HistoryRows;
extern char far *HistoryPos;
extern int far ListNext();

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
