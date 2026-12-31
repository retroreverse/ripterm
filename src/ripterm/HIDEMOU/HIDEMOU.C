/* Hide the mouse pointer. */

extern int MouseVisible;
extern int MouseInstalled;
extern int far PointerOff();

int far HideMouse(void)
{
    if (MouseInstalled && MouseVisible) {
        PointerOff();
        MouseVisible = 0;
        return 1;
    }
    return 0;
}
