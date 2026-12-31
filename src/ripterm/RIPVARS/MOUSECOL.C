/* Mouse column. */

extern char TextLeft;
extern int far CellWidth();
extern int far ScreenX();

int far MouseColumn(int x)
{
    return (x - (ScreenX(0, TextLeft))) / (CellWidth());
}
