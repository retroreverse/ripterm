/* Select row. */

extern int far ShowMouse();
extern int far HideMouse();
extern int far ShowButton();

/* Select row. Uses HideMouse and ShowMouse. */
void far SelectRow(long entry, int slot, char far *flags, long source)
{
    (*(char far *)(flags + (slot * 56) + 28)) = 1;
    HideMouse();
    ShowButton(entry, slot, flags);
    ShowMouse();
    if (source) {
        ((int (far *)())source)(entry);
    }
    (*(char far *)(flags + (slot * 56) + 28)) = 0;
    HideMouse();
    ShowButton(entry, slot, flags);
    ShowMouse();
}
