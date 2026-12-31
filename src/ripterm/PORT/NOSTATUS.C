/* Unsupported port status request. */

int far NoStatus(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
