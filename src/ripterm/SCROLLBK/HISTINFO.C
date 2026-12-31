/* History info. */

extern long HistoryList;
extern long HistoryUsed;
extern char ScrollbkFmtScrollbackLinesLd[];
extern int far Message();

void far HistoryInfo(void)
{
    Message(-1, ScrollbkFmtScrollbackLinesLd, HistoryList, HistoryUsed);
}
