/* Insert lines within the scroll region. */

extern char Vt102;  /* VT 102 shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextRows;  /* Text rows shared across routines */
extern char ScrollTop;  /* Scroll top shared across routines */
extern char ScrollBottom;  /* Scroll bottom shared across routines */
extern char far *AnsiState;  /* ANSI state shared across routines */
extern int far BeginPaint();
extern int far EndPaint();
extern int far ScrollDown();

/* Insert lines within the scroll region. Uses BeginPaint and EndPaint. */
void far InsertLines(int count)
{
    int i;
    int top;  /* Local copy of ScrollTop */
    int row;  /* Local copy of CursorRow */
    int rows;  /* Local copy of TextRows */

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
