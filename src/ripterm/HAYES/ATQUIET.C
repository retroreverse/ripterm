/* Set the modem quiet option. */

extern char HayesTxtAtq[];

int far ModemOption() { }

int far AtQuiet(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtq, value);
}
