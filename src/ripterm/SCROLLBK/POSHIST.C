/* Position history. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern long HistoryPos;  /* History position shared across routines */
extern int far ListNext();

/* Local call target for BCC. The object joiner resolves HistoryBottom in its own module. */
int far HistoryBottom() { }

/* Position history. Calls ListNext and HistoryBottom. */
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
