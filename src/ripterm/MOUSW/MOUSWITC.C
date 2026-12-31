/* Pointer switch. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far ShowMouse();
extern int far HideMouse();

/* Switch mouse. Calls ShowMouse and HideMouse. */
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
