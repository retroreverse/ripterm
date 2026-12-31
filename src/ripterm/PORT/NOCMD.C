/* Unsupported port command request. */

/* Determine the no command. */
int far NoCommand(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
