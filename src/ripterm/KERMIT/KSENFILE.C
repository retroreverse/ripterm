/* Kermit send file. */

extern char KEmpty[];  /* K empty shared across routines */
extern char KFmtSendingFileS[];  /* Format template for KSendFile */
extern char KFmtSendingPacketD[];  /* Format template for KSendFile */
extern char KTxtSendingEndFilePack[];  /* Display text for KSendFile */
extern int far fclose();
extern int far XferLog();
extern int far OpenXferFile();
extern int far KSendHeader();
extern int far KReadData();
extern int far KExchange(char far *, char, int, char far *);

/* Handle the Kermit send file step. Uses XferLog and KExchange. */
int far KSendFile(char far *transfer)
{
    int value;  /* Result from KReadData */
    char buf[94];  /* Working buffer */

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
