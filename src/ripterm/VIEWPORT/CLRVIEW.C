/* Clear view. */

extern int PenColor;
extern int far clearviewport();
extern int far setcolor();
extern int far setlinestyle();
extern int far ShowMouse();
extern int far HideMouse();

void far ClearView(void)
{
    setcolor(0);
    HideMouse();
    clearviewport();
    setlinestyle(0, 1, 1);
    ShowMouse();
    setcolor(PenColor);
}
