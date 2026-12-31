/* Unsupported port status request. */

/* Determine the no status. */
int far NoStatus(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
