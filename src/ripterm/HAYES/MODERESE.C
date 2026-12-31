/* Modem reset. */

extern char HayesTxtAtz[];
extern int far AtCommand();

int far ModemReset(long port)
{
    int result;

    result = AtCommand(port, HayesTxtAtz);
    if (result >= 0) {
        return 0;
    }
    return result;
}
