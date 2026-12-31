/* History pg dn. */

extern long HistoryList;
extern int HistoryRows;

int far LaterPage() { }
int far DrawHistory() { }

void far HistoryPgDn(void)
{
    if (((long)HistoryRows) < HistoryList && LaterPage()) {
        DrawHistory();
    }
}
