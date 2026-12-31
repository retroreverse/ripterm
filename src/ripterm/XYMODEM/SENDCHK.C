/* Send check. */

extern char XyTxtErrorSendingChecks[];
extern int far XferLog();
extern int far PutTimed();
extern int far Crc16Block();

int far SendCheck(char far *transfer)
{
    int value, j;

    if ((*(char far *)(transfer + 73)) != 0) {
        (*(int far *)(transfer + 52)) = Crc16Block((*(int far *)(transfer +
            50)), 0, (*(long far *)(transfer + 32)));
        value = PutTimed(transfer, ((*(int far *)(transfer + 52)) >> 8) & 255);
        j = PutTimed(transfer, (*(int far *)(transfer + 52)) & 255);
    } else {
        (*(int far *)(transfer + 52)) = 0;
        j = 0;
        while ((*(int far *)(transfer + 50)) > j) {
            (*(int far *)(transfer + 52)) += (*(signed char far *)((*(char
                far * far *)(transfer + 32)) + j));
            j++;
        }
        value = PutTimed(transfer, (*(int far *)(transfer + 52)) & 255);
        j = 0;
    }
    if (value < 0 || j < 0) {
        XferLog(transfer, XyTxtErrorSendingChecks);
        (*(int far *)(transfer + 48)) = -612;
        return 0;
    }
    return 1;
}
