/* ZMODEM header type. */

extern char ZFmtGetheadertypeError[];  /* Format template for ZHeaderType */
extern int far XferLog();
extern int far ZGetChar();

/* Handle the ZMODEM header type step. Calls ZGetChar and XferLog. */
int far ZHeaderType(char far *transfer)
{
    int result;  /* Result from ZGetChar */

    do {
        result = ZGetChar(transfer);
    } while (result == 42);
    if (result != 24) {
        if (result < 0) {
            goto doXferLog;
        }
        (*(int far *)(transfer + 69))++;
        return 0;
    }
    result = ZGetChar(transfer);
    if (result < 0) {
    doXferLog:;
        XferLog(transfer, ZFmtGetheadertypeError, result);
    }
    return result;
}
