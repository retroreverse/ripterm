/* Position history. */

extern long HistoryList;
extern long HistoryHead;
extern int HistoryRows;
extern long HistoryPos;
extern int far ListNext();

int far HistoryBottom() { }

long far PositionHistory(long line)
{
    if (!HistoryHead || ((long)HistoryRows) >= HistoryList) {
        HistoryPos = HistoryHead;
        return HistoryPos;
    }
    if (!(ListNext(line, HistoryRows - 1))) {
        HistoryBottom();
        line = HistoryPos;
    } else {
        HistoryPos = line;
    }
    return line;
}
