/* ZMODEM send. */

extern char ZTxtNone[];  /* Display text for ZSend */
extern int far fclose();
extern int far StartXfer();
extern int far EndXfer();

/* Local call target for BCC. The object joiner resolves ZOpenLink in its own module. */
int far ZOpenLink() { }
/* Local call target for BCC. The object joiner resolves ZFileInfo in its own module. */
int far ZFileInfo() { }
/* Local call target for BCC. The object joiner resolves ZCloseLink in its own module. */
int far ZCloseLink() { }
/* Local call target for BCC. The object joiner resolves ZSendFile in its own module. */
int far ZSendFile() { }
/* Local call target for BCC. The object joiner resolves ZSendFileData in its own module. */
int far ZSendFileData() { }

/* Handle the ZMODEM send step. Uses StartXfer and EndXfer. */
void far ZSend(char far *transfer)
{
    (*(long far *)(transfer + 4)) = ZTxtNone;
    (*(char far *)(transfer + 65)) = 1;
    (*(long far *)(transfer + 20)) = -1L;
    if (StartXfer(transfer)) {
        if (ZOpenLink(transfer)) {
            while (ZFileInfo(transfer)) {
                if (ZSendFile(transfer)) {
                    ZSendFileData(transfer);
                }
                if ((*(int far *)(transfer + 48)) < 0) {
                    break;
                }
                if ((*(long far *)(transfer + 36))) {
                    fclose((*(long far *)(transfer + 36)));
                    (*(long far *)(transfer + 36)) = 0L;
                }
            }
        }
        if ((*(int far *)(transfer + 48)) >= 0) {
            ZCloseLink(transfer);
        }
        EndXfer(transfer);
        if (!(*(int far *)(transfer + 48)) && !(*(int far *)(transfer + 46))) {
            (*(int far *)(transfer + 48)) = -619;
        }
    }
}
