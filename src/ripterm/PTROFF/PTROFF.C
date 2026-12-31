/* Disable driver cursor. */

extern int DriverCursor;  /* Shared by PointerOff and PointerOn */
extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far MouseCall();

/* Handle pointer off. Calls MouseCall. */
void far PointerOff(void)
{
    if (MouseInstalled) {
        if (DriverCursor) {
            MouseCall(2);
        }
        DriverCursor = 0;
    }
}
