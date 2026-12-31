/* Blank cell. */

extern int EditWidth;
extern int EditHeight;
extern int far FillPanel();

void far BlankCell(long point, int color)
{
    FillPanel(point, EditWidth, EditHeight + 1, color, color, 1);
}
