/* Move the text up and blank the exposed row. */

extern char TextLeft;
extern char TextCols;
extern char ScrollTop;
extern char ScrollBottom;
extern char FontNumber;
extern char FontSteps[];
extern int StatusVisible;
extern int ScrollStep;
extern int MaxY;
extern int MaxX;
extern int far ColPixels();
extern int far RowPixels();
extern int far CellHeight();
extern int far ShowMouse();
extern int far HideMouse();

int far MoveRowsUp() { }

void far ScrollUp(int paper)
{
    int left, right, remainder;
    int top;
    int bottom;
    int rows;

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
