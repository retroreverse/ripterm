/* Test ring. */

/* Test ring. */
int far TestRing(char far *port)
{
    int result;  /* Value returned to the caller */

    result = ((int (far *)())(*(long far *)(port + 94)))(port);
    if (result > 0) {
        result &= 64;
    }
    return result;
}
