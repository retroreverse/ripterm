/* Free history. */

extern char HistoryList[];  /* History list shared across routines */
extern char far *HistoryHead;  /* History head shared across routines */
extern long HistoryUsed;  /* History used shared across routines */
extern int far farfree();
extern int far ListDelete();

/* Free history. Calls ListDelete. */
void far FreeHistory(void)
{
    char far *node;  /* Node */

    for (; HistoryHead; ListDelete(HistoryList, HistoryHead, 1)) {
        node = (*(char far * far *)(HistoryHead + 8));
        if (node && (*(long far *)(node + 4))) {
            farfree((*(long far *)(node + 4)));
        }
    }
    HistoryUsed = 0L;
}
