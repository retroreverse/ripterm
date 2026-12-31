/* Pointer movement limits. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far LimitX();
extern int far LimitY();

/* Handle limit mouse. Calls LimitX and LimitY. */
void far LimitMouse(int left, int top, int right, int bottom)
{
    if (MouseInstalled) {
        LimitX(left, right);
        LimitY(top, bottom);
    }
}
