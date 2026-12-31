/* History pg up. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */

/* Local call target for BCC. The object joiner resolves EarlierPage in its own module. */
int far EarlierPage() { }
/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }

/* Handle history pg up. Calls EarlierPage and DrawHistory. */
void far HistoryPgUp(void)
{
    if (((long)HistoryRows) < HistoryList && (*(long far *)(HistoryPos + 4))
        && EarlierPage()) {
        DrawHistory();
    }
}
