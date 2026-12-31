/* Enable driver cursor. */

extern int DriverCursor;  /* Shared by PointerOff and PointerOn */
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far MouseCall();

/* Handle pointer on. Calls MouseCall. */
void far PointerOn(void)
{
    if (MouseInstalled) {
        if (!DriverCursor) {
            MouseCall(1);
        }
        DriverCursor = 1;
    }
}
