/* Kermit send file. */

extern char KEmpty[];
extern char KFmtSendingFileS[];
extern char KFmtSendingPacketD[];
extern char KTxtSendingEndFilePack[];
extern int far fclose();
extern int far XferLog();
extern int far OpenXferFile();
extern int far KSendHeader();
extern int far KReadData();
extern int far KExchange(char far *, char, int, char far *);

int far KSendFile(char far *transfer)
{
    int value;
    char buf[94];

    XferLog(transfer, KFmtSendingFileS, (*(long far *)(transfer + 4)));
    if (!(OpenXferFile(transfer))) {
        return 0;
    }
    if (!(KSendHeader(transfer))) {
        return 0;
    }
    for (;;) {
        value = KReadData(transfer, buf);
        if (!value) {
            break;
        }
        XferLog(transfer, KFmtSendingPacketD, (*(int far *)(transfer + 54)));
        if (!(KExchange(transfer, (char)68, value, buf))) {
            return 0;
        }
        (*(int far *)(transfer + 62)) = 0;
    }
    fclose((*(long far *)(transfer + 36)));
    XferLog(transfer, KTxtSendingEndFilePack);
    if (!(KExchange(transfer, (char)90, 0, KEmpty))) {
        return 0;
    }
    return 1;
}
