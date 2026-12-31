/* Pointer movement limits. */

extern int MouseInstalled;
extern int far LimitX();
extern int far LimitY();

void far LimitMouse(int left, int top, int right, int bottom)
{
    if (MouseInstalled) {
        LimitX(left, right);
        LimitY(top, bottom);
    }
}
