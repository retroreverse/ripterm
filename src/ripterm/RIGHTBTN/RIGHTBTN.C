/* Right mouse button. */

extern int MouseInstalled;
extern int far ReadMouse();

int far RightButton(void)
{
    int buttons;
    char x[2];
    char y[2];

    if (MouseInstalled) {
        buttons = ReadMouse(x, y);
        if (buttons & 2) {
            return 1;
        }
    }
    return 0;
}
