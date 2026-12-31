/* Clear graphics. */

extern int MaxY;
extern int MaxX;
extern int far clearviewport();
extern int far setviewport();
extern int far DrawStatus();
extern int far ShowMouse();
extern int far HideMouse();

void far ClearGraphics(void)
{
    HideMouse();
    setviewport(0, 0, 639, 349, 1);
    clearviewport();
    setviewport(0, 0, MaxX, MaxY, 1);
    DrawStatus();
    ShowMouse();
}
