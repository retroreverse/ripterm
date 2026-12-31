/* Show rows. */

extern int far ShowMouse();
extern int far HideMouse();

/* Local call target for BCC. The object joiner resolves PaintRows in its own module. */
int far PaintRows() { }

/* Show rows. Uses HideMouse and ShowMouse. */
void far ShowRows(long entry)
{
    HideMouse();
    PaintRows(entry);
    ShowMouse();
}
