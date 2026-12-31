/* Insert lines within the scroll region. */

extern char Vt102;
extern char CursorRow;
extern char TextLeft;
extern char TextRight;
extern char TextTop;
extern char TextRows;
extern char ScrollTop;
extern char ScrollBottom;
extern char far *AnsiState;
extern int far BeginPaint();
extern int far EndPaint();
extern int far ScrollDown();

void far InsertLines(int count)
{
    int i;
    int top;
    int row;
    int rows;

    if (!TextLeft && !TextRight)
        return;
    if (CursorRow + TextTop < ScrollTop)
        return;
    if (CursorRow + TextTop > ScrollBottom)
        return;
    BeginPaint();
    top = ScrollTop;
    row = CursorRow;
    rows = TextRows;
    ScrollTop = CursorRow + TextTop;
    i = 0;
    for (; i < count; i++) {
        if (Vt102 != 0) {
            ScrollDown(0);
        } else {
            ScrollDown((*(int far *)(AnsiState + 6)));
        }
    }
    CursorRow = ((char)row);
    ScrollTop = ((char)top);
    TextRows = ((char)rows);
    EndPaint();
}
