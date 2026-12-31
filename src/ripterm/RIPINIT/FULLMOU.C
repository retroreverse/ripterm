/* Full mouse. */

extern int MaxY;
extern int MaxX;
extern int far LimitMouse();

void far FullMouse(void)
{
    LimitMouse(0, 0, MaxX, MaxY);
}
