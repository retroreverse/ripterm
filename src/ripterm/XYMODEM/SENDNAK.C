/* Send nak. */

extern int far PutTimed();

/* Send negative acknowledgment. Calls PutTimed. */
int far SendNak(char far *transfer)
{
    int temp, n;

    if ((*(long far *)(transfer + 8)) < 2L) {
        if ((*(char far *)(transfer + 64)) > 2) n = 71;
        else if ((*(char far *)(transfer + 73)) != 0) n = 67;
        else n = 21;
    } else n = 21;
    temp = PutTimed(transfer, n);
    if (temp >= 0) {
        return 1;
    }
    (*(int far *)(transfer + 48)) = -603;
    return 0;
}
