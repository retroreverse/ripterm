/* Mouse movement limits. */

extern int MouseLeft;
extern int MouseTop;
extern int MouseRight;
extern int MouseBottom;
extern int MouseInstalled;

void far GetBounds(char far *left, char far *top, char far *right, char far
    *bottom)
{
    if (MouseInstalled) {
        (*(int far *)left) = MouseLeft;
        (*(int far *)top) = MouseTop;
        (*(int far *)right) = MouseRight;
        (*(int far *)bottom) = MouseBottom;
    } else {
        (*(int far *)left) = 0;
        (*(int far *)top) = 0;
        (*(int far *)right) = 0;
        (*(int far *)bottom) = 0;
    }
}
