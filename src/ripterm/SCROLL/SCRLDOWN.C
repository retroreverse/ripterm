/* Move the text down and blank the exposed row. */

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
extern int far bar();
extern int far setfillstyle();
extern int far ColPixels();
extern int far RowPixels();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far ShowMouse();
extern int far HideMouse();

int far FillPlanes() { }
int far MoveRowsDown() { }

void far ScrollDown(int paper)
{
    int left, right, remainder;
    int top;
    int bottom;

    ScrollStep = (*(int *)&FontSteps[FontNumber << 1]);
    left = ColPixels(TextLeft);
    top = RowPixels(ScrollTop);
    right = (ColPixels(TextLeft + TextCols)) - 1;
    bottom = ((RowPixels(ScrollBottom - 1)) + (CellHeight())) - 1;
    if (StatusVisible && (bottom + ScrollStep) >= (MaxY - 13)) {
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
    if (ScrollTop < ScrollBottom) {
        MoveRowsDown(0, left, top, right, bottom, ScrollStep);
    }
    if (paper && (CellWidth()) == 7) {
        setfillstyle(1, paper);
        bar(ScreenX(0, TextLeft), ScreenY(0, ScrollTop), ((ScreenX(TextCols -
            1, TextLeft)) + (CellWidth())) - 1, ((ScreenY(0, ScrollTop)) +
            (CellHeight())) - 1);
    } else {
        FillPlanes(0, left, top, right, (top + ScrollStep) - 1, paper);
    }
    ShowMouse();
    ScrollStep = 8;
}
