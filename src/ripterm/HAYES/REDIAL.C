/* Redial. */

extern char HayesTxtText[];
extern int far WriteCommand();

int far Redial(long port)
{
    int result;

    result = WriteCommand(port, HayesTxtText, -1);
    if (result >= 0) {
        return 0;
    }
    return result;
}
