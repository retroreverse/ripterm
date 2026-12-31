/* Test carrier. */

/* Test carrier. */
int far TestCarrier(char far *port)
{
    int result;  /* Value returned to the caller */

    result = ((int (far *)())(*(long far *)(port + 94)))(port);
    if (result > 0) {
        result &= 128;
    }
    return result;
}
