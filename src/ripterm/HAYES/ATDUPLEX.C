/* Set the modem duplex option. */

extern char HayesTxtAtf[];

int far ModemOption() { }

int far AtDuplex(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtf, value);
}
