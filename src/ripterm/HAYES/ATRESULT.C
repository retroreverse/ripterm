/* Set the modem result option. */

extern char HayesTxtAtx[];

int far ModemOption() { }

int far AtResult(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtx, value);
}
