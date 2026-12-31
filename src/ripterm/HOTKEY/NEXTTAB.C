/* Scan right for a tab stop within the text window. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char TextCols;  /* Text cols shared across routines */
extern char TabStops[];  /* Tab stops shared across routines */

/* Scan right for a tab stop within the text window. Called by TermChar. */
int far NextTab(void)
{
    int i;

    if (CursorCol >= 100) {
        return -1;
    }
    i = CursorCol;
    while (TextCols > i && i < 100) {
        if (CursorCol != i && (TabStops[i]) != 0) {
            return i;
        }
        i++;
    }
    return TextCols - 1;
}
