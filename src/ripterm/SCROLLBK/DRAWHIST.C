/* Draw history. */

extern int HistoryRows;  /* History rows shared across routines */
extern int HistoryCols;  /* History cols shared across routines */
extern long HistoryPos;  /* History position shared across routines */
extern char far *DrawHistoryPtr2;  /* Referenced by DrawHistory */
extern int DrawHistoryValue2;  /* Referenced by DrawHistory */
extern int DrawHistoryValue;  /* Referenced by DrawHistory */
extern long DrawHistoryPtr;  /* Referenced by DrawHistory */
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves ClearHistoryView in its own
   module. */
int far ClearHistoryView() { }
/* Local call target for BCC. The object joiner resolves HistoryInk in its own module. */
int far HistoryInk() { }
/* Local call target for BCC. The object joiner resolves HistoryText in its own module. */
int far HistoryText() { }

/* Draw history. Uses HideMouse and ShowMouse. */
void far DrawHistory(void)
{
    HideMouse();
    ClearHistoryView();
    HistoryInk(7);
    DrawHistoryPtr2 = (*(char far * *)&HistoryPos);
    DrawHistoryValue2 = HistoryCols;
    DrawHistoryValue = 0;
    while (DrawHistoryValue < HistoryRows && DrawHistoryPtr2) {
        DrawHistoryPtr = (*(long far *)((*(char far * far *)(DrawHistoryPtr2
            + 8)) + 4));
        DrawHistoryPtr2 = (*(char far * far *)DrawHistoryPtr2);
        HistoryText(0, DrawHistoryValue2, DrawHistoryPtr);
        DrawHistoryValue++;
        DrawHistoryValue2 += 8;
    }
    ShowMouse();
}
