/* Mouse row. */

extern char TextTop;
extern int far CellHeight();
extern int far ScreenY();

int far MouseRow(int y)
{
    return (y - (ScreenY(0, TextTop))) / (CellHeight());
}
