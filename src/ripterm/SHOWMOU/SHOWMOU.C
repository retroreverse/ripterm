/* Show the mouse pointer. */

extern int MouseVisible;
extern int MouseEnabled;
extern int MouseInstalled;
extern int far PointerOn();

int far ShowMouse(void)
{
    if (MouseInstalled) {
        if (!MouseEnabled) return 0;
        else if (!MouseVisible) {
            PointerOn();
            MouseVisible = 1;
            return 1;
        } else return 0;
    } else return 0;
}
