/* Locate the caret within the text window. */

extern char CursorCol, CursorRow, TextLeft, TextTop, TextCols;  /* Used together in CaretRect */
extern int far CellWidth();
extern int far CellHeight();

/* Locate the caret within the text window. Calls CellWidth and CellHeight. */
void far CaretRect(int far *x, int far *y)
{
    register int col;  /* Column number */

    col = CursorCol >= TextCols ? TextCols - 1 : CursorCol;
    *x = CellWidth() * TextLeft + CellWidth() * col;
    *y = CellHeight() * TextTop + CellHeight() * CursorRow;
}
