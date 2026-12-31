/* Set the modem hook option. */

extern char HayesTxtAth[];

int far ModemOption() { }

int far AtHook(long port, int value)
{
    if (value < 0 || value > 2) {
        return -7;
    }
    return ModemOption(port, HayesTxtAth, value);
}
