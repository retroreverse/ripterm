/* Mouse movement limits. */

extern int MouseLeft;  /* Shared by GetBounds and LimitX */
extern int MouseTop;  /* Shared by GetBounds and LimitY */
extern int MouseRight;  /* Shared by GetBounds and LimitX */
extern int MouseBottom;  /* Shared by GetBounds and LimitY */
extern int MouseInstalled;  /* Mouse installed shared across routines */

/* Get bounds. Called by ShowHelp. */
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
