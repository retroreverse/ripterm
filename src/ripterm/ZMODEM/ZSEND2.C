/* ZMODEM send. */

extern char ZTxtNone[];
extern int far fclose();
extern int far StartXfer();
extern int far EndXfer();

int far ZOpenLink() { }
int far ZFileInfo() { }
int far ZCloseLink() { }
int far ZSendFile() { }
int far ZSendFileData() { }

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
