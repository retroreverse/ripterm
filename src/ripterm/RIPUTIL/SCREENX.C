/* Screen x. */

/* Local call target for BCC. The object joiner resolves CellWidth in its own module. */
int far CellWidth() { }

/* Determine the screen x. Calls CellWidth. */
int far ScreenX(int col, int origin)
{
    return ((CellWidth()) * origin) + ((CellWidth()) * col);
}
