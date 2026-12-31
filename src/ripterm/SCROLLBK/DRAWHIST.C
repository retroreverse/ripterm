/* Draw history. */

extern int HistoryRows;
extern int HistoryCols;
extern long HistoryPos;
extern char far *DrawHistoryPtr2;
extern int DrawHistoryValue2;
extern int DrawHistoryValue;
extern long DrawHistoryPtr;
extern int far ShowMouse();
extern int far HideMouse();

int far ClearHistoryView() { }
int far HistoryInk() { }
int far HistoryText() { }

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
