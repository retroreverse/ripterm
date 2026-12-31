/* History down. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern int HistoryRows;  /* History rows shared across routines */
extern int HistoryCols;  /* History cols shared across routines */
extern char ScrollbkFmt8080S[];  /* Format template for HistoryDown */
extern int MaxX;  /* Maximum x shared across routines */
extern long HistoryPos;  /* History position shared across routines */
extern int far bar();
extern int far setfillstyle();
extern int far sprintf();
extern long far ListForward();
extern int far ShowMouse();
extern int far HideMouse();
extern int far TrimRight();

/* Local call target for BCC. The object joiner resolves HistoryInk in its own module. */
int far HistoryInk() { }
/* Local call target for BCC. The object joiner resolves HistoryText in its own module. */
int far HistoryText() { }
/* Local call target for BCC. The object joiner resolves ScrollHistory in its own module. */
int far ScrollHistory() { }

/* Handle history down. Uses HideMouse and ShowMouse. */
void far HistoryDown(void)
{
    char far *node;  /* Result from ListForward */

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
