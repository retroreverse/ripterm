/* History up. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern int HistoryRows;  /* History rows shared across routines */
extern int HistoryCols;  /* History cols shared across routines */
extern char ScrollbkFmt8080S[];  /* Format template for HistoryDown */
extern int MaxX;  /* Maximum x shared across routines */
extern char far *HistoryPos;  /* History position shared across routines */
extern int far bar();
extern int far setfillstyle();
extern int far sprintf();
extern int far ShowMouse();
extern int far HideMouse();
extern int far TrimRight();
extern int far ScrollHistoryBack();

/* Local call target for BCC. The object joiner resolves HistoryInk in its own module. */
int far HistoryInk() { }
/* Local call target for BCC. The object joiner resolves HistoryText in its own module. */
int far HistoryText() { }

/* Handle history up. Uses HideMouse and ShowMouse. */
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
