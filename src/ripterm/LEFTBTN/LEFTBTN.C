/* Left mouse button. */

extern int MouseInstalled;  /* Mouse installed shared across routines */
extern int far ReadMouse();

/* Determine the left button. Calls ReadMouse. */
int far LeftButton(void)
{
    int buttons;  /* Result from ReadMouse */
    char x[2];
    char y[2];

    if (MouseInstalled) {
        buttons = ReadMouse(x, y);
        if (buttons & 1) {
            return 1;
        }
    }
    return 0;
}
