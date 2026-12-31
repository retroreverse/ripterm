/* Set the modem echo option. */

extern char HayesTxtAte[];

int far ModemOption() { }

int far AtEcho(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAte, value);
}
