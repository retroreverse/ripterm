/* Button rect. */

/* Determine the screen bounds of a dialog button. */
void far ButtonRect(int value, int count, int limit, int mode, int flags,
    char far *endPtr, char far *endPtr2, char far *endPtr3)
{
    (*(int far *)endPtr) = ((*(int far *)(endPtr3 + (value * 56))) < 0 ? mode
        + (*(int far *)(endPtr3 + (value * 56))) : (*(int far *)(endPtr3 +
        (value * 56))) + count);
    (*(int far *)endPtr2) = ((*(int far *)(endPtr3 + (value * 56) + 2)) < 0 ?
        flags + (*(int far *)(endPtr3 + (value * 56) + 2)) : (*(int far
        *)(endPtr3 + (value * 56) + 2)) + limit);
}
