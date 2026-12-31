/* Test the carrier detect bit. */

extern char far *ComPort;

int far Carrier(void)
{
    if ((((int (far *)())(*(long far *)(ComPort + 94)))(ComPort)) & 128) {
        return 1;
    }
    return 0;
}
