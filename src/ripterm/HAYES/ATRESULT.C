/* Set the modem result option. */

extern char HayesTxtAtx[];  /* Display text for AtResult */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem result option. Calls ModemOption. */
int far AtResult(long port, int value)
{
    if (value < 0 || value > 1) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtx, value);
}
