/* Set line, text and fill attributes for the next command. */

extern int PenColor;  /* Pen color shared across routines */
extern int FillColor;  /* Fill color shared across routines */
extern int FillStyle;  /* Fill style shared across routines */
extern int TextFace;  /* Text face shared across routines */
extern int CharSize;  /* Character size shared across routines */
extern int TextDir;  /* Shared by ApplyPen and RipCommand */
extern int WriteMode;  /* Write mode shared across routines */
extern int LineStyle;  /* Line style shared across routines */
extern int LineWidth;  /* Line width shared across routines */
extern int LineMask;  /* Line mask shared across routines */
extern char FillPattern[];  /* Fill pattern shared across routines */
extern int far setcolor();
extern int far setfillpattern();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far settextstyle();
extern int far setwritemode();
extern int far JustifyLeft();

/* Set line, text and fill attributes for the next command. */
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
