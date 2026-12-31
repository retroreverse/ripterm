/* ZMODEM file info. */

extern char ZTxtSendfileSendingFil[];  /* Display text for ZFileInfo */
extern char ZFmtStrippedFilenameS[];  /* Format template for ZFileInfo */
extern char ZFmtSCLdLo0[];  /* Format template for ZFileInfo */
extern int far sprintf();
extern int far XferLog();
extern int far OpenXferFile();
extern long far BaseName();

/* Handle the ZMODEM file info step. Uses OpenXferFile and BaseName. */
int far ZFileInfo(char far *transfer)
{
    int temp;
    long offset;  /* Result from BaseName */

    temp = ((int (far *)())(*(long far *)(*(char far * far
        *)transfer)))((*(long far *)transfer));
    if (!temp) {
        return 0;
    }
    if (!(OpenXferFile(transfer))) {
        return 0;
    }
    XferLog(transfer, ZTxtSendfileSendingFil);
    if ((*(char far *)(transfer + 66)) != 0) {
        offset = BaseName((*(long far *)(transfer + 4)));
        XferLog(transfer, ZFmtStrippedFilenameS, offset);
    } else {
        offset = (*(long far *)(transfer + 4));
    }
    (*(int far *)(transfer + 50)) = sprintf((*(long far *)(transfer + 32)),
        ZFmtSCLdLo0, offset, 0, (*(long far *)(transfer + 16)), (*(long far
        *)((*(char far * far *)transfer) + 144)));
    return 1;
}
