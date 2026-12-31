/* Set the modem verbose option. */

extern char HayesTxtAtv[];  /* Display text for AtVerbose */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem verbose option. Calls ModemOption. */
int far AtVerbose(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtv, value);
}
