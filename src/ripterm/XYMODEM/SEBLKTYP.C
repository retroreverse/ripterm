/* Send block type. */

extern char XyTxtErrorSendingFirstC[];  /* Display text for SendBlockType */
extern int far XferLog();
extern int far PutTimed();

/* Send block type. Calls PutTimed and XferLog. */
int far SendBlockType(char far *transfer)
{
    int value;  /* Result from PutTimed */

    if ((*(int far *)(transfer + 50)) == 128) value = PutTimed(transfer, 1);
    else value = PutTimed(transfer, 2);
    if (value < 0) {
        XferLog(transfer, XyTxtErrorSendingFirstC);
        (*(int far *)(transfer + 48)) = -612;
        return 0;
    }
    return 1;
}
