/* Set line, text and fill attributes for the next command. */

extern int PenColor;
extern int FillColor;
extern int FillStyle;
extern int TextFace;
extern int CharSize;
extern int TextDir;
extern int WriteMode;
extern int LineStyle;
extern int LineWidth;
extern int LineMask;
extern char FillPattern[];
extern int far setcolor();
extern int far setfillpattern();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far settextstyle();
extern int far setwritemode();
extern int far JustifyLeft();

void far ApplyPen(void)
{
    setlinestyle(LineStyle, LineMask, LineWidth);
    setcolor(PenColor);
    setwritemode(WriteMode);
    settextstyle(TextFace, TextDir, CharSize);
    JustifyLeft();
    if (FillStyle == 12) {
        setfillpattern(FillPattern, FillColor);
    } else {
        setfillstyle(FillStyle, FillColor);
    }
}
