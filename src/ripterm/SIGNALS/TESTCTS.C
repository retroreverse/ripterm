/* Test CTS. */

/* Test CTS. Called by StartPort. */
int far TestCts(char far *port)
{
    int result;  /* Value returned to the caller */

    result = ((int (far *)())(*(long far *)(port + 94)))(port);
    if (result > 0) {
        result &= 16;
    }
    return result;
}
