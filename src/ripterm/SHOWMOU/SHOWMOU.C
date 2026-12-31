/* Show the mouse pointer. */

extern int MouseVisible;  /* Mouse visible shared across routines */
extern int MouseEnabled;  /* Mouse enabled shared across routines */
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far PointerOn();

/* Show mouse. Calls PointerOn. */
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
