/* Clear the text window through the cursor. */

extern char Vt102;  /* VT 102 shared across routines */
extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char far *AnsiState;  /* ANSI state shared across routines */
extern int far bar();
extern int far CellHeight();
extern int far CellWidth();
extern int far ScreenX();
extern int far ScreenY();
extern int far BeginPaint();
extern int far EndPaint();

/* Local call target for BCC. The object joiner resolves BackFill in its own module. */
int far BackFill() {}

/* Clear the text window through the cursor. Uses BeginPaint and EndPaint. */
void far EraseLine(void)
{
    int row;  /* Passed to ScreenY */
    register int last;  /* Passed to ScreenY */
    int color;  /* Display color */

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
