/* Answer. */

extern char HayesTxtAta[];
extern int far WriteCommand();

int far Answer(long port)
{
    int result;

    result = WriteCommand(port, HayesTxtAta, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
