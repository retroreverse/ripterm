/* Mouse row. */

extern char TextTop;  /* Text top shared across routines */
extern int far CellHeight();
extern int far ScreenY();

/* Determine the mouse row. Calls ScreenY and CellHeight. */
int far MouseRow(int y)
{
    return (y - (ScreenY(0, TextTop))) / (CellHeight());
}
