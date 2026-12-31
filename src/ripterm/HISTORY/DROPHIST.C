/* Drop history. */

extern char HistoryList[];
extern long HistoryHead;
extern long HistoryUsed;
extern long HistoryLimit;
extern int far farfree();
extern int far HistorySize();
extern int far ListDelete();

int far DropHistory(int force)
{
    char far *node;
    char far *line;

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
