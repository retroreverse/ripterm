/* History pg up. */

extern long HistoryList;
extern int HistoryRows;
extern char far *HistoryPos;

int far EarlierPage() { }
int far DrawHistory() { }

void far HistoryPgUp(void)
{
    if (((long)HistoryRows) < HistoryList && (*(long far *)(HistoryPos + 4))
        && EarlierPage()) {
        DrawHistory();
    }
}
