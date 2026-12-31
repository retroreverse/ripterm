/* Clear the text window through the cursor. */

extern char Vt102;
extern char CursorCol;
extern char CursorRow;
extern char TextLeft;
extern char TextTop;
extern char TextCols;
extern char far *AnsiState;
extern int far bar();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far BeginPaint();
extern int far EndPaint();

int far BackFill() {}

void far EraseLine(void)
{
    int row;
    register int last;
    int color;

    BeginPaint();
    color = (*(int far *)(AnsiState + 6));
    if (Vt102 != 0) {
        (*(int far *)(AnsiState + 6)) = 0;
    }
    BackFill((*(int far *)(AnsiState + 6)));
    row = 0;
    while ((last = CursorRow) > row) {
        bar(ScreenX(0, TextLeft), ScreenY(row, TextTop),
            ((ScreenX(TextCols - 1, TextLeft)) + (CellWidth())) - 1,
            ((ScreenY(row, TextTop)) + (CellHeight())) - 1);
        row++;
    }
    bar(ScreenX(0, TextLeft), ScreenY(0, TextTop),
        ((ScreenX(CursorCol, TextLeft)) + (CellWidth())) - 1,
        ((ScreenY(last, TextTop)) + (CellHeight())) - 1);
    (*(int far *)(AnsiState + 6)) = color;
    EndPaint();
}
