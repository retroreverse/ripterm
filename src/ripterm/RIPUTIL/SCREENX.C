/* Screen x. */

int far CellWidth() { }

int far ScreenX(int col, int origin)
{
    return ((CellWidth()) * origin) + ((CellWidth()) * col);
}
