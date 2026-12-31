/* Earlier page. */

extern long HistoryList;
extern long HistoryHead;
extern int HistoryRows;
extern char far *HistoryPos;
extern int far ListPrev();
extern long far ListBack();

int far HistoryTop() { }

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
