/* Frame a Kermit packet for transmission. */

extern char KTxtErrorSendingBuffer[];  /* Display text for KPutPacket */
extern int far strlen();
extern int far XferLog();
extern int far EndXfer();
extern int far PutTimed();
extern int far WriteTimed();
extern int far KChecksum();

/* Frame a Kermit packet for transmission. Uses KChecksum and XferLog. */
int far KPutPacket(char far *transfer, char kind, int length, char far *buffer)
{
    int i, j;
    int length2;  /* Result from WriteTimed */

    i = 0;
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = 1;
    i++;
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = (*(char
        *)(char *)&length) + 35;
    i++;
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = ((*(char far
        *)(transfer + 8)) & 63) + 32;
    i++;
    (*(int far *)(transfer + 54)) = (*(int far *)(transfer + 8)) & 63;
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = kind;
    i++;
    j = 0;
    while (j < length) {
        (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = (*(char
            far *)buffer);
        (*(int *)(char *)&buffer)++;
        i++;
        j++;
    }
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = 0;
    (*(int far *)(transfer + 52)) = KChecksum((*(char far * far *)(transfer +
        32)) + 1);
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = (*(char far
        *)(transfer + 52)) + 32;
    i++;
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = (*(char far
        *)(transfer + 76));
    i++;
    (*(char far *)((*(char far * far *)(transfer + 32)) + i)) = 0;
    (*(int far *)(transfer + 50)) = length;
    i = 0;
    while ((*(signed char far *)(transfer + 74)) > i) {
        if ((PutTimed(transfer, (*(signed char far *)(transfer + 75)))) < 0) {
        resume:;
            (*(int far *)(transfer + 48)) = -612;
            EndXfer(transfer);
            return 0;
        }
        i++;
    }
    length2 = WriteTimed(transfer, (*(long far *)(transfer + 32)),
        strlen((*(long far *)(transfer + 32))));
    if (length2 < 0) {
        XferLog(transfer, KTxtErrorSendingBuffer);
        goto resume;
    }
    return 1;
}
