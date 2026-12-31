/* Unsupported port control request. */

int far NoControl(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
