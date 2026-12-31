/* Start graphics. */

extern int GraphicsMode;
extern char RipPalette[];
extern char StartupTxtFonts[];
extern char StartGraphicsData[];
extern char StartupTxtF[];
extern char StartupTxtFillOff[];
extern int MouseEnabled;
extern char SavedPalette[];
extern int MenuCharWidth;
extern int MenuHeight;
extern int ScreenColors;
extern int MaxColor;
extern int MaxY;
extern int MaxX;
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

int far StartGraphics(int value)
{
    int value2;
    long offset;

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
