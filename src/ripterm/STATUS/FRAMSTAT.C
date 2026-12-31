/* Frame status. */

extern int PenColor;
extern int StatusValue;
extern int MaxY;
extern int MaxX;
extern int far bar();
extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far RaiseEdge();
extern int far ShowMouse();
extern int far HideMouse();

void far FrameStatus(void)
{
    if (StatusValue) {
        HideMouse();
        setfillstyle(1, 7);
        bar(1, MaxY - 12, MaxX - 1, MaxY);
        RaiseEdge(1, MaxY - 12, MaxX - 1, MaxY, 1, 1);
        setcolor(8);
        line(1, MaxY - 12, MaxX - 1, MaxY - 12);
        line(1, MaxY - 12, 1, MaxY);
        setcolor(15);
        line(1, MaxY, MaxX - 1, MaxY);
        line(MaxX - 1, MaxY - 12, MaxX - 1, MaxY);
        setcolor(PenColor);
        ShowMouse();
    }
}
