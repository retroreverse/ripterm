/* Pointer switch. */

extern int MouseInstalled;
extern int far ShowMouse();
extern int far HideMouse();

void far MouseSwitch(int visible)
{
    if (MouseInstalled) {
        if (visible) {
            ShowMouse();
        } else {
            HideMouse();
        }
    }
}
