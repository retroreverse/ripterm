/* Enable driver cursor. */

extern int DriverCursor;
extern int MouseInstalled;
extern int far MouseCall();

void far PointerOn(void)
{
    if (MouseInstalled) {
        if (!DriverCursor) {
            MouseCall(1);
        }
        DriverCursor = 1;
    }
}
