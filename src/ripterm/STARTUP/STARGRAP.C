/* Start graphics. */

extern int GraphicsMode;  /* Graphics mode shared across routines */
extern char RipPalette[];  /* RIP palette shared across routines */
extern char StartupTxtFonts[];  /* Display text for InitTerminal */
extern char StartGraphicsData[];  /* Referenced by StartGraphics */
extern char StartupTxtF[];  /* Display text for StartGraphics */
extern char StartupTxtFillOff[];  /* Display text for StartGraphics */
extern int MouseEnabled;  /* Mouse enabled shared across routines */
extern char SavedPalette[];  /* Saved palette shared across routines */
extern int MenuCharWidth;  /* Menu character width shared across routines */
extern int MenuHeight;  /* Menu height shared across routines */
extern int ScreenColors;  /* Referenced by StartGraphics */
extern int MaxColor;  /* Shared by InitPen and StartGraphics */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far clrscr();
extern int far getmaxcolor();
extern int far getmaxx();
extern int far getmaxy();
extern int far gotoxy();
extern long far grapherrormsg();
extern int far graphresult();
extern int far initgraph();
extern int far movmem();
extern int far setlinestyle();
extern int far textheight();
extern int far textwidth();
extern int far SystemFace();
extern int far ErrorBox();

/* Start graphics. Calls ErrorBox and SystemFace. */
int far StartGraphics(int value)
{
    int value2;  /* Result from graphresult */
    long offset;  /* Displacement */

    offset = 196609L;
    initgraph(((char far *)&offset + 2), (char far *)&offset, StartupTxtFonts);
    value2 = graphresult();
    if (value2) {
        clrscr();
        gotoxy(1, 2);
        ErrorBox(StartGraphicsData, grapherrormsg(value2));
        return 0;
    }
    GraphicsMode = 1;
    SystemFace();
    setlinestyle(0, 1, 1);
    MouseEnabled = 0;
    MaxColor = getmaxcolor();
    MaxX = getmaxx();
    MaxY = getmaxy();
    MenuCharWidth = textwidth(StartupTxtF);
    ScreenColors = textwidth(StartupTxtFillOff);
    MenuHeight = textheight(StartupTxtFillOff);
    if (value) {
        movmem(RipPalette, SavedPalette, 32);
    }
    return 1;
}
