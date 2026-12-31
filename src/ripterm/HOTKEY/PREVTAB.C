/* Scan left for a tab stop within the text window. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char TabStops[];  /* Tab stops shared across routines */

/* Scan left for a tab stop within the text window. Called by DoEscape. */
int far PrevTab(void)
{
    int i;

    if (CursorCol >= 100) {
        return -1;
    }
    i = CursorCol;
    while (i >= 0) {
        if (CursorCol != i && (TabStops[i]) != 0) {
            return i;
        }
        i--;
    }
    return 0;
}
