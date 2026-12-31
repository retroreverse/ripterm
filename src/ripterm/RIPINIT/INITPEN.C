/* Set the default colors, pen and fill pattern. */

extern int PenColor, FillColor, TextColor, FillStyle, TextFace, WriteMode;
extern int LineStyle, LineWidth, LineMask, MaxColor;
extern char FillPattern[];
extern void far SetCharSize(int);
extern void far setmem(void *, unsigned, char);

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
