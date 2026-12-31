/* Dial method. */

/* Determine the dial method. */
int far DialMethod(char far *port, int value)
{
    if (!port) {
        return -7;
    }
    if (value < 0 || value > 2) {
        return ((*(int far *)(port + 10)) = -7);
    }
    (*(int far *)(port + 14)) = value;
    return 0;
}
