/* Set the modem speaker option. */

extern char HayesTxtAtm[];  /* Display text for AtSpeaker */

/* Local call target for BCC. The object joiner resolves ModemOption in its own module. */
int far ModemOption() { }

/* Set the modem speaker option. Calls ModemOption. */
int far AtSpeaker(long port, int value)
{
    if (value < 0 || value > 2) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtm, value);
}
