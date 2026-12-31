/* Left mouse button. */

extern int MouseInstalled;
extern int far ReadMouse();

int far LeftButton(void)
{
    int buttons;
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
