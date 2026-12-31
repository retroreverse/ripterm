/* Measure face. */

extern int TextFace;
extern int CharSize;
extern int WrapActive;
extern int WrapY;
extern int WrapLeft;
extern int WrapTop;
extern int WrapRight;
extern int WrapBottom;
extern int WrapWidth;
extern int WrapHeight;
extern int WrapRows;
extern int WrapCharWidth;
extern int WrapCharHeight;
extern char WordwrapTxtW[];
extern int far settextstyle();
extern int far textheight();
extern int far textwidth();
extern int far JustifyLeft();

void far MeasureFace(int left, int top, int right, int bottom)
{
    settextstyle(TextFace, 0, CharSize);
    JustifyLeft();
    WrapActive = 1;
    WrapLeft = left;
    WrapTop = top;
    WrapRight = right;
    WrapBottom = bottom;
    WrapY = top;
    WrapWidth = (right - left) + 1;
    WrapHeight = (bottom - top) + 1;
    WrapCharWidth = textwidth(WordwrapTxtW);
    WrapCharHeight = textheight(WordwrapTxtW);
    WrapRows = WrapHeight / (WrapCharHeight + 3);
}
