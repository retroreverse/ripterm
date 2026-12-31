/* Set the modem hook option. */

extern char HayesTxtAth[];  /* Display text for AtHook */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem hook option. Calls ModemOption. */
int far AtHook(long port, int value)
{
    if (value < 0 || value > 2) {
        return -7;
    }
    return ModemOption(port, HayesTxtAth, value);
}
