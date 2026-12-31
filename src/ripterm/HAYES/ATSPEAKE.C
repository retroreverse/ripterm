/* Set the modem speaker option. */

extern char HayesTxtAtm[];

int far ModemOption() { }

int far AtSpeaker(long port, int value)
{
    if (value < 0 || value > 2) {
        return -7;
    }
    return ModemOption(port, HayesTxtAtm, value);
}
