/* Sort corners. */

extern int far SwapInt();

/* Sort corners. Calls SwapInt. */
void far SortCorners(char far *left, char far *top, char far *right, char far
    *bottom)
{
    if ((*(int far *)right) < (*(int far *)left)) {
        SwapInt(left, right);
    }
    if ((*(int far *)bottom) < (*(int far *)top)) {
        SwapInt(top, bottom);
    }
}
