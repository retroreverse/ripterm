/* Search history. */

extern long HistoryHead;  /* History head shared across routines */
extern long HistoryPos;  /* History position shared across routines */
extern long far FindNoCase();

/* Search history. Calls FindNoCase. */
long far SearchHistory(long line)
{
    char far *node;  /* Node */
    char far *line2;  /* Value returned to the caller */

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
