/* Redial. */

extern char HayesTxtText[];  /* Display text for Redial */
extern int far WriteCommand();

/* Determine the redial. Calls WriteCommand. */
int far Redial(long port)
{
    int result;  /* Result from WriteCommand */

    result = WriteCommand(port, HayesTxtText, -1);
    if (result >= 0) {
        return 0;
    }
    return result;
}
