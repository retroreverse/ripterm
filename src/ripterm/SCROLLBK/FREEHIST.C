/* Free history. */

extern char HistoryList[];
extern char far *HistoryHead;
extern long HistoryUsed;
extern int far farfree();
extern int far ListDelete();

void far FreeHistory(void)
{
    char far *node;

    for (; HistoryHead; ListDelete(HistoryList, HistoryHead, 1)) {
        node = (*(char far * far *)(HistoryHead + 8));
        if (node && (*(long far *)(node + 4))) {
            farfree((*(long far *)(node + 4)));
        }
    }
    HistoryUsed = 0L;
}
