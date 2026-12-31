/* Mouse column. */

extern char TextLeft;  /* Text left shared across routines */
extern int far CellWidth();
extern int far ScreenX();

/* Determine the mouse column. Calls ScreenX and CellWidth. */
int far MouseColumn(int x)
{
    return (x - (ScreenX(0, TextLeft))) / (CellWidth());
}
