/* Set the modem quiet option. */

extern char HayesTxtAtq[];  /* Display text for AtQuiet */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem quiet option. Calls ModemOption. */
int far AtQuiet(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtq, value);
}
