/* Kermit retry. */

extern int far EndXfer();

/* Handle the Kermit retry step. Calls EndXfer. */
int far KRetry(char far *transfer)
{
    (*(int far *)(transfer + 60))++;
    if ((++(*(int far *)(transfer + 62))) >= 10) {
        (*(int far *)(transfer + 48)) = -610;
        EndXfer(transfer);
        return 0;
    }
    return 1;
}
