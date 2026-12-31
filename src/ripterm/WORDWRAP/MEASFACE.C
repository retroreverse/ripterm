/* Measure face. */

extern int TextFace;  /* Text face shared across routines */
extern int CharSize;  /* Character size shared across routines */
extern int WrapActive;  /* Shared by MeasureFace and ResetMargins */
extern int WrapY;  /* Shared by MeasureFace and WrapText */
extern int WrapLeft;  /* Wrap left shared across routines */
extern int WrapTop;  /* Shared by MeasureFace and ResetMargins */
extern int WrapRight;  /* Shared by MeasureFace and ResetMargins */
extern int WrapBottom;  /* Shared by MeasureFace and ResetMargins */
extern int WrapWidth;  /* Shared by MeasureFace and WrapText */
extern int WrapHeight;  /* Referenced by MeasureFace */
extern int WrapRows;  /* Referenced by MeasureFace */
extern int WrapCharWidth;  /* Referenced by MeasureFace */
extern int WrapCharHeight;  /* Shared by MeasureFace and WrapText */
extern char WordwrapTxtW[];  /* Display text for MeasureFace */
extern int far settextstyle();
extern int far textheight();
extern int far textwidth();
extern int far JustifyLeft();

/* Handle measure face. Calls JustifyLeft. */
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
