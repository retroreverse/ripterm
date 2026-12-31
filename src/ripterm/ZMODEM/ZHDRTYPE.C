/* ZMODEM header type. */

extern char ZFmtGetheadertypeError[];
extern int far XferLog();
extern int far ZGetChar();

int far ZHeaderType(char far *transfer)
{
    int result;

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
