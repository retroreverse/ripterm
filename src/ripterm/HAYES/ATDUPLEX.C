/* Set the modem duplex option. */

extern char HayesTxtAtf[];  /* Display text for AtDuplex */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem duplex option. Calls ModemOption. */
int far AtDuplex(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtf, value);
}
