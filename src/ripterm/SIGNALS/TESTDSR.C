/* Test DSR. */

int far TestDsr(char far *port)
{
    int result;

    result = ((int (far *)())(*(long far *)(port + 94)))(port);
    if (result > 0) {
        result &= 32;
    }
    return result;
}
