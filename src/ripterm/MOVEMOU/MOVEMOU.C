/* Pointer placement. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far SetMousePos();

/* Move mouse. Calls SetMousePos. */
void far MoveMouse(long point)
{
    if (MouseInstalled) {
        SetMousePos(point);
    }
}
