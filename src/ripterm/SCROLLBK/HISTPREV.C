/* History prev. */

extern long HistoryList;
extern int HistoryRows;
extern char far *HistoryPos;

int far EarlierLine() { }
int far HistoryUp() { }

void far HistoryPrev(void)
{
    if (((long)HistoryRows) < HistoryList && (*(long far *)(HistoryPos + 4))
        && EarlierLine()) {
        HistoryUp();
    }
}
