/* Pointer placement. */

extern int MouseInstalled;
extern int far SetMousePos();

void far MoveMouse(long point)
{
    if (MouseInstalled) {
        SetMousePos(point);
    }
}
