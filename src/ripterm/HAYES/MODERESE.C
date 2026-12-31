/* Modem reset. */

extern char HayesTxtAtz[];  /* Display text for ModemReset */
extern int far AtCommand();

/* Reset modem. Calls AtCommand. */
int far ModemReset(long port)
{
    int result;  /* Result from AtCommand */

    result = AtCommand(port, HayesTxtAtz);
    if (result >= 0) {
        return 0;
    }
    return result;
}
