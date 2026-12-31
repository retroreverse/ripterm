/* Frame status. */

extern int PenColor;  /* Pen color shared across routines */
extern int StatusValue;  /* Status value shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far RaiseEdge();
extern int far ShowMouse();
extern int far HideMouse();

/* Handle frame status. Uses HideMouse and ShowMouse. */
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
