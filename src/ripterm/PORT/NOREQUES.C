/* Unsupported port request request. */

int far NoRequest(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
