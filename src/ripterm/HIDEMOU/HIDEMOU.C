/* Hide the mouse pointer. */

extern int MouseVisible;  /* Mouse visible shared across routines */
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far PointerOff();

/* Hide mouse. Calls PointerOff. */
int far HideMouse(void)
{
    if (MouseInstalled && MouseVisible) {
        PointerOff();
        MouseVisible = 0;
        return 1;
    }
    return 0;
}
