/* Mouse buttons and position. */

extern int MouseInstalled;
extern int far ReadMouse();

int far GetMouse(char far *x, char far *y)
{
    if (MouseInstalled) {
        return ReadMouse(x, y);
    } else {
        (*(int far *)x) = 0;
        (*(int far *)y) = 0;
        return 0;
    }
}
