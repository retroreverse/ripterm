/* Full screen pointer range. */

extern int MouseInstalled;
extern int MaxY;
extern int MaxX;
extern int far LimitX();
extern int far LimitY();

void far FreeMouse(void)
{
    if (MouseInstalled) {
        LimitX(0, MaxX);
        LimitY(0, MaxY);
    }
}
