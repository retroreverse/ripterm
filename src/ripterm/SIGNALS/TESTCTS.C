/* Test CTS. */

int far TestCts(char far *port)
{
    int result;

    result = ((int (far *)())(*(long far *)(port + 94)))(port);
    if (result > 0) {
        result &= 16;
    }
    return result;
}
