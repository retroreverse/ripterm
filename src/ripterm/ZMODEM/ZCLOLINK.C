/* ZMODEM close link. */

extern char ZHeader[];  /* Z header shared across routines */
extern char ZTxtErrorSendingZfinFr[];  /* Display text for ZCloseLink */
extern char ZFmtCloselinkGotDInste[];  /* Format template for ZCloseLink */
extern int far XferLog();
extern int far PutTimed();
extern int far ZReadHeader();
extern int far ZPutHex(char far *, char, char far *);

/* Handle the ZMODEM close link step. Uses ZPutHex and PutTimed. */
int far ZCloseLink(char far *transfer)
{
    int value;  /* Result from ZReadHeader */

    for (;;) {
        ZPutHex(transfer, (char)8, ZHeader);
        if ((*(int far *)(transfer + 48)) < 0) {
            XferLog(transfer, ZTxtErrorSendingZfinFr);
            break;
        }
        value = ZReadHeader(transfer, 0);
        if (value == 8) {
            break;
        }
        XferLog(transfer, ZFmtCloselinkGotDInste, value);
        if ((*(int far *)(transfer + 48)) < 0) {
            break;
        }
        (*(int far *)(transfer + 60))++;
        if ((++(*(int far *)(transfer + 62))) >= 10) {
            (*(int far *)(transfer + 48)) = -610;
        }
    }
    PutTimed(transfer, 79);
    PutTimed(transfer, 79);
    return (*(int far *)(transfer + 48));
}
