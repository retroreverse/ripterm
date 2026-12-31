/* Screen y. */

/* Local call target for BCC. The object joiner resolves CellHeight in its own module. */
int far CellHeight() { }

/* Determine the screen y. Calls CellHeight. */
int far ScreenY(int row, int origin)
{
    return ((CellHeight()) * origin) + ((CellHeight()) * row);
}
