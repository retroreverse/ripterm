/* Earlier page. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */
extern int far ListPrev();
extern long far ListBack();

/* Local call target for BCC. The object joiner resolves HistoryTop in its own module. */
int far HistoryTop() { }

/* Determine the earlier page. Uses ListPrev and HistoryTop. */
int far EarlierPage(void)
{
    if (!HistoryHead || ((long)HistoryRows) >= HistoryList || !HistoryPos ||
        !(*(long far *)(HistoryPos + 4))) {
        return 0;
    }
    if (ListPrev(HistoryPos, HistoryRows)) {
        HistoryPos = (char far *)ListBack(HistoryPos, (long)HistoryRows);
    } else {
        HistoryTop();
    }
    return 1;
}
