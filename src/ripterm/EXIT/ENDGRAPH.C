/* End graphics. */

extern int GraphicsMode;  /* Graphics mode shared across routines */
extern long EndGraphicsBuf;  /* Working buffer used by EndGraphics */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far clearviewport();
extern int far closegraph();
extern int far clrscr();
extern int far farfree();
extern int far gotoxy();
extern int far setviewport();
extern int far HideMouse();
extern int far Quit();

/* End graphics. Calls HideMouse and Quit. */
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
