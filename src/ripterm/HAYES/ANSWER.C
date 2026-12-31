/* Answer. */

extern char HayesTxtAta[];  /* Display text for Answer */
extern int far WriteCommand();

/* Determine the answer. Calls WriteCommand. */
int far Answer(long port)
{
    int result;  /* Result from WriteCommand */

    result = WriteCommand(port, HayesTxtAta, 13);
    if (result >= 0) {
        return 0;
    }
    return result;
}
