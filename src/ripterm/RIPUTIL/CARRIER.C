/* Test the carrier detect bit. */

extern char far *ComPort;  /* Com port shared across routines */

/* Test the carrier detect bit. */
int far Carrier(void)
{
    if ((((int (far *)())(*(long far *)(ComPort + 94)))(ComPort)) & 128) {
        return 1;
    }
    return 0;
}
