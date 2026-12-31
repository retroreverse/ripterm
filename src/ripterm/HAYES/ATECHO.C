/* Set the modem echo option. */

extern char HayesTxtAte[];  /* Display text for AtEcho */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem echo option. Calls ModemOption. */
int far AtEcho(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAte, value);
}
