/* Go online. */

extern char HayesTxtAto[];
extern int far WriteCommand();

int far GoOnline(long port)
{
    int result;

    result = WriteCommand(port, HayesTxtAto, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
