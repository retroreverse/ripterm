/* History info. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryUsed;  /* History used shared across routines */
extern char ScrollbkFmtScrollbackLinesLd[];  /* Format template for HistoryInfo */
extern int far Message();

/* Handle history info. Calls Message. */
void far HistoryInfo(void)
{
    Message(-1, ScrollbkFmtScrollbackLinesLd, HistoryList, HistoryUsed);
}
