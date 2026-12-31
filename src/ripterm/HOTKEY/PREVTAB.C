/* Scan left for a tab stop within the text window. */

extern char CursorCol;
extern char TabStops[];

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
