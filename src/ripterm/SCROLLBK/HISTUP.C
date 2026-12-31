/* History up. */

extern long MessageBuf;
extern int HistoryRows;
extern int HistoryCols;
extern char ScrollbkFmt8080S[];
extern int MaxX;
extern char far *HistoryPos;
extern int far bar();
extern int far setfillstyle();
extern int far sprintf();
extern int far ShowMouse();
extern int far HideMouse();
extern int far TrimRight();
extern int far ScrollHistoryBack();

int far HistoryInk() { }
int far HistoryText() { }

void far HistoryUp(void)
{
    HideMouse();
    HistoryInk(7);
    ScrollHistoryBack(1, 0, HistoryCols, MaxX, (HistoryCols + ((HistoryRows -
        1) << 3)) - 1);
    setfillstyle(1, 0);
    bar(0, HistoryCols, MaxX, HistoryCols + 7);
    sprintf(MessageBuf, ScrollbkFmt8080S, (*(long far *)((*(char far * far
        *)(HistoryPos + 8)) + 4)));
    TrimRight(MessageBuf);
    HistoryText(0, HistoryCols, MessageBuf);
    ShowMouse();
}
