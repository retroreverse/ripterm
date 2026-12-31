/* Send ack. */

extern int far PutTimed();

/* Send acknowledgment. Calls PutTimed. */
int far SendAck(char far *transfer)
{
    if ((PutTimed(transfer, 6)) >= 0) {
        return 1;
    }
    (*(int far *)(transfer + 48)) = -604;
    return 0;
}
