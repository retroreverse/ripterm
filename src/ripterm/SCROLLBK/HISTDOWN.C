/* History down. */

extern long MessageBuf;
extern int HistoryRows;
extern int HistoryCols;
extern char ScrollbkFmt8080S[];
extern int MaxX;
extern long HistoryPos;
extern int far bar();
extern int far setfillstyle();
extern int far sprintf();
extern long far ListForward();
extern int far ShowMouse();
extern int far HideMouse();
extern int far TrimRight();

int far HistoryInk() { }
int far HistoryText() { }
int far ScrollHistory() { }

void far HistoryDown(void)
{
    char far *node;

    HideMouse();
    HistoryInk(7);
    setfillstyle(1, 0);
    ScrollHistory(1, 0, HistoryCols + 8, MaxX, (HistoryCols + ((HistoryRows -
        1) << 3)) + 7);
    bar(0, HistoryCols + ((HistoryRows - 1) << 3), MaxX, (HistoryCols +
        ((HistoryRows - 1) << 3)) + 7);
    node = (char far *)ListForward(HistoryPos, (((long)HistoryRows) + (-1L)));
    if (node && (*(long far *)(node + 8)) && (*(long far *)((*(char far * far
        *)(node + 8)) + 4))) {
        sprintf(MessageBuf, ScrollbkFmt8080S, (*(long far *)((*(char far *
            far *)(node + 8)) + 4)));
        TrimRight(MessageBuf);
        HistoryText(0, HistoryCols + ((HistoryRows - 1) << 3), MessageBuf);
    }
    ShowMouse();
}
