/* Unsupported port command request. */

int far NoCommand(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
