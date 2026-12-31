/* Show rows. */

extern int far ShowMouse();
extern int far HideMouse();

int far PaintRows() { }

void far ShowRows(long entry)
{
    HideMouse();
    PaintRows(entry);
    ShowMouse();
}
