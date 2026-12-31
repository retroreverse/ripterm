/* Locate the caret within the text window. */

extern char CursorCol, CursorRow, TextLeft, TextTop, TextCols;
extern int far CellWidth();
extern int far CellHeight();

void far CaretRect(int far *x, int far *y)
{
    register int col;

    col = CursorCol >= TextCols ? TextCols - 1 : CursorCol;
    *x = CellWidth() * TextLeft + CellWidth() * col;
    *y = CellHeight() * TextTop + CellHeight() * CursorRow;
}
