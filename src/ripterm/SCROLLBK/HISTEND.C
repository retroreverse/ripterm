/* History end. */

extern long HistoryList;
extern int HistoryRows;

int far HistoryBottom() { }
int far DrawHistory() { }

void far HistoryEnd(void)
{
    if (((long)HistoryRows) < HistoryList && HistoryBottom()) {
        DrawHistory();
    }
}
