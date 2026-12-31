/* ZMODEM get file name. */

extern char ZHeader[];  /* Z header shared across routines */
extern char ZTxtGetfilenameSending[];  /* Display text for ZGetFileName */
extern char ZGetFileNameData[];  /* Referenced by ZGetFileName */
extern char ZTxtGetfilenameErrorSe[];  /* Display text for ZGetFileName */
extern char ZTxtGetfilenameGoodZsi[];  /* Display text for ZGetFileName */
extern char ZTxtGetfilenameZsinitB[];  /* Display text for ZGetFileName */
extern char ZFmtGetfilenameFrameTy[];  /* Format template for ZGetFileName */
extern int far XferLog();
extern int far RxEmpty();
extern int far GetTimed();
extern int far WaitMillis();
extern int far ZReadHeader();
extern int far ZPutHex(char far *, char, char far *);
extern int far ZReadData();

/* Handle the ZMODEM get file name step. Uses XferLog and RxEmpty. */
int far ZGetFileName(char far *transfer)
{
    int i, pos;  /* Result from ZReadData */

    do {
        XferLog(transfer, ZTxtGetfilenameSending);
        ZPutHex(transfer, (char)1, ZGetFileNameData);
        if ((*(int far *)(transfer + 48)) < 0) {
            XferLog((int)(*(long *)&transfer), (*(int *)((char *)&transfer +
                2)), ZTxtGetfilenameErrorSe);
        stop:;
            break;
        }
        switch ((i = ZReadHeader(transfer, 1))) {
        case 8:
            ZPutHex(transfer, (char)8, ZHeader);
            GetTimed((*(long far *)(transfer + 40)), 2000L);
            GetTimed((*(long far *)(transfer + 40)), 500L);
            goto stop;
        case 2:
            pos = ZReadData(transfer);
            if (pos >= 0) {
                XferLog(transfer, ZTxtGetfilenameGoodZsi);
                ZPutHex(transfer, (char)3, ZHeader);
                break;
            }
            XferLog(transfer, ZTxtGetfilenameZsinitB);
            (*(int far *)(transfer + 60))++;
            if ((++(*(int far *)(transfer + 62))) < 10) {
                break;
            }
            (*(int far *)(transfer + 48)) = -610;
            break;
        case 4:
            pos = ZReadData(transfer);
            if (pos < 0) {
                break;
            }
            return 1;
        default:
            XferLog(transfer, ZFmtGetfilenameFrameTy, i);
            if (!i) {
                WaitMillis((*(long far *)(transfer + 40)), 200L);
                i = 0;
                do {
                    if (!(RxEmpty((*(long far *)(transfer + 40))))) {
                        pos = GetTimed((*(long far *)(transfer + 40)), 1L);
                        pos &= 127;
                        if (pos == 10) {
                            goto resume;
                        }
                    }
                    i++;
                } while (i < 20);
            } else {
                (*(int far *)(transfer + 60))++;
                if ((++(*(int far *)(transfer + 62))) >= 10) {
                    (*(int far *)(transfer + 48)) = -610;
                }
            }
            break;
        }
    resume:;
    } while ((*(int far *)(transfer + 48)) >= 0);
    return 0;
}
