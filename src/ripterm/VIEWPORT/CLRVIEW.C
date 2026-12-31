/* Clear view. */

extern int PenColor;  /* Pen color shared across routines */
extern int far clearviewport();
extern int far setcolor();
extern int far setlinestyle();
extern int far ShowMouse();
extern int far HideMouse();

/* Clear view. Calls HideMouse and ShowMouse. */
void far ClearView(void)
{
    setcolor(0);
    HideMouse();
    clearviewport();
    setlinestyle(0, 1, 1);
    ShowMouse();
    setcolor(PenColor);
}
