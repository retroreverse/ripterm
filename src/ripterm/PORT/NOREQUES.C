/* Unsupported port request request. */

/* Determine the no request. */
int far NoRequest(char far *port)
{
    return ((*(int far *)(port + 10)) = -24);
}
