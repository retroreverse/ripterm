/* Go online. */

extern char HayesTxtAto[];  /* Display text for GoOnline */
extern int far WriteCommand();

/* Determine the go online. Calls WriteCommand. */
int far GoOnline(long port)
{
    int result;  /* Result from WriteCommand */

    result = WriteCommand(port, HayesTxtAto, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
