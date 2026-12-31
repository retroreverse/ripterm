/* End graphics. */

extern int GraphicsMode;
extern long EndGraphicsBuf;
extern int MaxY;
extern int MaxX;
extern int far clearviewport();
extern int far closegraph();
extern int far clrscr();
extern int far farfree();
extern int far gotoxy();
extern int far setviewport();
extern int far HideMouse();
extern int far Quit();

void far EndGraphics(int value)
{
    HideMouse();
    setviewport(0, 0, MaxX, MaxY, 1);
    clearviewport();
    closegraph();
    if (EndGraphicsBuf) {
        farfree(EndGraphicsBuf);
    }
    EndGraphicsBuf = 0L;
    GraphicsMode = 0;
    clrscr();
    gotoxy(1, 2);
    Quit(value);
}
