/* History pg dn. */

extern long HistoryList;  /* History list shared across routines */
extern int HistoryRows;  /* History rows shared across routines */

/* Local call target for BCC. The object joiner resolves LaterPage in its own module. */
int far LaterPage() { }
/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }

/* Handle history pg dn. Calls LaterPage and DrawHistory. */
void far HistoryPgDn(void)
{
    if (((long)HistoryRows) < HistoryList && LaterPage()) {
        DrawHistory();
    }
}
