/* Disable driver cursor. */

extern int DriverCursor;
extern int MouseInstalled;
extern int far MouseCall();

void far PointerOff(void)
{
    if (MouseInstalled) {
        if (DriverCursor) {
            MouseCall(2);
        }
        DriverCursor = 0;
    }
}
