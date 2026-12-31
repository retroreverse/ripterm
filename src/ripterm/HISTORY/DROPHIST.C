/* Drop history. */

extern char HistoryList[];  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern long HistoryUsed;  /* History used shared across routines */
extern long HistoryLimit;  /* History limit shared across routines */
extern int far farfree();
extern int far HistorySize();
extern int far ListDelete();

/* Drop history. Calls HistorySize and ListDelete. */
int far DropHistory(int force)
{
    char far *node;  /* Node */
    char far *line;  /* Current line */

    node = (*(char far * *)&HistoryHead);
    if (node && ((HistoryLimit + (-80L)) <= HistoryUsed || force)) {
        HistorySize((-((long)(unsigned)((*(int far *)(*(char far * far
            *)(node + 8))) + 21))));
        line = (*(char far * far *)(node + 8));
        if (line && (*(long far *)(line + 4))) {
            farfree((*(long far *)(line + 4)));
        }
        ListDelete(HistoryList, HistoryHead, 1);
        return 1;
    }
    return 0;
}
