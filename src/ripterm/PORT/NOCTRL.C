/* Unsupported port control request. */

/* Determine the no control. */
int far NoControl(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
