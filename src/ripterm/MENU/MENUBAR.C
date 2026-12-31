/* Menu bar. */

extern int PenColor;  /* Pen color shared across routines */
extern int MenuHeight;  /* Menu height shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far setwritemode();
extern int far ShowMouse();
extern int far HideMouse();

/* Handle menu bar. Calls HideMouse and ShowMouse. */
void far MenuBar(void)
{
    HideMouse();
    setwritemode(0);
    setlinestyle(0, 1, 1);
    setfillstyle(1, 7);
    bar(0, 0, MaxX, MenuHeight + 7);
    setcolor(0);
    line(0, MenuHeight + 8, MaxX, MenuHeight + 8);
    setcolor(PenColor);
    ShowMouse();
}
