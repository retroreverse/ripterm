/* History next. */

extern long HistoryList;
extern int HistoryRows;

int far LaterLine() { }
int far HistoryDown() { }

void far HistoryNext(void)
{
    if (((long)HistoryRows) < HistoryList && LaterLine()) {
        HistoryDown();
    }
}
