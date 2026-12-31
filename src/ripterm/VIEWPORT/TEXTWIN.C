/* Text window. */

extern char CursorCol;  /* Cursor column shared across routines */
extern char CursorRow;  /* Cursor row shared across routines */
extern char TextLeft;  /* Text left shared across routines */
extern char TextRight;  /* Text right shared across routines */
extern char TextTop;  /* Text top shared across routines */
extern char TextBottom;  /* Text bottom shared across routines */
extern int StatusVisible;  /* Status visible shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far clearviewport();
extern int far setfillstyle();
extern int far setviewport();
extern int far ColPixels();
extern int far RowPixels();
extern int far CellHeight();
extern int far CellWidth();
extern int far DrawStatus();
extern int far ResetAnsi();
extern int far ShowCaret();
extern int far ShowMouse();
extern int far HideMouse();

/* Handle text window. Uses HideMouse and ShowMouse. */
void far TextWindow(int value, int count)
{
    int i, pos, count2;  /* Local copy of MaxX, Count 2 */
    int temp;
    int temp2;

    HideMouse();
    ResetAnsi();
    i = ColPixels(TextLeft);
    temp = RowPixels(TextTop);
    pos = ((ColPixels(TextRight)) + (CellWidth())) - 1;
    temp2 = ((RowPixels(TextBottom)) + (CellHeight())) - 1;
    if (count) {
        if ((count2 = i % 8)) {
            i -= count2;
        }
        if ((count2 = pos % 8)) {
            pos += 8 - count2;
        }
    }
    if (i < 0) {
        i = 0;
    }
    if (pos > MaxX) {
        pos = MaxX;
    }
    if (!value) {
        if ((MaxY - 13) <= temp2 && StatusVisible) {
            setviewport(i, temp, pos, MaxY - 14, 1);
        } else {
            setviewport(i, temp, pos, temp2, 1);
        }
        clearviewport();
    } else {
        setfillstyle(1, value);
        if ((MaxY - 13) <= temp2 && StatusVisible) {
            bar(i, temp, pos, MaxY - 14);
        } else {
            bar(i, temp, pos, temp2);
        }
    }
    CursorCol = 0;
    CursorRow = 0;
    setviewport(0, 0, MaxX, MaxY, 1);
    ShowCaret();
    if ((MaxY - 13) > temp2 || !StatusVisible) {
        DrawStatus();
    }
    ShowMouse();
}
