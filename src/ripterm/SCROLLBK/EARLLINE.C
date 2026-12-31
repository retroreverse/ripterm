/* Earlier line. */

extern long HistoryList;
extern long HistoryHead;
extern int HistoryRows;
extern char far *HistoryPos;

int far EarlierLine(void)
{
    if (!HistoryHead || ((long)HistoryRows) >= HistoryList || !HistoryPos ||
        !(*(long far *)(HistoryPos + 4))) {
        return 0;
    }
    HistoryPos = (*(char far * far *)(HistoryPos + 4));
    return 1;
}
