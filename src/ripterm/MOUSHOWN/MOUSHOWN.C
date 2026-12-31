/* Pointer visibility. */

extern int MouseVisible;
extern int MouseInstalled;

int far MouseShown(void)
{
    if (MouseInstalled) {
        return MouseVisible;
    } else {
        return 0;
    }
}
