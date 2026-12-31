/* History home. */

extern long HistoryList;
extern int HistoryRows;
extern char far *HistoryPos;

int far HistoryTop() { }
int far DrawHistory() { }

void far HistoryHome(void)
{
    if (((long)HistoryRows) < HistoryList && (*(long far *)(HistoryPos + 4))
        && HistoryTop()) {
        DrawHistory();
    }
}
