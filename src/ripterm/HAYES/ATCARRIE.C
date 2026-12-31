/* Set the modem carrier option. */

extern char HayesTxtAtc[];  /* Display text for AtCarrier */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem carrier option. Calls ModemOption. */
int far AtCarrier(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtc, value);
}
