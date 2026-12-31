/* Set the modem verbose option. */

extern char HayesTxtAtv[];

int far ModemOption() { }

int far AtVerbose(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtv, value);
}
