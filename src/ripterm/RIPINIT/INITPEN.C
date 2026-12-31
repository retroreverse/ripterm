/* Set the default colors, pen and fill pattern. */

extern int PenColor, FillColor, TextColor, FillStyle, TextFace, WriteMode;  /* Used together in InitPen */
extern int LineStyle, LineWidth, LineMask, MaxColor;  /* Used together in InitPen */
extern char FillPattern[];  /* Fill pattern shared across routines */
extern void far SetCharSize(int);
extern void far setmem(void *, unsigned, char);

/* Set the default colors, pen and fill pattern. Calls SetCharSize. */
void far InitPen(void)
{
    setmem(FillPattern, 8, -1);
    SetCharSize('1');
    FillStyle = 1;
    PenColor = FillColor = MaxColor;
    TextFace = 0;
    TextColor = PenColor;
    WriteMode = 0;
    LineStyle = 0;
    LineWidth = 1;
    LineMask = 0;
}
