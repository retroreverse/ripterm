/* Screen y. */

int far CellHeight() { }

int far ScreenY(int row, int origin)
{
    return ((CellHeight()) * origin) + ((CellHeight()) * row);
}
