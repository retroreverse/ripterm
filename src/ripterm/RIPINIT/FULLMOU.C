/* Full mouse. */

extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far LimitMouse();

/* Handle full mouse. Calls LimitMouse. */
void far FullMouse(void)
{
    LimitMouse(0, 0, MaxX, MaxY);
}
