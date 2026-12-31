/* Unsupported port count request. */

/* Count no. */
long far NoCount(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
