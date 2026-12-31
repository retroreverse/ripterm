/* Full screen pointer range. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far LimitX();
extern int far LimitY();

/* Free mouse. Calls LimitX and LimitY. */
void far FreeMouse(void)
{
    if (MouseInstalled) {
        LimitX(0, MaxX);
        LimitY(0, MaxY);
    }
}
