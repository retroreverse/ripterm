/* Set the modem carrier option. */

extern char HayesTxtAtc[];

int far ModemOption() { }

int far AtCarrier(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtc, value);
}
