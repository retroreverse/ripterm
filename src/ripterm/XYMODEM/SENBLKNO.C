/* Send block no. */

extern char XyTxtErrorSendingBlockN[];
extern int far XferLog();
extern int far PutTimed();

int far SendBlockNo(char far *transfer)
{
    int temp;
    int temp2;

    temp = PutTimed(transfer, (*(int far *)(transfer + 54)));
    temp2 = PutTimed(transfer, ~(*(int far *)(transfer + 54)));
    if (temp < 0 || temp2 < 0) {
        XferLog(transfer, XyTxtErrorSendingBlockN);
        (*(int far *)(transfer + 48)) = -612;
        return 0;
    }
    return 1;
}
