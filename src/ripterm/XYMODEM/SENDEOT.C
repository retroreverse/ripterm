/* Send eot. */

extern int far PutTimed();

int far SendEot(char far *transfer)
{
    if ((PutTimed(transfer, 4)) >= 0) {
        return 1;
    }
    (*(int far *)(transfer + 48)) = -613;
    return 0;
}
