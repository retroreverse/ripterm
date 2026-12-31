/* Move the text up and blank the exposed row. */

extern char TextLeft;  /* Text left shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char ScrollTop;  /* Scroll top shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern char FontNumber;  /* Font number shared across routines */
extern char FontSteps[];  /* Font steps shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern int ScrollStep;  /* Scroll step shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far ColPixels();
extern int far RowPixels();
extern int far CellHeight();
extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves MoveRowsUp in its own module. */
int far MoveRowsUp() { }

/* Move the text up and blank the exposed row. Uses ColPixels and ShowMouse. */
void far ScrollUp(int paper)
{
    int left, right, remainder;  /* Result from ColPixels, Local copy of MaxX, Remainder */
    int top;  /* Top */
    int bottom;  /* Local copy of MaxY */
    int rows;  /* Rows */

    rows = (ScrollBottom - ScrollTop) + 1;
    ScrollStep = (*(int *)&FontSteps[FontNumber << 1]);
    left = ColPixels(TextLeft);
    top = (RowPixels(ScrollTop)) + (CellHeight());
    right = (ColPixels(TextLeft + TextCols)) - 1;
    bottom = ((RowPixels(ScrollBottom)) + (CellHeight())) - 1;
    if (StatusVisible && (MaxY - 13) <= bottom) {
        rows--;  /* leave room for the status bar */
        bottom -= ScrollStep;
    }
    if ((remainder = left % 8)) {
        left -= remainder;
    }
    if ((remainder = right % 8)) {
        right += 8 - remainder;
    }
    if (left < 0) {
        left = 0;
    }
    if (right > MaxX) {
        right = MaxX;
    }
    if (top < 0) {
        top = 0;
    }
    if (bottom > MaxY) {
        bottom = MaxY;
    }
    HideMouse();
    if (rows == 1) {
        MoveRowsUp(0, left, top, right, bottom, 1, paper);
    } else {
        MoveRowsUp(0, left, top, right, bottom, 0, paper);
    }
    ShowMouse();
    ScrollStep = 8;
}
