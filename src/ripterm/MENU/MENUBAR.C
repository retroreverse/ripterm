/* Menu bar. */

extern int PenColor;
extern int MenuHeight;
extern int MaxX;
extern int far bar();
extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far setwritemode();
extern int far ShowMouse();
extern int far HideMouse();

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
