/* Unsupported port count request. */

long far NoCount(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
