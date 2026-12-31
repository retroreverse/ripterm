/* Search history. */

extern long HistoryHead;
extern long HistoryPos;
extern long far FindNoCase();

long far SearchHistory(long line)
{
    char far *node;
    char far *line2;

    line2 = (*(char far * *)&HistoryPos);
    if (line) {
        if (!HistoryHead) {
            return 0L;
        resume:;
            node = (*(char far * far *)(line2 + 8));
            if (node && (*(long far *)(node + 4)) && FindNoCase((*(long far
                *)(node + 4)), line)) {
                return line2;
            }
            line2 = (*(char far * far *)line2);
        }
        if (line2) {
            goto resume;
        }
    }
    return 0L;
}
